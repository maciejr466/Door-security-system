#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Pin definition for the reed switch
constexpr uint8_t PIN_REED_SWITCH = 4;
constexpr unsigned long DEBOUNCE_DELAY_MS = 50;
constexpr uint8_t PIN_LCD_SDA = 8;
constexpr uint8_t PIN_LCD_SCL = 9;

// Variables for debouncing the reed switch
int lastStableState = HIGH;
int lastReading = HIGH;
unsigned long lastDebounceTime = 0;

// Initialize the LCD with I2C address 0x27, 16 columns and 2 rows
LiquidCrystal_I2C lcd(0x27, 16, 2);
void displayDoorState(bool state) {
  lcd.clear();
  lcd.setCursor(0, 0);
  if (state) {
    lcd.print("Door opened");
    Serial.println("Door opened");
  } else {
    lcd.print("Door closed");
    Serial.println("Door closed");
  }
}

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  delay(500);
  pinMode(PIN_REED_SWITCH, INPUT_PULLUP);
  
  // Initialize the LCD
  Wire.begin(PIN_LCD_SDA, PIN_LCD_SCL);
  lcd.begin(16, 2);
  lcd.init();
  lcd.backlight();
  

  //lastStableState = digitalRead(PIN_REED_SWITCH);
  int initialReading = digitalRead(PIN_REED_SWITCH);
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
      if(lastStableState == LOW) {
        displayDoorState(true);
      } else {
        displayDoorState(false);
      }
    }
  }
    lastReading = currentReading;
}

