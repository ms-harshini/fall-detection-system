#include <Arduino.h>
#include <Wire.h>

// ---------- Pins and addresses ----------
const int MPU_ADDR   = 0x68;
const int BUZZER_PIN = 8;
const int LED_PIN    = 9;

// ---------- Tuning values (adjust for real hardware) ----------
const float FREEFALL_G = 0.5;           // below this = falling
const float IMPACT_G   = 1.8;           // above this = hit the ground
const unsigned long WINDOW_MS = 5000;   // impact must follow free-fall within this time
const unsigned long ALARM_MS  = 5000;   // how long the alarm rings
const unsigned long BLINK_MS  = 250;    // LED blink speed
const unsigned long SAMPLE_MS = 20;     // read sensor every 20 ms

// ---------- State machine ----------
enum State { IDLE, FREEFALL, ALARM };
State state = IDLE;

unsigned long stateStart = 0;
unsigned long lastSample = 0;
unsigned long lastPrint  = 0;
unsigned long lastBlink  = 0;

// Read two bytes from the sensor and join them into one number
int16_t readInt16() {
  int16_t high = Wire.read();
  int16_t low  = Wire.read();
  return (high << 8) | low;
}

// Read X, Y, Z acceleration and return the total strength in g
float readAccelG() {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B);                     // first acceleration register
  Wire.endTransmission(false);
  Wire.requestFrom(MPU_ADDR, 6, true);  // X, Y, Z = 6 bytes

  float ax = readInt16() / 4096.0;      // 4096 per g at the +-8g range
  float ay = readInt16() / 4096.0;
  float az = readInt16() / 4096.0;

  return sqrt(ax * ax + ay * ay + az * az);
}

void setup() {
  Serial.begin(9600);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
  Wire.begin();

  // Wake the sensor up (it starts in sleep mode)
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x6B);
  Wire.write(0);
  Wire.endTransmission(true);

  // Set the measuring range to +-8g
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x1C);
  Wire.write(0x10);
  Wire.endTransmission(true);

  Serial.println("Fall detector ready");
}

void loop() {
  unsigned long now = millis();

  // Only run once every SAMPLE_MS milliseconds
  if (now - lastSample < SAMPLE_MS) return;
  lastSample = now;

  float g = readAccelG();

  // Print the reading 5 times a second
  if (now - lastPrint >= 200) {
    lastPrint = now;
    Serial.print("g = ");
    Serial.println(g);
  }

  if (state == IDLE) {
    // Waiting for free-fall
    if (g < FREEFALL_G) {
      state = FREEFALL;
      stateStart = now;
      Serial.println("Free-fall detected...");
    }

  } else if (state == FREEFALL) {
    // Free-fall seen, now waiting for the impact
    if (g > IMPACT_G) {
      state = ALARM;
      stateStart = now;
      lastBlink = now;
      Serial.println("FALL DETECTED!");
      tone(BUZZER_PIN, 1000);
      digitalWrite(LED_PIN, HIGH);
    } else if (now - stateStart > WINDOW_MS) {
      state = IDLE;                     // no impact came: false alarm
      Serial.println("No impact, back to normal");
    }

  } else if (state == ALARM) {
    // Blink the LED while the buzzer sounds
    if (now - lastBlink >= BLINK_MS) {
      lastBlink = now;
      digitalWrite(LED_PIN, !digitalRead(LED_PIN));
    }
    // Stop the alarm after ALARM_MS
    if (now - stateStart > ALARM_MS) {
      state = IDLE;
      noTone(BUZZER_PIN);
      digitalWrite(LED_PIN, LOW);
      Serial.println("Alarm cleared");
    }
  }
}