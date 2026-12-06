#include <Arduino.h>

const uint8_t POT_PIN = A0;
const uint8_t BUTTON_PIN = 2;
const uint8_t ENABLE_PIN = 9;
const uint8_t IN1_PIN = 7;
const uint8_t IN2_PIN = 8;

const unsigned long PRESS_DEBOUNCE_MS = 25;
const unsigned long REVERSAL_PAUSE_MS = 200;
const unsigned long ASSIST_RAMP_MS = 1500;
const unsigned long PLOT_INTERVAL_MS = 40;
const int ASSIST_MAX_PWM = 180;

bool assistDirection = false;
bool reversalPending = false;
bool lastButtonPressed = false;
unsigned long buttonPressedAt = 0;
unsigned long reversalStartedAt = 0;
unsigned long assistRampStartedAt = 0;
unsigned long lastPlotAt = 0;

void setDirection(bool assist) {
  digitalWrite(IN1_PIN, assist ? LOW : HIGH);
  digitalWrite(IN2_PIN, assist ? HIGH : LOW);
}

int motorPwm(unsigned long now, int normalPwm, bool assistRequested) {
  if (assistRequested != assistDirection && !reversalPending) {
    reversalPending = true;
    reversalStartedAt = now;
  }

  if (reversalPending) {
    // ENA permanece en cero durante toda la pausa antes de cambiar IN1/IN2.
    if (now - reversalStartedAt < REVERSAL_PAUSE_MS) {
      return 0;
    }

    assistDirection = assistRequested;
    setDirection(assistDirection);
    reversalPending = false;
    assistRampStartedAt = now;
  }

  if (!assistDirection) {
    return normalPwm;
  }

  const unsigned long elapsed = min(now - assistRampStartedAt, ASSIST_RAMP_MS);
  return elapsed * ASSIST_MAX_PWM / ASSIST_RAMP_MS;
}

void setup() {
  pinMode(ENABLE_PIN, OUTPUT);
  analogWrite(ENABLE_PIN, 0);
  pinMode(IN1_PIN, OUTPUT);
  pinMode(IN2_PIN, OUTPUT);
  setDirection(false);
  pinMode(BUTTON_PIN, INPUT);  // Resistencia pull-up externa de 10 kΩ.

  Serial.begin(115200);
}

void loop() {
  const unsigned long now = millis();
  const bool buttonPressed = digitalRead(BUTTON_PIN) == LOW;
  if (buttonPressed && !lastButtonPressed) {
    buttonPressedAt = now;
  }
  lastButtonPressed = buttonPressed;

  // Filtra la pulsación y permite cortar el PWM desde la primera lectura de soltado.
  const bool assistRequested = buttonPressed && now - buttonPressedAt >= PRESS_DEBOUNCE_MS;
  const int potReading = analogRead(POT_PIN);
  const int normalPwm = map(potReading, 0, 1023, 0, 255);
  const int appliedPwm = motorPwm(now, normalPwm, assistRequested);
  analogWrite(ENABLE_PIN, appliedPwm);

  if (now - lastPlotAt >= PLOT_INTERVAL_MS) {
    lastPlotAt = now;
    Serial.print(F("ADC:"));
    Serial.print(potReading);
    Serial.print(F("\tPulsador:"));
    Serial.print(buttonPressed ? 1 : 0);
    Serial.print(F("\tPWM:"));
    Serial.print(appliedPwm);
    Serial.print(F("\tPWM_con_sentido:"));
    Serial.println(assistDirection ? -appliedPwm : appliedPwm);
  }
}
