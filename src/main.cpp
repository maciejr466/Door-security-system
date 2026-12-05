#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <RTClib.h>

// Pin definition 
constexpr uint8_t PIN_REED_SWITCH = 4;
constexpr unsigned long DEBOUNCE_DELAY_MS = 50;
constexpr unsigned long RTC_REFRESH_MS = 1000;
constexpr uint8_t PIN_SDA = 8;
constexpr uint8_t PIN_SCL = 9;

// Variables for debouncing the reed switch
int lastStableState = HIGH;
int lastReading = HIGH;
unsigned long lastDebounceTime = 0;

// Initialize the LCD with I2C address 0x27, 16 columns and 2 rows and RTC
LiquidCrystal_I2C lcd(0x27, 16, 2);
RTC_DS3231 rtc;

void displayTime() {
  lcd.setCursor(0, 1);

  DateTime now = rtc.now();
  char buf[17];
  snprintf(buf, sizeof(buf), "Time: %02d:%02d:%02d", now.hour(), now.minute(), now.second());
  lcd.print(buf);
  Serial.println(buf);
}
// Function to display the door state on the LCD and Serial Monitor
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
  displayTime();
}


void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  delay(500);
  pinMode(PIN_REED_SWITCH, INPUT_PULLUP);
  
  // Initialize the LCD
  Wire.begin(PIN_SDA, PIN_SCL);
  lcd.begin(16, 2);
  lcd.init();
  lcd.backlight();
  rtc.begin();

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
      if(lastStableState == LOW) {
        displayDoorState(true);
      } else {
        displayDoorState(false);
      }
    }
  }
    lastReading = currentReading;
    
}

