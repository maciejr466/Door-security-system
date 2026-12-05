### Door-security-system
The door security system with ESP32 

## Parts and modules
* Esp32-S3 DevKitC-1 WROOM-1 N16R8 16MB FLASH WiFi Bluetooth USB-C
* RFID-RC522 module
* 1602A LCD display 16x2
* I2C converter for the LCD display PCF8574
* Presence sensor 24GHz FMCW HMMD mmWave S3KM1110 UART 3.3V
* RTC DS3231
* magnetic reed switch MC-38 NC
* 12V electric lock with an extendable bolt
* single-channel relay SRD-05vdc
* buzzer
* jumping wires and breadboard

## State Machine FSM

```mermaid
stateDiagram-v2
    [*] --> SLEEP

    SLEEP --> ACTIVE : Presence detected 
    ACTIVE --> SLEEP : No presence > 15s

    ACTIVE --> ACCESS_DENIED : Invalid RFID UID
    ACCESS_DENIED --> ACTIVE : After 2s

    ACTIVE --> UNLOCKED : Valid RFID UID
    UNLOCKED --> ACTIVE : Timeout 5s (door not opened)
    UNLOCKED --> DOOR_OPEN : Reed switch opened (HIGH)

    DOOR_OPEN --> DOOR_CLOSED : Reed switch closed (LOW)
    DOOR_CLOSED --> ACTIVE : After 2s

    state "ALARM (Forced Entry)" as TAMPER
    SLEEP --> TAMPER : Reed switch opened without authorizaton
    ACTIVE --> TAMPER : Reed switch opened without authorization
```

## Pinout summary 
| Component | Module Pin | ESP32 Pin | Notes |
| :--- | :--- | :--- | :--- |
| **Reed switch MC-38 NC** | `Wire 1 / Wire 2` | `GPIO 4` | Internal `INPUT_PULLUP`  `LOW` = open, `HIGH` = closed |
| **Reed switch MC-38 NC** | `Wire 1 / Wire 2` | `GND` | ground |
| **RTC DS3231** | `SDA`, `SCL`, `VCC`, `GND` | `GPIO 8`, `GPIO 9`, `3.3V`, `GND` | Shared I2C bus (`0x68`), powered from `3.3V`; `SQW` and `32K` unconnected |
| **LCD 1602A (I2C PCF8574)** | `SDA`, `SCL`, `VCC`, `GND` | `GPIO 8`, `GPIO 9`, `5V`, `GND` | Shared I2C bus (`0x27` or `0x3F`), powered from `5V` |
