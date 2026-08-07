#include <Wire.h>
#include <RTClib.h>
#include <LiquidCrystal_I2C.h>

RTC_DS1307 rtc;
LiquidCrystal_I2C lcd(0x27, 16, 2);

#define BUTTON_PIN 2
#define BUZZER_PIN 8

bool alarmSet = false;
bool alarmRinging = false;
int alarmHour = 0;
int alarmMinute = 0;

bool lastButtonState = HIGH;   // INPUT_PULLUP means "not pressed" = HIGH

void setup() {
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(BUZZER_PIN, OUTPUT);

  if (!rtc.begin()) {
    lcd.print("RTC not found");
    while (1);
  }
  rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
}

void loop() {
  DateTime now = rtc.now();
  bool buttonState = digitalRead(BUTTON_PIN);

  // Detect a fresh button press (was HIGH, now LOW)
  if (buttonState == LOW && lastButtonState == HIGH) {
    delay(50); // simple debounce

    if (alarmRinging) {
      // Button pressed while ringing -> stop the alarm
      alarmRinging = false;
      alarmSet = false;
      noTone(BUZZER_PIN);
    } else {
      // Button pressed normally -> set alarm for 1 minute from now
      DateTime alarmTime = now + TimeSpan(0, 0, 1, 0); // +1 minute
      alarmHour = alarmTime.hour();
      alarmMinute = alarmTime.minute();
      alarmSet = true;

      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Alarm Set!");
      lcd.setCursor(0, 1);
      lcd.print("At ");
      lcd.print(alarmHour);
      lcd.print(':');
      lcd.print(alarmMinute);
      delay(1500);
    }
  }
  lastButtonState = buttonState;

  // Check if it's time to ring
  if (alarmSet && !alarmRinging && now.hour() == alarmHour && now.minute() == alarmMinute) {
    alarmRinging = true;
  }

  if (alarmRinging) {
    lcd.setCursor(0, 0);
    lcd.print("!! ALARM !!    ");
    lcd.setCursor(0, 1);
    lcd.print("Press btn: stop ");
    tone(BUZZER_PIN, 1000); // 1000Hz continuous beep
  } else if (!alarmRinging) {
    // Normal clock display when not ringing
    lcd.setCursor(0, 0);
    lcd.print("Time: ");
    if (now.hour() < 10) lcd.print('0');
    lcd.print(now.hour());
    lcd.print(':');
    if (now.minute() < 10) lcd.print('0');
    lcd.print(now.minute());
    lcd.print(':');
    if (now.second() < 10) lcd.print('0');
    lcd.print(now.second());
    lcd.print("   ");

    lcd.setCursor(0, 1);
    if (alarmSet) {
      lcd.print("Alarm @ ");
      lcd.print(alarmHour);
      lcd.print(':');
      lcd.print(alarmMinute);
      lcd.print("    ");
    } else {
      lcd.print("No alarm set    ");
    }
  }

  delay(200);
}