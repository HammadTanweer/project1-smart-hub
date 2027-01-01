# Project 1: Stationary Multi-Sensor Smart Hub + UART CLI

A beginner-friendly, step-by-step build guide for a **Stationary Multi-Sensor Smart Hub** powered by the **Arduino UNO R4 Minima** (Renesas RA4M1).

This project combines **ultrasonic distance sensing**, **ambient temperature monitoring**, **flame detection**, a **16×2 I2C LCD**, an **RGB LED**, an **active buzzer**, and a live **UART Serial Command-Line Interface (CLI)** into one responsive system using **non-blocking `millis()` timing** (zero `delay()` inside `loop()`).

---

## Demo

| Normal Monitoring (`STATE_MONITOR`) | Flame Alert (`STATE_ALARM`) |
| :---: | :---: |
| ![Monitor Mode](monitor_mode.jpeg) | ![Flame Alert](flame_alert.jpeg) |

*(If you placed your images inside an `assets/` folder, change the paths above to `assets/monitor_mode.jpg` and `assets/flame_alert.jpg`.)*

---

## 1. What You Will Build (Features)
- **Live Environmental Telemetry:** Continuously reads distance (`HC-SR04`) and temperature (`DHT11`) without freezing the UI.
- **Finite State Machine (FSM):**
  - `STATE_MONITOR` (Normal): **Green** RGB LED, buzzer **OFF**, LCD displays live temperature and distance.
  - `STATE_ALARM` (Alert): Triggered when an object is closer than the threshold (`<= limit`) **or** when the flame sensor detects fire/IR. Switches RGB LED to **Red**, turns the **active buzzer ON**, and flashes an alert on the LCD.
- **Interactive UART Serial CLI (`115200` baud):** Query live sensor values or change the proximity alarm threshold in real time without re-uploading code.
- **Clean Stationary Design:** Built without a servo motor to simplify breadboard wiring, eliminate USB power dips, and keep pin `D6` free for future expansion.

---

## 2. Bill of Materials (Hardware Needed)
- 1× **Arduino UNO R4 Minima** + USB-C data cable
- 1× **HC-SR04** Ultrasonic Distance Sensor
- 1× **DHT11** Temperature & Humidity Sensor (3-pin breakout module: `+`, `out`, `-`)
- 1× **Flame Sensor Module** (Digital output, Active LOW)
- 1× **16×2 LCD Display** with I2C backpack (`0x27` or `0x3F`)
- 1× **Active Buzzer** (beeps continuously when powered `HIGH`)
- 1× **RGB LED (Common Cathode)**
- 3× **220Ω or 330Ω Resistors** (one for each RGB color leg)
- 1× **Full-Size Breadboard** (65 columns, rows A–J)
- Male-to-Male & Male-to-Female Jumper Wires

---

## 3. Step-by-Step Wiring Guide (65-Column Breadboard)

> **Safety First:** Keep the USB-C cable **unplugged** while wiring.

### Step 1: Set Up Power Highways
1. Connect **Arduino `5V`** → **Top Red `+` rail** (column 1).
2. Connect **Arduino `GND`** → **Top Blue `-` rail** (column 1).
3. *(If your breadboard has a split in the painted red/blue lines around columns 30–32, bridge both sides with short jumper wires so the entire rail is continuous.)*

### Step 2: Wire Each Component
Notice that pin **`D6`** is intentionally left empty.

| Component | Component Pin | Breadboard Slot | Connect To |
| :--- | :--- | :--- | :--- |
| **HC-SR04** | `VCC` / `TRIG` / `ECHO` / `GND` | `10A` / `11A` / `12A` / `13A` | `10E → 5V`, `11E → D9`, `12E → D10`, `13E → GND` |
| **DHT11** | `+` / `out` / `-` | `22A` / `23A` / `24A` | `22E → 5V`, `23E → D2`, `24E → GND` |
| **Flame Sensor** | `VCC` / `GND` / `DO` | `30A` / `31A` / `32A` | `30E → 5V`, `31E → GND`, `32E → D3` |
| **Active Buzzer** | `+` (long) / `-` (short) | `42A` / `44A` | `42E → D4`, `44E → GND` |
| **RGB LED (Red)** | `R` leg | `50A` (resistor `50E → 50F`) | `50J → D5` |
| **RGB LED (Common)** | Longest leg | `51A` (no resistor) | `51E → GND` |
| **RGB LED (Green)** | `G` leg | `52A` (resistor `52E → 52F`) | `52J → D7` |
| **RGB LED (Blue)** | `B` leg | `53A` (resistor `53E → 53F`) | `53J → D8` |
| **16×2 I2C LCD** | `VCC` / `GND` / `SDA` / `SCL` | Direct M-to-F jumpers | `VCC → 5V`, `GND → GND`, `SDA → A4`, `SCL → A5` |

> **Tip:** Never plug an RGB LED color leg straight into a digital pin without a `220Ω` or `330Ω` resistor in series.

---

## 4. Software Setup & Installing Libraries

1. Open **Arduino IDE**.
2. Install the board package for **Arduino UNO R4 Boards** (via **Tools → Board → Boards Manager**).
3. Install these two libraries via **Sketch → Include Library → Manage Libraries...**:
   - **`LiquidCrystal I2C`** (by Frank de Brabander)
   - **`DHT sensor library`** (by Adafruit — click *Install All* if it asks for dependencies like `Adafruit Unified Sensor`)

---

## 5. Uploading the Firmware

1. Open the sketch file located in this repository at:
   ```text
   project2_smart_hub/project2_smart_hub.ino
