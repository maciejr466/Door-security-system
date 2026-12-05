#include <Arduino.h>

constexpr uint8_t PIN_REED_SWITCH = 4;
constexpr unsigned long DEBOUNCE_DELAY_MS = 50;

int lastStableState = HIGH;
int lastReading = HIGH;
unsigned long lastDebounceTime = 0;


void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  pinMode(PIN_REED_SWITCH, INPUT_PULLUP);
  delay(500);
  lastStableState = digitalRead(PIN_REED_SWITCH);
}

void loop() {
  // put your main code here, to run repeatedly:
  int currentReading = digitalRead(PIN_REED_SWITCH);
  if(currentReading != lastReading) {
    lastDebounceTime = millis();
  }
  if((millis() - lastDebounceTime) > DEBOUNCE_DELAY_MS) {
    if(currentReading != lastStableState) {
      lastStableState = currentReading;
      if(lastStableState == HIGH) {
        Serial.println("Door closed");
      } else {
        Serial.println("Door opened");
      }
    }
  }
    lastReading = currentReading;
}

