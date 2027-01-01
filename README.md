# Project 1: Stationary Multi-Sensor Smart Hub
## Demo
| Normal Monitoring (`STATE_MONITOR`) | Flame Alert (`STATE_ALARM`) |
| :---: | :---: |
| ![Monitor Mode](monitor_mode.jpeg) | ![Flame Alert](flame_alert.jpeg) |
A stationary environmental monitoring and proximity alarm hub built on the **Arduino UNO R4 Minima** (Renesas RA4M1). Features non-blocking `millis()` scheduling, a finite state machine (`MONITOR` / `ALARM`), live 16×2 I2C LCD output, visual/audio alerts, and an interactive UART serial CLI.

## Hardware Components
- Arduino UNO R4 Minima
- HC-SR04 Ultrasonic Distance Sensor
- 16×2 LCD with I2C Backpack (`0x27` / `0x3F`)
- DHT11 Temperature & Humidity Sensor
- Flame Sensor Module (Digital, Active LOW)
- Active Buzzer
- RGB LED (Common Cathode) + 3× 220Ω/330Ω resistors
- Full-size breadboard (65 columns, A–J)

## Pinout (Stationary Configuration)
| Component | Pin | Arduino UNO R4 Minima |
| :--- | :--- | :--- |
| HC-SR04 | `TRIG` / `ECHO` | `D9` / `D10` |
| DHT11 | `out` | `D2` |
| Flame Sensor | `DO` | `D3` |
| Active Buzzer | `+` | `D4` |
| RGB LED | `R` / `G` / `B` | `D5` / `D7` / `D8` |
| 16×2 I2C LCD | `SDA` / `SCL` | `A4` / `A5` |

## Serial CLI Commands (`115200` baud, Newline)
- `STATUS` — Prints current state, distance, temperature, alert limit, and flame status.
- `LIMIT <5-100>` — Updates the proximity alarm threshold in cm (e.g., `LIMIT 25`).

## Firmware
Located at `project2_smart_hub/project2_smart_hub.ino` (initial sketch naming). Requires the **LiquidCrystal I2C** and **DHT sensor library** (by Adafruit).
