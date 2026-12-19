#include <Arduino.h>
#include <Wire.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <time.h>
#include <sys/time.h>
#include <math.h>
#include <U8g2lib.h>

#include <Firebase_ESP_Client.h>
#include "addons/TokenHelper.h"
#include "addons/RTDBHelper.h"

#include "secrets.h"  // Copy secrets.h.example -> secrets.h (gitignored)

// =====================================
// DRILLGUARD ESP32-S3 CONFIGURATION
// =====================================

// WiFi credentials (PRD uses "HACKATHON", earlier sketch used "Hackathon" - tries both)
const char* WIFI_SSIDS[]   = { "HACKATHON", "Hackathon" };
const int   WIFI_SSID_CNT  = 2;

// Process metadata (from PRD / hole schema)
#define MACHINE_ID        "DR-01"
#define BIT_ID            "BIT-01"
#define FEED_RATE_MM_MIN  600
#define NUM_FLUTES        2

// Fallback to simulated vibration when MPU-6050 is not wired
#define DEMO_MODE_FALLBACK true

// =====================================
// PIN CONFIGURATION (GLYPH ESP32-S3 PCB)
// =====================================

#define IR_PIN       7
#define IR_CYCLE_PIN 6   // Optional IR2 for feed/retract cycle timing
#define SDA_PIN      8
#define SCL_PIN      9
#define ACS_PIN      1

#define GREEN_LED    15
#define RED_LED      16
#define BUZZER_PIN   17

// =====================================
// SENSOR CONFIGURATION
// =====================================

#define PULSES_PER_REV       1
#define IR_FILTER_US         400
#define RPM_TIMEOUT_US       1200000UL

#define ADC_SAMPLES          20
#define ACS_SENSITIVITY_MV_A 185.0f   // ACS712 5A
#define DIVIDER_RATIO        2.0f     // 10k + 10k divider

// MPU-6050 Registers & Sampling
#define MPU6050_ADDR         0x68
#define SAMPLE_INTERVAL_US   5000     // 200 Hz
#define VIB_WINDOW_SAMPLES   64       // 320 ms window

// =====================================
// OLED CONFIGURATION
// =====================================

#define OLED_ADDR_1 0x3C
#define OLED_ADDR_2 0x3D

U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);

// =====================================
// FIREBASE OBJECTS
// =====================================

FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig config;

// =====================================
// GLOBAL VARIABLES
// =====================================

portMUX_TYPE rpmMux = portMUX_INITIALIZER_UNLOCKED;
volatile unsigned long pulseCount  = 0;
volatile unsigned long lastPulseUs = 0;

// Telemetry values
float rpm             = 0.0f;
float vibrationRMS    = 0.0f;  // g when MPU connected, demo units otherwise
float vibPeak         = 0.0f;
float vibKurtosis     = 3.0f;
float crestFactor     = 1.0f;
float fftPeakHz       = 0.0f;
float tiltDeviationDeg = 0.0f;

float currentChangeA  = 0.0f;
float currentAmps     = 0.0f;
float acsOutputMv     = 0.0f;
float gpioVoltageMv   = 0.0f;
float zeroCurrentMv   = 0.0f;

String vibrationStatus = "NORMAL";

// Cycle / hole tracking
uint32_t holeCount         = 0;
bool     inDrillingCycle   = false;
unsigned long cycleStartMs = 0;
float    lastDrillTimeSec  = 0.0f;
bool     pendingHoleUpload = false;

// MPU-6050 state
bool     mpuAvailable = false;
float    vibBuf[VIB_WINDOW_SAMPLES];
uint16_t vibIdx       = 0;
float    baseAx = 0.0f, baseAy = 0.0f, baseAz = 1.0f;
bool     baseTiltCaptured = false;

// Alert outputs
bool greenLedState = false;
bool redLedState   = false;
bool buzzerState   = false;

// System & network diagnostics
bool   oledAvailable   = false;
bool   timeSynced      = false;
bool   firebaseStarted = false;
bool   lastUploadOk    = false;
String activeSSID      = "";
String fbDiag          = "INIT";

unsigned long lastSampleUs     = 0;
unsigned long lastRPMTime      = 0;
unsigned long lastVibrationTime = 0;
unsigned long lastStatusTime   = 0;
unsigned long lastFirebaseTime = 0;
unsigned long lastDisplayTime  = 0;
unsigned long lastWiFiCheck    = 0;
unsigned long lastTimeRetry    = 0;

// =====================================
// I2C & MPU-6050 HELPERS
// =====================================

bool devicePresent(uint8_t address) {
  Wire.beginTransmission(address);
  return (Wire.endTransmission() == 0);
}

bool mpuWriteReg(uint8_t reg, uint8_t val) {
  Wire.beginTransmission(MPU6050_ADDR);
  Wire.write(reg);
  Wire.write(val);
  return (Wire.endTransmission(true) == 0);
}

bool mpuReadAccel(float& axG, float& ayG, float& azG) {
  Wire.beginTransmission(MPU6050_ADDR);
  Wire.write(0x3B); // ACCEL_XOUT_H
  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom(MPU6050_ADDR, (uint8_t)6) != 6) return false;

  int16_t rx = (int16_t)((Wire.read() << 8) | Wire.read());
  int16_t ry = (int16_t)((Wire.read() << 8) | Wire.read());
  int16_t rz = (int16_t)((Wire.read() << 8) | Wire.read());

  // +/- 4g => 8192 LSB/g
  axG = rx / 8192.0f;
  ayG = ry / 8192.0f;
  azG = rz / 8192.0f;
  return true;
}

bool initMPU6050() {
  if (!devicePresent(MPU6050_ADDR)) return false;
  bool ok = mpuWriteReg(0x6B, 0x01)   // Wake up
         && mpuWriteReg(0x1A, 0x02)   // DLPF ~94 Hz
         && mpuWriteReg(0x1C, 0x08)   // +/- 4g
         && mpuWriteReg(0x19, 0x04);  // 200 Hz
  return ok;
}

void computeVibrationFeatures() {
  float mean = 0.0f;
  for (int i = 0; i < VIB_WINDOW_SAMPLES; i++) mean += vibBuf[i];
  mean /= VIB_WINDOW_SAMPLES;

  float sumSq = 0.0f, sum4 = 0.0f, peak = 0.0f;
  float ac[VIB_WINDOW_SAMPLES];
  for (int i = 0; i < VIB_WINDOW_SAMPLES; i++) {
    float v = vibBuf[i] - mean;
    ac[i] = v;
    float v2 = v * v;
    sumSq += v2;
    sum4  += v2 * v2;
    if (fabsf(v) > peak) peak = fabsf(v);
  }

  float var = sumSq / VIB_WINDOW_SAMPLES;
  vibrationRMS = sqrtf(var);
  vibPeak      = peak;
  vibKurtosis  = (var > 1e-8f) ? ((sum4 / VIB_WINDOW_SAMPLES) / (var * var)) : 3.0f;
  crestFactor  = (vibrationRMS > 1e-5f) ? (vibPeak / vibrationRMS) : 1.0f;

  // Dominant frequency via real DFT (bins 1..N/2-1 at 200 Hz)
  const float twoPi = 6.2831853f;
  float maxPower = 0.0f;
  int maxBin = 0;
  for (int k = 1; k < VIB_WINDOW_SAMPLES / 2; k++) {
    float re = 0.0f, im = 0.0f;
    float step = twoPi * k / VIB_WINDOW_SAMPLES;
    for (int n = 0; n < VIB_WINDOW_SAMPLES; n++) {
      float hann = 0.5f * (1.0f - cosf(twoPi * n / (VIB_WINDOW_SAMPLES - 1)));
      float x = ac[n] * hann;
      re += x * cosf(step * n);
      im -= x * sinf(step * n);
    }
    float p = re * re + im * im;
    if (p > maxPower) {
      maxPower = p;
      maxBin = k;
    }
  }
  fftPeakHz = (maxBin * 200.0f) / VIB_WINDOW_SAMPLES;

  // Classify vibration status (PRD thresholds in g)
  if (vibrationRMS >= 0.90f)      vibrationStatus = "DANGER";
  else if (vibrationRMS >= 0.45f) vibrationStatus = "MEDIUM";
  else                            vibrationStatus = "NORMAL";
}

// =====================================
// IR SENSOR INTERRUPT
// =====================================

void IRAM_ATTR countPulse() {
  unsigned long nowUs = micros();
  portENTER_CRITICAL_ISR(&rpmMux);
  if (nowUs - lastPulseUs >= IR_FILTER_US) {
    pulseCount++;
    lastPulseUs = nowUs;
  }
  portEXIT_CRITICAL_ISR(&rpmMux);
}

// =====================================
// WIFI & TIME SYNC (NTP + HTTPS FALLBACK)
// =====================================

void connectWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.disconnect(true);
  delay(200);

  for (int idx = 0; idx < WIFI_SSID_CNT; idx++) {
    Serial.printf("\nConnecting to WiFi SSID: %s ...\n", WIFI_SSIDS[idx]);
    WiFi.begin(WIFI_SSIDS[idx], WIFI_PASSWORD);

    unsigned long start = millis();
    while (WiFi.status() != WL_CONNECTED && millis() - start < 10000) {
      delay(400);
      Serial.print(".");
    }
    Serial.println();

    if (WiFi.status() == WL_CONNECTED) {
      activeSSID = WIFI_SSIDS[idx];
      Serial.print("WiFi Connected! SSID: ");
      Serial.print(activeSSID);
      Serial.print(" | IP: ");
      Serial.println(WiFi.localIP());
      return;
    }
  }

  fbDiag = "NO-WIFI";
  Serial.println("WiFi failed on all SSIDs (continuing in local mode).");
}

int monthIndex(const char* m) {
  const char* months[] = {"Jan","Feb","Mar","Apr","May","Jun","Jul","Aug","Sep","Oct","Nov","Dec"};
  for (int i = 0; i < 12; i++) {
    if (strncmp(m, months[i], 3) == 0) return i;
  }
  return -1;
}

bool syncTimeViaHTTPS() {
  Serial.println("Trying HTTPS Date header time sync from Firebase...");
  WiFiClientSecure client;
  client.setInsecure();
  HTTPClient http;
  const char* headers[] = {"Date"};
  http.collectHeaders(headers, 1);
  http.setTimeout(8000);

  String probeUrl = String(DATABASE_URL) + ".json?shallow=true";
  if (!http.begin(client, probeUrl)) {
    Serial.println("HTTPS begin failed (check internet/DNS).");
    return false;
  }

  int code = http.GET();
  String dateHdr = http.header("Date");
  http.end();

  Serial.printf("Firebase HTTPS probe code: %d | Date header: %s\n", code, dateHdr.c_str());
  if (code <= 0 || dateHdr.length() < 20) {
    return false;
  }

  char wday[8] = {0}, mon[8] = {0};
  int day = 0, year = 0, hh = 0, mm = 0, ss = 0;
  if (sscanf(dateHdr.c_str(), "%3s, %d %3s %d %d:%d:%d",
             wday, &day, mon, &year, &hh, &mm, &ss) == 7) {
    int mIdx = monthIndex(mon);
    if (mIdx >= 0) {
      struct tm t = {};
      t.tm_mday = day;
      t.tm_mon  = mIdx;
      t.tm_year = year - 1900;
      t.tm_hour = hh;
      t.tm_min  = mm;
      t.tm_sec  = ss;
      setenv("TZ", "UTC0", 1);
      tzset();
      time_t epoch = mktime(&t);
      if (epoch > 1700000000L) {
        struct timeval tv = { .tv_sec = epoch, .tv_usec = 0 };
        settimeofday(&tv, nullptr);
        timeSynced = true;
        Serial.printf("Time synced via HTTPS! Epoch: %ld\n", (long)epoch);
        return true;
      }
    }
  }
  return false;
}

bool ensureTimeSynced() {
  if (timeSynced) return true;
  if (WiFi.status() != WL_CONNECTED) {
    fbDiag = "NO-WIFI";
    return false;
  }

  Serial.print("Syncing NTP time");
  configTime(0, 0, "pool.ntp.org", "time.google.com", "time.nist.gov");

  unsigned long start = millis();
  time_t now = time(nullptr);
  while (now < 1700000000L && millis() - start < 6000) {
    delay(250);
    Serial.print(".");
    now = time(nullptr);
  }
  Serial.println();

  if (now >= 1700000000L) {
    timeSynced = true;
    Serial.printf("NTP time synced! Epoch: %ld\n", (long)now);
    return true;
  }

  Serial.println("NTP blocked/timed out, falling back to HTTPS Date...");
  if (syncTimeViaHTTPS()) {
    return true;
  }

  fbDiag = "NO-NET/TIME";
  return false;
}

// =====================================
// FIREBASE SETUP
// =====================================

void setupFirebase() {
  if (firebaseStarted) return;
  if (WiFi.status() != WL_CONNECTED) {
    fbDiag = "NO-WIFI";
    return;
  }
  if (!ensureTimeSynced()) {
    return;
  }

  config.database_url = DATABASE_URL;
  config.service_account.data.project_id   = FIREBASE_PROJECT_ID;
  config.service_account.data.client_email = FIREBASE_CLIENT_EMAIL;
  config.service_account.data.private_key  = FIREBASE_PRIVATE_KEY;

  config.token_status_callback = tokenStatusCallback;
  config.timeout.serverResponse = 10 * 1000;

  fbdo.setResponseSize(2048);
  Firebase.reconnectWiFi(true);
  Firebase.begin(&config, &auth);

  firebaseStarted = true;
  fbDiag = "FB:AUTH";
  Serial.println("Firebase initialized (Service Account).");
}

// =====================================
// ACS712 CALIBRATION & READING
// =====================================

float readGPIOVoltageMv() {
  uint32_t total = 0;
  for (int i = 0; i < ADC_SAMPLES; i++) {
    total += analogReadMilliVolts(ACS_PIN);
    delay(1);
  }
  return (float)total / ADC_SAMPLES;
}

void calibrateACS712() {
  Serial.println("ACS712 calibration... Keep drill load OFF.");
  delay(1500);
  float adcMv = readGPIOVoltageMv();
  gpioVoltageMv = adcMv;
  zeroCurrentMv = adcMv * DIVIDER_RATIO;
  Serial.print("Zero current voltage (mV): ");
  Serial.println(zeroCurrentMv);
}

void readCurrentSensor() {
  gpioVoltageMv  = readGPIOVoltageMv();
  acsOutputMv    = gpioVoltageMv * DIVIDER_RATIO;
  currentChangeA = (acsOutputMv - zeroCurrentMv) / ACS_SENSITIVITY_MV_A;
  currentAmps    = fabsf(currentChangeA);
}

// =====================================
// RPM & DRILLING CYCLE TRACKING
// =====================================

void calculateRPM() {
  unsigned long nowMs = millis();
  if (nowMs - lastRPMTime >= 1000) {
    unsigned long elapsedMs = nowMs - lastRPMTime;
    unsigned long pulses = 0;
    unsigned long lastEdgeUs = 0;

    portENTER_CRITICAL(&rpmMux);
    pulses     = pulseCount;
    pulseCount = 0;
    lastEdgeUs = lastPulseUs;
    portEXIT_CRITICAL(&rpmMux);

    rpm = (pulses * 60000.0f) / ((float)elapsedMs * PULSES_PER_REV);
    lastRPMTime = nowMs;

    if ((micros() - lastEdgeUs) > RPM_TIMEOUT_US) {
      rpm = 0.0f;
    }
  }
}

void updateCycleTracker() {
  unsigned long nowMs = millis();
  bool active = (currentAmps >= 0.22f && rpm >= 300.0f);

  if (!inDrillingCycle && active) {
    inDrillingCycle = true;
    cycleStartMs = nowMs;
  } else if (inDrillingCycle && !active) {
    unsigned long durMs = nowMs - cycleStartMs;
    inDrillingCycle = false;
    if (durMs >= 120 && durMs <= 60000) {
      holeCount++;
      lastDrillTimeSec = durMs / 1000.0f;
      pendingHoleUpload = true;
    }
  }
}

// =====================================
// DEMO VIBRATION FALLBACK (IF NO MPU6050)
// =====================================

void generateDemoVibration() {
  unsigned long now = millis();
  if (now - lastStatusTime >= 5000) {
    int mode = random(0, 3);
    if (mode == 0)      vibrationStatus = "NORMAL";
    else if (mode == 1) vibrationStatus = "MEDIUM";
    else                vibrationStatus = "DANGER";
    lastStatusTime = now;
  }

  if (now - lastVibrationTime >= 500) {
    if (vibrationStatus == "NORMAL")      vibrationRMS = random(30, 150);
    else if (vibrationStatus == "MEDIUM") vibrationRMS = random(150, 500);
    else                                  vibrationRMS = random(500, 701);
    vibPeak     = vibrationRMS * 2.5f;
    crestFactor = 2.5f;
    vibKurtosis = (vibrationStatus == "NORMAL") ? 2.95f : (vibrationStatus == "MEDIUM" ? 4.1f : 9.5f);
    fftPeakHz   = (vibrationStatus == "NORMAL") ? 200.0f : (vibrationStatus == "MEDIUM" ? 310.0f : 430.0f);
    lastVibrationTime = now;
  }
}

// =====================================
// LOCAL LED AND BUZZER ALERTS
// =====================================

void updateAlerts() {
  unsigned long now = millis();
  if (vibrationStatus == "NORMAL") {
    greenLedState = true;
    redLedState   = false;
    buzzerState   = false;
  } else if (vibrationStatus == "MEDIUM") {
    greenLedState = false;
    redLedState   = false;
    buzzerState   = ((now % 1000) < 250);
  } else {
    greenLedState = false;
    redLedState   = true;
    buzzerState   = true;
  }

  digitalWrite(GREEN_LED,  greenLedState ? HIGH : LOW);
  digitalWrite(RED_LED,    redLedState   ? HIGH : LOW);
  digitalWrite(BUZZER_PIN, buzzerState   ? HIGH : LOW);
}

// =====================================
// LOCAL OLED & SERIAL DISPLAY
// =====================================

void updateOLED() {
  if (!oledAvailable) return;

  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_6x10_tf);

  char header[32];
  snprintf(header, sizeof(header), "DRILLGUARD %s", fbDiag.c_str());
  u8g2.drawStr(0, 10, header);
  u8g2.drawHLine(0, 13, 128);

  char line[32];
  snprintf(line, sizeof(line), "RPM: %.0f  H:%lu", rpm, (unsigned long)holeCount);
  u8g2.drawStr(0, 25, line);

  snprintf(line, sizeof(line), mpuAvailable ? "Vib: %.2fg" : "Vib: %.1f", vibrationRMS);
  u8g2.drawStr(0, 37, line);

  snprintf(line, sizeof(line), "Status: %s", vibrationStatus.c_str());
  u8g2.drawStr(0, 49, line);

  snprintf(line, sizeof(line), "Curr: %.2fA (%.2f)", currentChangeA, currentAmps);
  u8g2.drawStr(0, 61, line);

  u8g2.sendBuffer();
}

void printSensorData() {
  Serial.println();
  Serial.println("Bit Sentinel");
  Serial.print("RPM: ");             Serial.println(rpm);
  Serial.print("Vibration RMS: ");   Serial.println(vibrationRMS);
  Serial.print("Status: ");          Serial.println(vibrationStatus);
  Serial.print("Current Change: ");  Serial.print(currentChangeA); Serial.println(" A");
  Serial.print("GPIO Voltage: ");    Serial.print(gpioVoltageMv);  Serial.println(" mV");
  Serial.print("ACS Output: ");      Serial.print(acsOutputMv);    Serial.println(" mV");
  Serial.print("MPU6050: ");         Serial.println(mpuAvailable ? "REAL" : "DEMO");
  Serial.print("WiFi: ");
  if (WiFi.status() == WL_CONNECTED) {
    Serial.printf("OK (%s, %s)\n", activeSSID.c_str(), WiFi.localIP().toString().c_str());
  } else {
    Serial.printf("DISCONNECTED (status=%d)\n", (int)WiFi.status());
  }
  Serial.print("Firebase: ");        Serial.println(fbDiag);
  Serial.println("================================");
}

// =====================================
// FIREBASE DATA UPLOAD
// =====================================

void uploadFirebaseData() {
  if (WiFi.status() != WL_CONNECTED) {
    lastUploadOk = false;
    fbDiag = "NO-WIFI";
    return;
  }

  if (!firebaseStarted) {
    if (millis() - lastTimeRetry >= 10000) {
      lastTimeRetry = millis();
      setupFirebase();
    }
    return;
  }

  if (!Firebase.ready()) {
    lastUploadOk = false;
    fbDiag = "FB:AUTH";
    Serial.println("Firebase waiting for OAuth token...");
    return;
  }

  FirebaseJson json;
  json.set("hole", (int)holeCount);
  json.set("bit_id", BIT_ID);
  json.set("machine_id", MACHINE_ID);
  json.set("rpm", rpm);
  json.set("feed_rate_mm_min", FEED_RATE_MM_MIN);
  json.set("num_flutes", NUM_FLUTES);
  json.set("current", currentAmps);
  json.set("current_change_a", currentChangeA);
  json.set("gpio_voltage_mv", gpioVoltageMv);
  json.set("acs_output_mv", acsOutputMv);
  json.set("vibration_rms", vibrationRMS);
  json.set("vib_rms", vibrationRMS);
  json.set("vib_peak", vibPeak);
  json.set("vib_kurtosis", vibKurtosis);
  json.set("crest_factor", crestFactor);
  json.set("fft_peak_hz", fftPeakHz);
  json.set("tilt_deviation_deg", tiltDeviationDeg);
  json.set("drill_time", lastDrillTimeSec);
  json.set("vibration_status", vibrationStatus);
  json.set("green_led", greenLedState);
  json.set("red_led", redLedState);
  json.set("buzzer", buzzerState);
  json.set("mpu_connected", mpuAvailable);
  json.set("demo_mode", !mpuAvailable);
  json.set("device", "ESP32-S3");
  json.set("uptime_ms", (int)millis());
  json.set("timestamp_unix", (int)time(nullptr));

  if (Firebase.RTDB.setJSON(&fbdo, "/DRILLGUARD/latest", &json)) {
    lastUploadOk = true;
    fbDiag = "FB:OK";
    Serial.println("Firebase Upload (/DRILLGUARD/latest): SUCCESS");
  } else {
    lastUploadOk = false;
    fbDiag = "FB:ERR";
    Serial.print("Firebase Upload Failed: ");
    Serial.println(fbdo.errorReason());
  }

  // Also log completed hole record to /holes/hole_<N>
  if (pendingHoleUpload && lastUploadOk) {
    String holePath = "/holes/hole_" + String(holeCount);
    if (Firebase.RTDB.setJSON(&fbdo, holePath.c_str(), &json)) {
      pendingHoleUpload = false;
      Serial.printf("Logged %s to Firebase!\n", holePath.c_str());
    }
  }
}

// =====================================
// SETUP
// =====================================

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("\nDRILLGUARD STARTING...");

  pinMode(IR_PIN, INPUT_PULLUP);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, LOW);
  digitalWrite(BUZZER_PIN, LOW);

  analogReadResolution(12);
  analogSetPinAttenuation(ACS_PIN, ADC_11db);

  Wire.begin(SDA_PIN, SCL_PIN);
  Wire.setTimeOut(25);

  if (devicePresent(OLED_ADDR_1)) {
    u8g2.setI2CAddress(OLED_ADDR_1 * 2);
    oledAvailable = true;
  } else if (devicePresent(OLED_ADDR_2)) {
    u8g2.setI2CAddress(OLED_ADDR_2 * 2);
    oledAvailable = true;
  }

  if (oledAvailable) {
    u8g2.begin();
    Serial.println("OLED Connected!");
  } else {
    Serial.println("OLED Not Detected!");
  }

  mpuAvailable = initMPU6050();
  Serial.println(mpuAvailable ? "MPU6050 Connected (real vibration)!" : "MPU6050 Not Found (using DEMO vibration).");

  attachInterrupt(digitalPinToInterrupt(IR_PIN), countPulse, FALLING);
  randomSeed(esp_random());

  calibrateACS712();

  connectWiFi();
  setupFirebase();

  lastSampleUs      = micros();
  lastRPMTime       = millis();
  lastStatusTime    = millis();
  lastVibrationTime = millis();

  Serial.println("DRILLGUARD READY!");
}

// =====================================
// MAIN LOOP
// =====================================

void loop() {
  unsigned long now   = millis();
  unsigned long nowUs = micros();

  // Keep Firebase token state machine running smoothly
  if (firebaseStarted) {
    Firebase.ready();
  }

  // WiFi auto-reconnect every 10s
  if (now - lastWiFiCheck >= 10000) {
    lastWiFiCheck = now;
    if (WiFi.status() != WL_CONNECTED) {
      lastUploadOk = false;
      fbDiag = "NO-WIFI";
      Serial.println("WiFi disconnected! Retrying...");
      WiFi.begin(WIFI_SSIDS[0], WIFI_PASSWORD);
    }
  }

  // High-rate MPU-6050 sampling (200 Hz) if present
  if (mpuAvailable && (nowUs - lastSampleUs >= SAMPLE_INTERVAL_US)) {
    lastSampleUs = nowUs;
    float ax, ay, az;
    if (mpuReadAccel(ax, ay, az)) {
      if (!baseTiltCaptured) {
        baseAx = ax; baseAy = ay; baseAz = az;
        baseTiltCaptured = true;
      }
      float dot = baseAx * ax + baseAy * ay + baseAz * az;
      float m1 = sqrtf(baseAx * baseAx + baseAy * baseAy + baseAz * baseAz);
      float m2 = sqrtf(ax * ax + ay * ay + az * az);
      float cosT = (m1 * m2 > 1e-5f) ? constrain(dot / (m1 * m2), -1.0f, 1.0f) : 1.0f;
      tiltDeviationDeg = acosf(cosT) * 57.29578f;

      vibBuf[vibIdx++] = m2;
      if (vibIdx >= VIB_WINDOW_SAMPLES) {
        vibIdx = 0;
        computeVibrationFeatures();
      }
    }
  } else if (!mpuAvailable && DEMO_MODE_FALLBACK) {
    generateDemoVibration();
  }

  calculateRPM();
  readCurrentSensor();
  updateCycleTracker();
  updateAlerts();

  // Local display & Serial every 500ms
  if (now - lastDisplayTime >= 500) {
    updateOLED();
    printSensorData();
    lastDisplayTime = now;
  }

  // Firebase upload every 2s
  if (now - lastFirebaseTime >= 2000) {
    uploadFirebaseData();
    lastFirebaseTime = now;
  }

  delay(2);
}
