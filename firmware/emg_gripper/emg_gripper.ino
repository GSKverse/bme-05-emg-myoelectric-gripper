/*
 * EMG Muscle-Activity Monitor & Myoelectric Gripper (MyoWare)
 * -----------------------------------------------------------
 * The MyoWare envelope output is sampled at 500 Hz, smoothed, and
 * normalised to %MVC using a two-step calibration (3 s rest, then 3 s
 * maximum contraction). Activation drives a 5-LED bar graph and a servo
 * gripper with hysteresis (close > 40 % MVC, open < 25 % MVC) - the basic
 * control scheme of a myoelectric prosthetic hand.
 * Educational prototype - not a medical device.
 * Author: Gudipudi Sravan Kumar | MIT License
 */
#include <Servo.h>

const uint8_t PIN_EMG = A0, PIN_SERVO = 9, PIN_CAL = 2;
const uint8_t BAR[5] = {3, 4, 5, 6, 7};
const float CLOSE_PCT = 40, OPEN_PCT = 25;

Servo grip;
float restLevel = 0, mvcLevel = 1023, env = 0;
bool closed = false;

float average(unsigned long ms) {
  unsigned long t0 = millis(); float s = 0; long n = 0;
  while (millis() - t0 < ms) { s += analogRead(PIN_EMG); n++; delay(2); }
  return s / n;
}

void blinkBar(uint8_t times) {
  for (uint8_t k = 0; k < times; k++) {
    for (uint8_t i = 0; i < 5; i++) digitalWrite(BAR[i], HIGH);
    delay(150);
    for (uint8_t i = 0; i < 5; i++) digitalWrite(BAR[i], LOW);
    delay(150);
  }
}

void calibrate() {
  Serial.println(F("# RELAX for 3 s"));
  blinkBar(2);
  restLevel = average(3000);
  Serial.println(F("# SQUEEZE HARD for 3 s"));
  blinkBar(3);
  mvcLevel = average(3000) * 1.15;             // peak-ish level, small headroom
  if (mvcLevel < restLevel + 50) mvcLevel = restLevel + 50;
  Serial.print(F("# rest=")); Serial.print(restLevel);
  Serial.print(F(" mvc=")); Serial.println(mvcLevel);
}

void setup() {
  Serial.begin(115200);
  for (uint8_t i = 0; i < 5; i++) pinMode(BAR[i], OUTPUT);
  pinMode(PIN_CAL, INPUT_PULLUP);
  grip.attach(PIN_SERVO);
  grip.write(10);
  calibrate();
  Serial.println(F("time_ms,raw,activation_pct,gripper"));
}

void loop() {
  static unsigned long last = 0;
  if (micros() - last < 2000) return;          // 500 Hz
  last = micros();
  if (digitalRead(PIN_CAL) == LOW) calibrate();

  int raw = analogRead(PIN_EMG);
  env += 0.02 * (raw - env);                   // ~25 ms smoothing
  float pct = constrain(100.0 * (env - restLevel) / (mvcLevel - restLevel), 0, 100);

  for (uint8_t i = 0; i < 5; i++) digitalWrite(BAR[i], pct > 20 * i + 10);
  if (!closed && pct > CLOSE_PCT) { closed = true;  grip.write(150); }
  if (closed && pct < OPEN_PCT)   { closed = false; grip.write(10); }

  static uint8_t n = 0;
  if (++n >= 25) {                             // 20 Hz log
    n = 0;
    Serial.print(millis()); Serial.print(','); Serial.print(raw); Serial.print(',');
    Serial.print(pct, 1); Serial.print(','); Serial.println(closed);
  }
}
