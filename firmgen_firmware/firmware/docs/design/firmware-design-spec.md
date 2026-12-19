# Firmware Design Specification — drillguard

> **Document status:** complete, all checks passed.

| Field | Value |
| --- | --- |
| Document ID | FDS-DRILLGUARD-001 |
| Project | drillguard |
| PIR revision | 84e7c69141c83e31034ec224afe88a9a |
| Board | glyph-s3 |
| Target | esp32s3 |
| Generated | 2026-12-18 04:31 UTC |
| Analysed files | 24 |
| Diagrams reviewed | not yet |
| Requirements workbook | none linked |
| Status | Generated from the as-built project |

> Generation rule: unresolved implementation details are surfaced as editable parameters or design decisions. They are not silently converted into fixed product behavior.

## 1. Purpose and Scope

### 1.1 Source Basis

| Source | Use in this specification |
| --- | --- |
| Analysed project sources (24 files) | Primary input. Every module, task flow, pin binding and partition in this document is read from these files. |
| PIR revision 84e7c69141c83e31034ec224afe88a9a | The exact analysis this document describes. Regenerating after a source change produces a different revision. |
| Board record glyph-s3 | Board-level resolution of pin names, peripherals and connectors. |
| Target esp32s3 | Device capability reference for the peripherals the firmware configures. |

### 1.2 Modelling Basis

The structure of this document follows the information content of an IEEE 1016 software design description and the viewpoint structure of ISO/IEC/IEEE 42010. Interaction diagrams use UML sequence notation. The structure is a reference template; it does not claim certification to those standards.

### 1.4 Analysed Source Inventory

| File | Module | Module kind | Facts read from this file |
| --- | --- | --- | --- |
| CMakeLists.txt | — | — | read; no facts cited from it |
| firmware/app/app.c | app | application | 1 include dependency(ies) |
| firmware/app/app.h | app | application | read; no facts cited from it |
| firmware/bsp/board.c | bsp | board | read; no facts cited from it |
| firmware/bsp/board.h | bsp | board | 1 include dependency(ies) |
| firmware/configs/app_config.h | configs | configuration | 7 topology element(s) |
| firmware/configs/build_config.h | configs | configuration | read; no facts cited from it |
| firmware/configs/feature_config.h | configs | configuration | read; no facts cited from it |
| firmware/configs/platform_config.h | configs | configuration | read; no facts cited from it |
| firmware/interfaces/drillguard_port.h | interfaces | module | read; no facts cited from it |
| firmware/modules/drillguard.c | modules | module | read; no facts cited from it |
| firmware/modules/drillguard.h | modules | module | 1 include dependency(ies) |
| firmware/osal/osal.h | osal | abstraction | read; no facts cited from it |
| firmware/platforms/esp32/drillguard_port.c | platforms/esp32 | platform | 8 topology element(s); 3 include dependency(ies); 67 control-flow step(s) |
| firmware/platforms/esp32/osal_freertos.c | platforms/esp32 | platform | 1 include dependency(ies) |
| firmware/utils/helpers/helpers.c | utils/helpers | utility | read; no facts cited from it |
| firmware/utils/helpers/helpers.h | utils/helpers | utility | read; no facts cited from it |
| firmware/utils/logger/logger.c | utils/logger | utility | read; no facts cited from it |
| firmware/utils/logger/logger.h | utils/logger | utility | read; no facts cited from it |
| main/CMakeLists.txt | — | — | read; no facts cited from it |
| main/entry.c | main | entrypoint | 1 topology element(s); 1 include dependency(ies) |
| main/firmgen_sources.cmake | — | — | read; no facts cited from it |
| sdkconfig | — | — | read; no facts cited from it |
| sdkconfig.defaults | — | — | read; no facts cited from it |

## 2. System Context and Wiring Topology

> The diagrams in this document have not been marked reviewed in the Firmware Topology panel. They describe the analysed project as it stands; review them there before treating this document as approved.

**Figure 1.** Wiring and external connectivity topology.

```mermaid
flowchart LR
    boot(["Boot / app_main"])
    current_gpio["CURRENT GPIO #40;GPIO 1, APP_CURRENT_GPIO#41;<br/>pin=1"]
    rpm_gpio["RPM GPIO #40;GPIO 7, APP_RPM_GPIO#41;<br/>pin=7"]
    cycle_gpio["CYCLE GPIO #40;GPIO 6, APP_CYCLE_GPIO#41;<br/>pin=6"]
    green_gpio["GREEN GPIO #40;GPIO 15, APP_GREEN_GPIO#41;<br/>pin=15"]
    red_gpio["RED GPIO #40;GPIO 16, APP_RED_GPIO#41;<br/>pin=16"]
    buzzer_gpio["BUZZER GPIO #40;GPIO 17, APP_BUZZER_GPIO#41;<br/>pin=17"]
    dg_process("Task dg_process")
    dg_comms("Task dg_comms")
    dg_acquire("Task dg_acquire")
    i2c["APP I2C Device<br/>scl=9 sda=8"]
    adc_reader["ADC Reader"]
    timer_node["Timer"]
    boot -->|spawns| dg_process
    boot -->|spawns| dg_comms
    boot -->|spawns| dg_acquire
    dg_acquire -->|reads| cycle_gpio
    boot -->|initializes| i2c
    boot -->|initializes| adc_reader
    boot -->|initializes| timer_node
    boot --> green_gpio
    boot --> red_gpio
    boot --> buzzer_gpio
    dg_acquire -->|reads| current_gpio
    dg_acquire -->|reads| rpm_gpio
```

### 2.1 Wiring Control Table

| Connection | Baseline | Editability | Verification |
| --- | --- | --- | --- |
| APP I2C Device SCL | GPIO 9 | Platform — regenerated from the board configuration | Bus address acknowledges; pull-ups present. |
| APP I2C Device SDA | GPIO 8 | Platform — regenerated from the board configuration | Bus address acknowledges; pull-ups present. |
| BUZZER GPIO (GPIO 17, APP_BUZZER_GPIO) | GPIO 17 | User — editable in the node inspector | Pin is input-capable at the expected level. |
| CURRENT GPIO (GPIO 1, APP_CURRENT_GPIO) | GPIO 1 | User — editable in the node inspector | Pin is input-capable at the expected level. |
| CYCLE GPIO (GPIO 6, APP_CYCLE_GPIO) | GPIO 6 | User — editable in the node inspector | Pin is input-capable at the expected level. |
| GREEN GPIO (GPIO 15, APP_GREEN_GPIO) | GPIO 15 | User — editable in the node inspector | Pin is input-capable at the expected level. |
| RED GPIO (GPIO 16, APP_RED_GPIO) | GPIO 16 | User — editable in the node inspector | Pin is input-capable at the expected level. |
| RPM GPIO (GPIO 7, APP_RPM_GPIO) | GPIO 7 | User — editable in the node inspector | Pin is input-capable at the expected level. |

### 2.2 Dynamic Design Parameters

| Parameter group | Resolved baseline | Still requires decision |
| --- | --- | --- |
| Peripherals | 8 peripheral(s): APP I2C Device, ADC Reader, BUZZER GPIO (GPIO 17, APP_BUZZER_GPIO), CURRENT GPIO (GPIO 1, APP_CURRENT_GPIO), CYCLE GPIO (GPIO 6, APP_CYCLE_GPIO), GREEN GPIO (GPIO 15, APP_GREEN_GPIO), RED GPIO (GPIO 16, APP_RED_GPIO), RPM GPIO (GPIO 7, APP_RPM_GPIO); buses: i2c |  |
| Runtime | 3 task(s): dg_acquire_task (aperiodic), dg_comms_task (aperiodic), dg_process_task (aperiodic) |  |

### 2.3 Peripheral and Interface Configuration

| Element | Type | Configured values | Source |
| --- | --- | --- | --- |
| Boot / app_main | system_init | target = esp32s3 | main/entry.c |
| CURRENT GPIO (GPIO 1, APP_CURRENT_GPIO) | gpio_input | pin = 1 | firmware/configs/app_config.h |
| RPM GPIO (GPIO 7, APP_RPM_GPIO) | gpio_input | pin = 7 | firmware/configs/app_config.h |
| CYCLE GPIO (GPIO 6, APP_CYCLE_GPIO) | gpio_input | pin = 6 | firmware/configs/app_config.h |
| GREEN GPIO (GPIO 15, APP_GREEN_GPIO) | gpio_input | pin = 15 | firmware/configs/app_config.h:13 |
| RED GPIO (GPIO 16, APP_RED_GPIO) | gpio_input | pin = 16 | firmware/configs/app_config.h:14 |
| BUZZER GPIO (GPIO 17, APP_BUZZER_GPIO) | gpio_input | pin = 17 | firmware/configs/app_config.h:15 |
| Task dg_process | rtos_task | period_ms = 0.0; priority = 5; stack_size = 4096; task_name = dg_process | firmware/platforms/esp32/drillguard_port.c |
| Task dg_comms | rtos_task | period_ms = 0.0; priority = 5; stack_size = 4096; task_name = dg_comms | firmware/platforms/esp32/drillguard_port.c |
| Task dg_acquire | rtos_task | period_ms = 0.0; priority = 5; stack_size = 4096; task_name = dg_acquire | firmware/platforms/esp32/drillguard_port.c |
| APP I2C Device | i2c_device | address = 0x68; clock_hz = 100000; pin_bindings.scl = 9; pin_bindings.sda = 8; scl_pin = 9; sda_pin = 8 | firmware/configs/app_config.h |
| ADC Reader | adc_reader | attenuation = 11db; sample_rate_hz = 100.0 | firmware/platforms/esp32/drillguard_port.c |
| Timer | timer_node | auto_reload = true; period_ms = 1000.0; timer_name = periodic_timer | firmware/platforms/esp32/drillguard_port.c |

## 3. High-Level Design (HLD)

**Figure 2.** High-level layered firmware architecture and dependency direction.

```mermaid
flowchart TD
  subgraph Startup["Startup"]
    entry["ESP-IDF entry<br/>main/entry.c: app_main"]
    app["Application start<br/>firmware/app/app.c: app_start"]
    port["ESP32-S3 runtime setup<br/>firmware/platforms/esp32/drillguard_port.c: drillguard_p…"]
    entry -->|app_start| app
    app -->|drillguard_port_start| port
  end

  subgraph Runtime["DrillGuard runtime"]
    acquire["Sensor acquisition task<br/>dg_acquire_task"]
    process["Sample processing task<br/>dg_process_task"]
    comms["USB communications task<br/>dg_comms_task"]
    analysis["Vibration and machine-state analysis<br/>firmware/modules/drillguard.c: dg_feed"]
    port -->|xTaskCreate| acquire
    port -->|xTaskCreate| process
    port -->|xTaskCreate| comms
    acquire -->|sample_queue| process
    process -->|dg_feed| analysis
    process -->|snapshot_queue| acquire
    process -->|snapshot_queue| comms
  end

  subgraph Sensors["Acquisition inputs"]
    i2c["I2C bus<br/>SDA GPIO 8, SCL GPIO 9"]
    mpu["Accelerometer<br/>MPU address 0x68"]
    adc["Current sensor ADC input<br/>ADC channel 0, GPIO 1"]
    cycle["Cycle sensor input<br/>GPIO 6"]
    rpm["RPM pulse input<br/>GPIO 7"]
    rpm_isr["RPM edge capture<br/>dg_rpm_interrupt"]
    i2c -->|i2c_master_transmit_receive| mpu
    mpu -->|acceleration samples| acquire
    adc -->|adc_oneshot_read| acquire
    cycle -->|gpio_get_level| acquire
    rpm -->|falling-edge interrupt| rpm_isr
    rpm_isr -->|captured pulse period| acquire
  end

  subgraph LocalOutputs["Local indication"]
    green["Green status LED<br/>GPIO 15"]
    red["Red alarm LED<br/>GPIO 16"]
    buzzer["Buzzer driver<br/>GPIO 17"]
    acquire -->|gpio_set_level| green
    acquire -->|gpio_set_level| red
    acquire -->|gpio_set_level| buzzer
  end

  subgraph Display["Display"]
    oled["OLED display<br/>I2C address 0x3C or 0x3D"]
    acquire -->|i2c_master_transmit| i2c
    i2c -->|I2C transactions| oled
  end

  subgraph HostLink["Host link"]
    usb["USB Serial/JTAG<br/>ESP-IDF USB Serial/JTAG"]
    comms -->|USB command and telemetry I/O| usb
  end
```

### 3.1 Architectural Layers

| Layer | Source modules | Runtime and hardware elements |
| --- | --- | --- |
| Application | app, main | Task dg_process, Task dg_comms, Task dg_acquire, Timer |
| Platform and drivers | bsp, osal, platforms/esp32 | CURRENT GPIO (GPIO 1, APP_CURRENT_GPIO), RPM GPIO (GPIO 7, APP_RPM_GPIO), CYCLE GPIO (GPIO 6, APP_CYCLE_GPIO), GREEN GPIO (GPIO 15, APP_GREEN_GPIO), RED GPIO (GPIO 16, APP_RED_GPIO), BUZZER GPIO (GPIO 17, APP_BUZZER_GPIO), APP I2C Device, ADC Reader |
| Configuration and support | configs, utils/helpers, utils/logger | Boot / app_main |

### 3.2 Runtime Task Model

| Task | Nominal trigger | Owns / calls | Blocking policy |
| --- | --- | --- | --- |
| dg_process (dg_process_task) | Event driven; no period established | snprintf(ack.text), ESP_LOGE(TAG) | Decision Required — priority and stack size are not established by static analysis |
| dg_comms (dg_comms_task) | Event driven; no period established | ESP_LOGW(TAG), snprintf(tx) | Decision Required — priority and stack size are not established by static analysis |
| dg_acquire (dg_acquire_task) | Event driven; no period established | gpio_get_level(BOARD_CYCLE_GPIO), adc_oneshot_read(adc), adc_cali_raw_to_voltage(calibration), i2c_master_transmit_receive(mpu), i2c_master_probe(bus), ESP_LOGI(TAG) | Decision Required — priority and stack size are not established by static analysis |

### 3.4 Build Components

| Component | Path | Requires | Source files |
| --- | --- | --- | --- |
| main | main/CMakeLists.txt | esp_driver_gpio, esp_driver_i2c, esp_adc, esp_driver_usb_serial_jtag, esp_timer, esp_wifi, esp_event, nvs_flash, freertos, log | — |

## 4. Low-Level Design (LLD)

**Figure 3.** Low-level module contracts and runtime control flow.

```mermaid
flowchart TD
  subgraph AcquireTask["dg_acquire task"]
    a_wait["Wait for sample-timer notification<br/>firmware/platforms/esp32/drillguard_port.c: …"]
    a_read["Read RPM, cycle input, ADC, and MPU sample<br/>firmware/platforms/esp32/drillguard_…"]
    a_queue["Queue sample for processing<br/>firmware/platforms/esp32/drillguard_port.c: dg_acqu…"]
    a_snapshot["Read latest result and check safety conditions<br/>firmware/platforms/esp32/drillgu…"]
    a_valid{"Is the sample and latest result safe? — firmware/platforms/esp32/drillguard_por…"}
    a_alert["Drive LEDs and buzzer from selected state<br/>firmware/platforms/esp32/drillguard_p…"]
    a_recover["Advance sensor or OLED recovery, or display update<br/>firmware/platforms/esp32/dri…"]
    a_wait --> a_read
    a_read --> a_queue
    a_queue --> a_snapshot
    a_snapshot --> a_valid
    a_valid -->|yes| a_alert
    a_valid -->|no, use abnormal alarm state| a_alert
    a_alert --> a_recover
    a_recover -->|next 5 ms timer notification| a_wait
  end

  subgraph ProcessTask["dg_process task"]
    p_receive["Receive queued acquisition record<br/>firmware/platforms/esp32/drillguard_port.c: d…"]
    p_feed["Update calibration, features, cycles, and state<br/>firmware/modules/drillguard.c: …"]
    p_ready{"Is a result or event ready to publish? — firmware/platforms/esp32/drillguard_po…"}
    p_snapshot["Publish result snapshot<br/>firmware/platforms/esp32/drillguard_port.c: dg_process_…"]
    p_receive --> p_feed
    p_feed --> p_ready
    p_ready -->|yes| p_snapshot
    p_ready -->|no| p_receive
    p_snapshot --> p_receive
  end

  subgraph CommsTask["dg_comms task"]
    c_wait["Service USB communications<br/>firmware/platforms/esp32/drillguard_port.c: dg_comms…"]
    c_command{"Was a USB command received? — firmware/platforms/esp32/drillguard_port.c: dg_co…"}
    c_apply["Apply command to processing context<br/>firmware/platforms/esp32/drillguard_port.c:…"]
    c_reply["Send command acknowledgment or telemetry over USB<br/>firmware/platforms/esp32/dril…"]
    c_wait --> c_command
    c_command -->|yes| c_apply
    c_apply --> c_reply
    c_command -->|no| c_reply
    c_reply --> c_wait
  end
```

**Figure 4.** Peripheral service state machine for initialisation, fault containment and controlled recovery.

```mermaid
flowchart LR
    state_entry(("dg_process_task entry<br/>start of cycle"))
    state_f1("Task dg_process_task<br/>firmware/platforms/esp32/drillguard_port.c:273")
    state_f2("dg_init#40;&context#41;<br/>firmware/platforms/esp32/drillguard_port.c:276")
    state_f3("Loop forever<br/>firmware/platforms/esp32/drillguard_port.c:278")
    state_f4{"#40;xQueueReceive#40;sample_queue, &re… — firmware/platforms/esp32/drillguard_port.c:280"}
    state_f5{"#40;prior_drops != sample_drops#41; — firmware/platforms/esp32/drillguard_port.c:281"}
    state_f6("dg_feed#40;&context#41;<br/>firmware/platforms/esp32/drillguard_port.c:282")
    state_f7{"#40;xQueueReceive#40;command_queue, &c… — firmware/platforms/esp32/drillguard_port.c:285"}
    state_f8("dg_command#40;&context#41;<br/>firmware/platforms/esp32/drillguard_port.c:286")
    state_f9("snprintf#40;ack.text#41;<br/>firmware/platforms/esp32/drillguard_port.c:288")
    state_f10{"#40;length #lt; 0 #124;#124; #40;size_t#41;length #gt;=… — firmware/platforms/esp32/drillguard_port.c:289"}
    state_f11{"#40;xQueueOverwrite#40;snapshot_queue,… — firmware/platforms/esp32/drillguard_port.c:293"}
    state_f12(("ESP_LOGE#40;TAG#41;<br/>firmware/platforms/esp32/drillguard_port.c:293"))
    state_f13{"#40;context.result.cycle_event && x… — firmware/platforms/esp32/drillguard_port.c:294"}
    state_entry --> state_f1
    state_f1 --> state_f2
    state_f2 --> state_f3
    state_f3 --> state_f4
    state_f4 -->|yes| state_f5
    state_f5 --> state_f6
    state_f6 --> state_f7
    state_f7 -->|yes| state_f8
    state_f8 --> state_f9
    state_f9 --> state_f10
    state_f10 --> state_f11
    state_f11 -->|yes| state_f12
    state_f12 --> state_f13
    state_f13 -.->|next cycle| state_entry
```

### 4.1 Module Contracts

| Module | Kind | Files | Depends on | Trace |
| --- | --- | --- | --- | --- |
| app | application | 2 | interfaces | firmware/app/app.c:3 |
| bsp | board | 2 | configs | firmware/bsp/board.h:4 |
| configs | configuration | 4 | — | configs |
| interfaces | module | 1 | — | interfaces |
| main | entrypoint | 1 | app | main/entry.c:2 |
| modules | module | 2 | configs | firmware/modules/drillguard.h:6 |
| osal | abstraction | 1 | — | osal |
| platforms/esp32 | platform | 2 | bsp, interfaces, modules, osal | firmware/platforms/esp32/drillguard_port.c:5 |
| utils/helpers | utility | 2 | — | utils/helpers |
| utils/logger | utility | 2 | — | utils/logger |

### 4.3 Failure Handling

| Condition | Handling | Trace |
| --- | --- | --- |
| (xQueueReceive(sample_queue, &record, p… | Branches the cycle of dg_process_task. | firmware/platforms/esp32/drillguard_port.c:280 |
| (prior_drops != sample_drops) | Branches the cycle of dg_process_task. | firmware/platforms/esp32/drillguard_port.c:281 |
| (xQueueReceive(command_queue, &command,… | Branches the cycle of dg_process_task. | firmware/platforms/esp32/drillguard_port.c:285 |
| (length < 0 \|\| (size_t)length >= sizeof… | Branches the cycle of dg_process_task. | firmware/platforms/esp32/drillguard_port.c:289 |
| (xQueueOverwrite(snapshot_queue, &snaps… | Branches the cycle of dg_process_task. | firmware/platforms/esp32/drillguard_port.c:293 |
| ESP_LOGE(TAG) | Error path of dg_process_task. | firmware/platforms/esp32/drillguard_port.c:293 |
| (context.result.cycle_event && xQueueSe… | Branches the cycle of dg_process_task. | firmware/platforms/esp32/drillguard_port.c:294 |
| (byte == '\r') | Branches the cycle of dg_comms_task. | firmware/platforms/esp32/drillguard_port.c:348 |
| (byte == '\n') | Branches the cycle of dg_comms_task. | firmware/platforms/esp32/drillguard_port.c:349 |
| (!discard_line && command_length > 0U) | Branches the cycle of dg_comms_task. | firmware/platforms/esp32/drillguard_port.c:351 |
| (xQueueSend(command_queue, &command, 0U… | Branches the cycle of dg_comms_task. | firmware/platforms/esp32/drillguard_port.c:352 |
| ESP_LOGW(TAG) | Error path of dg_comms_task. | firmware/platforms/esp32/drillguard_port.c:352 |
| (discard_line) | Branches the cycle of dg_comms_task. | firmware/platforms/esp32/drillguard_port.c:353 |
| ESP_LOGW(TAG) | Error path of dg_comms_task. | firmware/platforms/esp32/drillguard_port.c:353 |
| ((unsigned char)byte < 32U \|\| (unsigned… | Branches the cycle of dg_comms_task. | firmware/platforms/esp32/drillguard_port.c:355 |
| (!discard_line) | Branches the cycle of dg_comms_task. | firmware/platforms/esp32/drillguard_port.c:357 |
| (pending == 0U) | Branches the cycle of dg_comms_task. | firmware/platforms/esp32/drillguard_port.c:359 |
| (xQueueReceive(ack_queue, &ack, 0U) == … | Branches the cycle of dg_comms_task. | firmware/platforms/esp32/drillguard_port.c:362 |
| (xQueueReceive(event_queue, &snapshot, … | Branches the cycle of dg_comms_task. | firmware/platforms/esp32/drillguard_port.c:365 |
| ((uint32_t)(now_ms - last_telemetry) >=… | Branches the cycle of dg_comms_task. | firmware/platforms/esp32/drillguard_port.c:367 |
| (pending > 0U) | Branches the cycle of dg_comms_task. | firmware/platforms/esp32/drillguard_port.c:373 |
| (written > 0) | Branches the cycle of dg_comms_task. | firmware/platforms/esp32/drillguard_port.c:375 |
| (sent == pending) | Branches the cycle of dg_comms_task. | firmware/platforms/esp32/drillguard_port.c:376 |
| (!sample->timing_valid) | Branches the cycle of dg_acquire_task. | firmware/platforms/esp32/drillguard_port.c:225 |
| (mpu_ready) | Branches the cycle of dg_acquire_task. | firmware/platforms/esp32/drillguard_port.c:233 |
| (sample->mpu_valid) | Branches the cycle of dg_acquire_task. | firmware/platforms/esp32/drillguard_port.c:237 |
| (xQueueSend(sample_queue, &record, 0U) … | Branches the cycle of dg_acquire_task. | firmware/platforms/esp32/drillguard_port.c:245 |
| (xQueuePeek(snapshot_queue, &snapshot, … | Branches the cycle of dg_acquire_task. | firmware/platforms/esp32/drillguard_port.c:246 |
| (sensor_fault \|\| !sample->timing_valid … | Branches the cycle of dg_acquire_task. | firmware/platforms/esp32/drillguard_port.c:251 |
| ((uint64_t)esp_timer_get_time() - now_u… | Branches the cycle of dg_acquire_task. | firmware/platforms/esp32/drillguard_port.c:256 |
| (!mpu_ready \|\| !oled_ready) | Branches the cycle of dg_acquire_task. | firmware/platforms/esp32/drillguard_port.c:257 |
| (++display_divider >= 4U) | Branches the cycle of dg_acquire_task. | firmware/platforms/esp32/drillguard_port.c:258 |
| (!mpu_ready && scan_address <= DG_SCAN_… | Branches the cycle of dg_acquire_task. | firmware/platforms/esp32/drillguard_port.c:261 |
| (error == ESP_OK) | Branches the cycle of dg_acquire_task. | firmware/platforms/esp32/drillguard_port.c:264 |
| (scan_address > DG_SCAN_LAST) | Branches the cycle of dg_acquire_task. | firmware/platforms/esp32/drillguard_port.c:266 |

### 4.4 Include Dependencies

| From | To | Via | Symbol | Trace |
| --- | --- | --- | --- | --- |
| app | interfaces | include | drillguard_port.h | firmware/app/app.c:3 |
| bsp | configs | include | app_config.h | firmware/bsp/board.h:4 |
| main | app | include | app.h | main/entry.c:2 |
| modules | configs | include | app_config.h | firmware/modules/drillguard.h:6 |
| platforms/esp32 | bsp | include | board.h | firmware/platforms/esp32/drillguard_port.c:5 |
| platforms/esp32 | interfaces | include | drillguard_port.h | firmware/platforms/esp32/drillguard_port.c:3 |
| platforms/esp32 | modules | include | drillguard.h | firmware/platforms/esp32/drillguard_port.c:4 |
| platforms/esp32 | osal | include | osal.h | firmware/platforms/esp32/osal_freertos.c:1 |

## 5. Sequence Diagrams

**Figure 5.** Startup and initialisation sequence.

```mermaid
sequenceDiagram
    autonumber
    participant boot as Boot / app_main
    participant i2c as APP I2C Device
    participant adc_reader as ADC Reader
    participant buzzer_gpio as BUZZER GPIO (GPIO 17, APP_BUZZER_GPIO)
    participant current_gpio as CURRENT GPIO (GPIO 1, APP_CURRENT_GPIO)
    participant cycle_gpio as CYCLE GPIO (GPIO 6, APP_CYCLE_GPIO)
    participant green_gpio as GREEN GPIO (GPIO 15, APP_GREEN_GPIO)
    participant red_gpio as RED GPIO (GPIO 16, APP_RED_GPIO)
    participant rpm_gpio as RPM GPIO (GPIO 7, APP_RPM_GPIO)
    participant dg_acquire
    participant dg_comms
    participant dg_process
    boot->>i2c: configure scl=9 sda=8
    i2c-->boot: ready or error
    boot->>adc_reader: configure adc_reader
    adc_reader-->boot: ready or error
    boot->>buzzer_gpio: configure pin=17
    buzzer_gpio-->boot: ready or error
    boot->>current_gpio: configure pin=1
    current_gpio-->boot: ready or error
    boot->>cycle_gpio: configure pin=6
    cycle_gpio-->boot: ready or error
    boot->>green_gpio: configure pin=15
    green_gpio-->boot: ready or error
    boot->>red_gpio: configure pin=16
    red_gpio-->boot: ready or error
    boot->>rpm_gpio: configure pin=7
    rpm_gpio-->boot: ready or error
    boot->>dg_acquire: start dg_acquire_task
    boot->>dg_comms: start dg_comms_task
    boot->>dg_process: start dg_process_task
```

**Figure 6.** Normal acquisition, processing and output sequence.

```mermaid
sequenceDiagram
  participant Boot as app_main and app_start
  participant Port as DrillGuard ESP32 runtime
  participant Timer as Sample timer
  participant Acquire as dg_acquire task
  participant Sensors as ADC, GPIO, and MPU
  participant RPM as RPM edge capture
  participant Process as dg_process task
  participant Analysis as dg_feed analysis
  participant Indication as LEDs and buzzer
  participant OLED as I2C OLED
  participant Comms as dg_comms task
  participant USB as USB Serial/JTAG

  Boot->>Port: Start runtime with drillguard_port_start
  Port->>Acquire: Create acquisition task
  Port->>Process: Create processing task
  Port->>Comms: Create communications task
  loop Sample timer notifications at APP_SAMPLE_US 5000
    Timer->>Acquire: Notify acquisition task
    RPM-->>Acquire: Provide captured pulse period
    Acquire->>Sensors: Read ADC channel 0 and cycle GPIO 6
    Acquire->>Sensors: Read MPU acceleration over I2C GPIO 8 and 9
    Acquire->>Process: Queue timestamped sample
    Process->>Analysis: Call dg_feed with sample
    Analysis-->>Process: Update calibration, features, and machine state
    Process-->>Acquire: Publish latest result snapshot
    Acquire->>Acquire: Check sample validity, freshness, and current limit
    alt Safety condition fails or result is stale
      Acquire->>Indication: Assert abnormal alarm outputs
    else Sample and result pass checks
      Acquire->>Indication: Drive outputs from result state
    end
    opt OLED ready for update
      Acquire->>OLED: Send display position or frame chunk over I2C
    end
    opt USB command or telemetry work
      Comms->>USB: Read command and write acknowledgment or telemetry
    end
  end
```

**Figure 7.** Fault detection and controlled recovery sequence.

*Not drawn — a fault recovery sequence needs both a task flow with an error path and a diagnostics or logging sink to report it to. This project does not have both.*

**Figure 8.** Validated and atomic configuration update sequence.

```mermaid
sequenceDiagram
    autonumber
    actor client as Operator
    participant config_service as configs
    participant consumers as Configured consumers
    client->>config_service: proposed configuration set
    alt every value within bounds
        config_service->>consumers: apply as one coherent set
        config_service-->client: accepted
    else any value invalid
        config_service-->client: rejected#59; previous configuration kept
    end
```

**Figure 9.** Secure firmware download, verification, staging and activation sequence.

*Not drawn — no firmware update surface was found: no OTA or update node, and no OTA partition.*

## 6. Security and Update Design

### 6.1 Security and Update Surface

| Surface | Found in the analysed project | Consequence for this design |
| --- | --- | --- |
| Update slot | No OTA partition among the 0 declared | The image can only be replaced over the wire by re-flashing. |
| Update service | No OTA or update element in the topology | Figure 9 is not drawn; there is no update flow to verify. |
| Secure boot and flash encryption | Not visible to static source analysis | Confirm against the build configuration; this document cannot establish either. |

## 7. Timing and Resource Budget

| Budget item | Requirement / baseline | Design status | Closure evidence |
| --- | --- | --- | --- |
| Task priorities and stack sizes | Not established by static analysis | Decision Required | Scheduler configuration review plus stack high-water measurement. |
| Flash, RAM and CPU headroom | Not established by static analysis | Decision Required | Map file plus runtime resource measurement. |

## 8. Design Decision Register

> The analyser recorded no unresolved parameter at this revision, so there is no open decision to register here. Every parameter group in section 2.2 resolved to a baseline, and the items section 7 marks as requiring a decision are measurements rather than design choices.

## 9. Requirement-to-Design Traceability

> This project has neither a frozen specification nor a linked requirements workbook, so no requirement can be traced to a design element here. Freeze a specification from the Req. panel, or link a workbook from the project picker, to populate this section.

## 10. References

| Reference | Purpose |
| --- | --- |
| Board record glyph-s3 | Connector, pin and peripheral routing reference. |
| esp32s3 device documentation | Peripheral capability and electrical reference. |
| Project sources at revision 84e7c69141c83e31034ec224afe88a9a | The implementation this document describes. |

## 11. Consolidated Design Summary

### 11.1 The Design at a Glance

| Aspect | As built at this revision |
| --- | --- |
| Target | esp32s3 on board glyph-s3 |
| Analysed sources | 24 file(s) across 10 module(s) and 1 build component(s) |
| Topology | 13 element(s) and 12 connection(s), of which 12 are evidenced in source |
| Peripherals | APP I2C Device, ADC Reader, BUZZER GPIO (GPIO 17, APP_BUZZER_GPIO), CURRENT GPIO (GPIO 1, APP_CURRENT_GPIO), CYCLE GPIO (GPIO 6, APP_CYCLE_GPIO), GREEN GPIO (GPIO 15, APP_GREEN_GPIO), RED GPIO (GPIO 16, APP_RED_GPIO), RPM GPIO (GPIO 7, APP_RPM_GPIO) over i2c |
| Runtime | dg_acquire_task (aperiodic); dg_comms_task (aperiodic); dg_process_task (aperiodic) |
| Network | No network transport is configured |
| Storage | No partition table was read |
| Figures | 7 of 9 drawn; the remaining 2 state why they are not |
| Open design decisions | None recorded; every parameter group in §2.2 resolved |
| Requirement traceability | No frozen specification or workbook, so nothing is traced |
| Diagram review | Not yet marked reviewed; the figures describe the project as analysed |
| Analysis provenance | pir_maker-static-0.15.1 in hybrid_refine mode with model local_openai_proxy/gpt-6-luna; validation reports 0 error(s) and 0 warning(s) |

## 12. Appendix A — Term, API and Symbol Index

> Every term below is a name the body of this document uses, resolved against the 192 name(s) indexed from the 24 analysed source file(s). 38 term(s) are listed; 125 name-like token(s) in the document resolved to no recorded location and are omitted rather than listed without one.

| Term | Kind | Defined or referenced at | Where it appears in this document |
| --- | --- | --- | --- |
| APP_BUZZER_GPIO | macro | firmware/configs/app_config.h:15 | §2, §3, §11; figure 1, 5 |
| APP_CURRENT_GPIO | macro | firmware/configs/app_config.h:10 | §2, §3, §11; figure 1, 5 |
| APP_CYCLE_GPIO | macro | firmware/configs/app_config.h:12 | §2, §3, §11; figure 1, 5 |
| APP_GREEN_GPIO | macro | firmware/configs/app_config.h:13 | §2, §3, §11; figure 1, 5 |
| APP_RED_GPIO | macro | firmware/configs/app_config.h:14 | §2, §3, §11; figure 1, 5 |
| APP_RPM_GPIO | macro | firmware/configs/app_config.h:11 | §2, §3, §11; figure 1, 5 |
| APP_SAMPLE_US | macro | firmware/configs/app_config.h:17 | figure 6 |
| BOARD_CYCLE_GPIO | macro | firmware/bsp/board.h:9 | §3 |
| DG_SCAN_LAST | macro | firmware/platforms/esp32/drillguard_port.c:33 | §4 |
| ESP_LOGE | external API | firmware/platforms/esp32/drillguard_port.c:74 | §3, §4; figure 4 |
| ESP_LOGI | external API | firmware/platforms/esp32/drillguard_port.c:153 | §3 |
| ESP_LOGW | external API | firmware/platforms/esp32/drillguard_port.c:141 | §3, §4 |
| adc_cali_raw_to_voltage | external API | firmware/platforms/esp32/drillguard_port.c:231 | §3 |
| adc_oneshot_read | external API | firmware/platforms/esp32/drillguard_port.c:230 | §3; figure 2 |
| app_main | function | main/entry.c:4 | §2, §3; figure 1, 2, 5, 6 |
| app_start | function | firmware/app/app.c:4 | figure 2, 6 |
| dg_acquire_task | function | firmware/platforms/esp32/drillguard_port.c:207 | §2, §3, §4, §11; figure 2, 5 |
| dg_command | function | firmware/modules/drillguard.c:202 | figure 4 |
| dg_comms_task | function | firmware/platforms/esp32/drillguard_port.c:334 | §2, §3, §4, §11; figure 2, 5 |
| dg_feed | function | firmware/modules/drillguard.c:135 | figure 2, 4, 6 |
| dg_init | function | firmware/modules/drillguard.c:23 | figure 4 |
| dg_process_task | function | firmware/platforms/esp32/drillguard_port.c:272 | §2, §3, §4, §11; figure 2, 4, 5 |
| dg_rpm_interrupt | function | firmware/platforms/esp32/drillguard_port.c:88 | figure 2 |
| drillguard_port_start | function | firmware/platforms/esp32/drillguard_port.c:434 | figure 2, 6 |
| esp_timer_get_time | external API | firmware/platforms/esp32/drillguard_port.c:91 | §4 |
| gpio_get_level | external API | firmware/platforms/esp32/drillguard_port.c:228 | §3; figure 2 |
| gpio_set_level | external API | firmware/platforms/esp32/drillguard_port.c:73 | figure 2 |
| i2c_master_probe | external API | firmware/platforms/esp32/drillguard_port.c:157 | §3 |
| i2c_master_transmit | external API | firmware/platforms/esp32/drillguard_port.c:128 | figure 2 |
| i2c_master_transmit_receive | external API | firmware/platforms/esp32/drillguard_port.c:140 | §3; figure 2 |
| mpu_ready | variable | firmware/platforms/esp32/drillguard_port.c:63 | §4 |
| sample_drops | variable | firmware/platforms/esp32/drillguard_port.c:61 | §4; figure 4 |
| sample_queue | variable | firmware/platforms/esp32/drillguard_port.c:49 | §4; figure 2, 4 |
| xQueueOverwrite | external API | firmware/platforms/esp32/drillguard_port.c:293 | §4; figure 4 |
| xQueuePeek | external API | firmware/platforms/esp32/drillguard_port.c:246 | §4 |
| xQueueReceive | external API | firmware/platforms/esp32/drillguard_port.c:280 | §4; figure 4 |
| xQueueSend | external API | firmware/platforms/esp32/drillguard_port.c:245 | §4 |
| xTaskCreate | external API | firmware/platforms/esp32/drillguard_port.c:448 | figure 2 |

