// Project 2: Stationary Multi-Sensor Smart Hub + UART CLI
// Board: Arduino UNO R4 Minima (Renesas RA4M1)
// Components: HC-SR04, 16x2 I2C LCD, DHT11, Flame Sensor, Active Buzzer, RGB LED (Common Cathode)

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

// --- Pin Definitions ---
const uint8_t TRIG_PIN   = 9;
const uint8_t ECHO_PIN   = 10;
const uint8_t DHT_PIN    = 2;
const uint8_t FLAME_PIN  = 3;
const uint8_t BUZZER_PIN = 4;
const uint8_t LED_R      = 5;
const uint8_t LED_G      = 7;
const uint8_t LED_B      = 8;

// --- Peripherals ---
LiquidCrystal_I2C lcd(0x27, 16, 2); // Change to 0x3F if screen stays blank
DHT dht(DHT_PIN, DHT11);

// --- Non-Blocking Timing Constants ---
const unsigned long PING_MS         = 80;
const unsigned long DHT_MS          = 2000;
const unsigned long LCD_MS          = 250;
const unsigned long ECHO_TIMEOUT_US = 30000;

// --- State Machine ---
enum SystemState { STATE_MONITOR, STATE_ALARM };
SystemState state = STATE_MONITOR;

float latestDist   = -1.0f;
float latestTemp   = 0.0f;
float alertLimitCm = 15.0f;
bool flameDetected = false;

unsigned long lastPingMs = 0;
unsigned long lastDhtMs  = 0;
unsigned long lastLcdMs  = 0;

// --- UART CLI Buffer ---
char cliBuffer[40];
uint8_t cliIndex = 0;

void setRgb(bool r, bool g, bool b) {
  digitalWrite(LED_R, r ? HIGH : LOW);
  digitalWrite(LED_G, g ? HIGH : LOW);
  digitalWrite(LED_B, b ? HIGH : LOW);
}

float readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long durationUs = pulseIn(ECHO_PIN, HIGH, ECHO_TIMEOUT_US);
  if (durationUs == 0) return -1.0f;

  float cm = durationUs / 58.0f;
  return (cm >= 2.0f && cm <= 400.0f) ? cm : -1.0f;
}

void processCliCommand(char *cmd) {
  if (strcmp(cmd, "STATUS") == 0) {
    Serial.print("STATE=");
    Serial.print(state == STATE_ALARM ? "ALARM" : "MONITOR");
    Serial.print(" | DIST="); Serial.print(latestDist, 1);
    Serial.print("cm | TEMP="); Serial.print(latestTemp, 1);
    Serial.print("C | LIMIT="); Serial.print(alertLimitCm, 1);
    Serial.print("cm | FLAME="); Serial.println(flameDetected ? "YES" : "NO");
  } else if (strncmp(cmd, "LIMIT ", 6) == 0) {
    float newLimit = atof(cmd + 6);
    if (newLimit >= 5.0f && newLimit <= 100.0f) {
      alertLimitCm = newLimit;
      Serial.print("OK: Alert limit set to ");
      Serial.print(alertLimitCm, 1);
      Serial.println(" cm");
    } else {
      Serial.println("ERR: Use LIMIT 5 to 100");
    }
  } else {
    Serial.println("CMD? Try: STATUS | LIMIT 20");
  }
}

void pollSerialCli() {
  while (Serial.available() > 0) {
    char c = Serial.read();
    if (c == '\n' || c == '\r') {
      if (cliIndex > 0) {
        cliBuffer[cliIndex] = '\0';
        processCliCommand(cliBuffer);
        cliIndex = 0;
      }
    } else if (cliIndex < sizeof(cliBuffer) - 1) {
      cliBuffer[cliIndex++] = toupper(c);
    }
  }
}

void setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(FLAME_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_R, OUTPUT);
  pinMode(LED_G, OUTPUT);
  pinMode(LED_B, OUTPUT);

  digitalWrite(TRIG_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);
  setRgb(false, true, false); // Start Green

  Serial.begin(115200);
  dht.begin();

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("PROJECT 2 HUB   ");
  lcd.setCursor(0, 1);
  lcd.print("CLI Ready...    ");
  delay(800);
  lcd.clear();

  Serial.println("=== Project 2: Smart Hub Ready ===");
  Serial.println("Commands: STATUS | LIMIT 20");
}

void loop() {
  unsigned long now = millis();

  // 1. Poll UART CLI
  pollSerialCli();

  // 2. Check Flame Sensor (Active LOW) & Update State Machine
  flameDetected = (digitalRead(FLAME_PIN) == LOW);
  bool objectTooClose = (latestDist > 0 && latestDist <= alertLimitCm);

  if (flameDetected || objectTooClose) {
    state = STATE_ALARM;
    setRgb(true, false, false); // Red LED
    digitalWrite(BUZZER_PIN, HIGH);
  } else {
    state = STATE_MONITOR;
    setRgb(false, true, false); // Green LED
    digitalWrite(BUZZER_PIN, LOW);
  }

  // 3. Ultrasonic Ping
  if (now - lastPingMs >= PING_MS) {
    lastPingMs = now;
    latestDist = readDistanceCm();
  }

  // 4. DHT11 Temp Read
  if (now - lastDhtMs >= DHT_MS) {
    lastDhtMs = now;
    float t = dht.readTemperature();
    if (!isnan(t)) latestTemp = t;
  }

  // 5. LCD Refresh (Exact 16-char lines)
  if (now - lastLcdMs >= LCD_MS) {
    lastLcdMs = now;

    lcd.setCursor(0, 0);
    if (state == STATE_ALARM) {
      lcd.print(flameDetected ? "! FLAME ALERT ! " : "! OBJ TOO CLOSE!");
    } else {
      lcd.print("T:");
      lcd.print(latestTemp, 0);
      lcd.print("C  MONITOR   ");
    }

    lcd.setCursor(0, 1);
    lcd.print("D:");
    if (latestDist < 0) {
      lcd.print("NO ECHO       ");
    } else {
      if (latestDist < 10) lcd.print("  ");
      else if (latestDist < 100) lcd.print(" ");
      lcd.print(latestDist, 1);
      lcd.print("cm L:");
      lcd.print(alertLimitCm, 0);
      lcd.print("cm  ");
    }
  }
}