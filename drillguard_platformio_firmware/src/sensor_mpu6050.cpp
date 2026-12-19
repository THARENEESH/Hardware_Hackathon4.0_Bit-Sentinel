#include "sensor_mpu6050.h"
#include <math.h>

namespace {
constexpr uint8_t REG_SMPLRT_DIV   = 0x19;
constexpr uint8_t REG_CONFIG       = 0x1A;
constexpr uint8_t REG_ACCEL_CONFIG = 0x1C;
constexpr uint8_t REG_ACCEL_XOUT_H = 0x3B;
constexpr uint8_t REG_PWR_MGMT_1   = 0x6B;
constexpr uint8_t REG_WHO_AM_I     = 0x75;
constexpr float   ACCEL_LSB_PER_G  = 8192.0f; // +/- 4g range
constexpr float   SAMPLE_FS_HZ     = 1000000.0f / static_cast<float>(SAMPLE_INTERVAL_US);
constexpr float   TWO_PI_F         = 6.28318530718f;
}

bool SensorMPU6050::begin(TwoWire& wire) {
    _wire = &wire;
    _wire->beginTransmission(ADDR_MPU6050);
    _wire->write(REG_WHO_AM_I);
    if (_wire->endTransmission(false) != 0) {
        _connected = false;
        _stats.ok = false;
        return false;
    }
    if (_wire->requestFrom(ADDR_MPU6050, static_cast<uint8_t>(1)) != 1) {
        _connected = false;
        _stats.ok = false;
        return false;
    }
    uint8_t who = _wire->read();
    if (who != 0x68 && who != 0x70 && who != 0x72) {
        _connected = false;
        _stats.ok = false;
        return false;
    }

    // Wake device, set DLPF ~94 Hz, +/- 4g full scale, sample rate divider
    bool ok = writeReg(REG_PWR_MGMT_1, 0x01)
           && writeReg(REG_CONFIG, 0x02)
           && writeReg(REG_ACCEL_CONFIG, 0x08) // +/- 4g
           && writeReg(REG_SMPLRT_DIV, 0x04);  // 200 Hz internal rate

    _connected = ok;
    _stats.ok = ok;
    _consecutiveErrors = 0;
    _idx = 0;
    return ok;
}

void SensorMPU6050::attemptReconnect() {
    if (_wire) {
        begin(*_wire);
    }
}

bool SensorMPU6050::writeReg(uint8_t reg, uint8_t val) {
    _wire->beginTransmission(ADDR_MPU6050);
    _wire->write(reg);
    _wire->write(val);
    return _wire->endTransmission(true) == 0;
}

bool SensorMPU6050::readAccelRaw(int16_t& ax, int16_t& ay, int16_t& az) {
    _wire->beginTransmission(ADDR_MPU6050);
    _wire->write(REG_ACCEL_XOUT_H);
    if (_wire->endTransmission(false) != 0) return false;
    if (_wire->requestFrom(ADDR_MPU6050, static_cast<uint8_t>(6)) != 6) return false;

    ax = static_cast<int16_t>((_wire->read() << 8) | _wire->read());
    ay = static_cast<int16_t>((_wire->read() << 8) | _wire->read());
    az = static_cast<int16_t>((_wire->read() << 8) | _wire->read());
    return true;
}

bool SensorMPU6050::sampleTick() {
    if (!_connected) {
        _stats.ok = false;
        return false;
    }

    int16_t rx = 0, ry = 0, rz = 0;
    if (!readAccelRaw(rx, ry, rz)) {
        _consecutiveErrors++;
        if (_consecutiveErrors >= 5) {
            _connected = false;
            _stats.ok = false;
        }
        return false;
    }
    _consecutiveErrors = 0;

    _lastAxG = static_cast<float>(rx) / ACCEL_LSB_PER_G;
    _lastAyG = static_cast<float>(ry) / ACCEL_LSB_PER_G;
    _lastAzG = static_cast<float>(rz) / ACCEL_LSB_PER_G;

    float mag = sqrtf(_lastAxG * _lastAxG + _lastAyG * _lastAyG + _lastAzG * _lastAzG);
    _bufMag[_idx++] = mag;

    if (_idx >= WINDOW_SAMPLES) {
        _idx = 0;
        computeWindowFeatures();
        return true;
    }
    return false;
}

void SensorMPU6050::computeWindowFeatures() {
    // 1. Remove static gravity/DC offset using window mean
    float mean = 0.0f;
    for (uint16_t i = 0; i < WINDOW_SAMPLES; ++i) {
        mean += _bufMag[i];
    }
    mean /= static_cast<float>(WINDOW_SAMPLES);

    float sumSq = 0.0f;
    float peak = 0.0f;
    float ac[WINDOW_SAMPLES];
    for (uint16_t i = 0; i < WINDOW_SAMPLES; ++i) {
        float v = _bufMag[i] - mean;
        ac[i] = v;
        sumSq += v * v;
        float av = fabsf(v);
        if (av > peak) peak = av;
    }

    float variance = sumSq / static_cast<float>(WINDOW_SAMPLES);
    float rms = sqrtf(variance);

    // 2. Real-input spectral magnitude (bins 1..N/2-1) for dominant vibration frequency
    float maxPower = 0.0f;
    uint16_t maxBin = 0;
    float totalEnergy = 0.0f;
    const uint16_t halfN = WINDOW_SAMPLES / 2;

    for (uint16_t k = 1; k < halfN; ++k) {
        float re = 0.0f;
        float im = 0.0f;
        float freqStep = TWO_PI_F * static_cast<float>(k) / static_cast<float>(WINDOW_SAMPLES);
        for (uint16_t n = 0; n < WINDOW_SAMPLES; ++n) {
            // Hann window reduces spectral leakage
            float hann = 0.5f * (1.0f - cosf(TWO_PI_F * static_cast<float>(n) / static_cast<float>(WINDOW_SAMPLES - 1)));
            float x = ac[n] * hann;
            float angle = freqStep * static_cast<float>(n);
            re += x * cosf(angle);
            im -= x * sinf(angle);
        }
        float power = (re * re + im * im) / static_cast<float>(WINDOW_SAMPLES);
        totalEnergy += power;
        if (power > maxPower) {
            maxPower = power;
            maxBin = k;
        }
    }

    _stats.ok = true;
    _stats.rmsG = rms;
    _stats.peakG = peak;
    _stats.varianceG2 = variance;
    _stats.dominantFreqHz = (static_cast<float>(maxBin) * SAMPLE_FS_HZ) / static_cast<float>(WINDOW_SAMPLES);
    _stats.spectralEnergy = totalEnergy;
    _stats.axG = _lastAxG;
    _stats.ayG = _lastAyG;
    _stats.azG = _lastAzG;
}
