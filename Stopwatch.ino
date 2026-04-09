#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

const int startPauseBtn = 2;
const int stopResetBtn  = 3;
const int buzzerPin     = 7;

bool running = false;
bool paused = false;
unsigned long startMillis = 0;
unsigned long elapsedMillis = 0;

void setup() {
  pinMode(startPauseBtn, INPUT_PULLUP);
  pinMode(stopResetBtn, INPUT_PULLUP);
  pinMode(buzzerPin, OUTPUT);

  lcd.init();
  lcd.backlight();

  // Startup screen
  lcd.setCursor(3, 0);
  lcd.print("**Digital**");
  lcd.setCursor(0, 1);
  lcd.print("***Stopwatch***");
  delay(3000);

  showInitialScreen();
}

void loop() {
  // Start / Pause button
  if (digitalRead(startPauseBtn) == LOW) {
    delay(200); // debounce
    beep();

    if (!running) {
      running = true;
      paused = false;
      startMillis = millis();
    } else {
      paused = !paused;
      if (paused) {
        elapsedMillis = millis() - startMillis;
      } else {
        startMillis = millis() - elapsedMillis;
      }
    }
    while (digitalRead(startPauseBtn) == LOW);
  }

  // Stop / Reset button
  if (digitalRead(stopResetBtn) == LOW) {
    delay(200); // debounce
    beep();

    running = false;
    paused = false;
    elapsedMillis = 0;
    showInitialScreen();
    while (digitalRead(stopResetBtn) == LOW);
  }

  // Stopwatch running
  if (running) {
    if (!paused) {
      elapsedMillis = millis() - startMillis;
    }
    unsigned long totalSeconds = elapsedMillis / 1000;
    unsigned int minutes = totalSeconds / 60;
    unsigned int seconds = totalSeconds % 60;

    lcd.setCursor(3, 0);
    lcd.print("MM   SS");
    lcd.setCursor(4, 1);
    lcd.print((minutes < 10 ? "0" : "")); lcd.print(minutes);
    lcd.print(":");
    lcd.print((seconds < 10 ? "0" : "")); lcd.print(seconds);
    lcd.print(" ");
  }
}

// Show initial display
void showInitialScreen() {
  lcd.clear();
  lcd.setCursor(3, 0);
  lcd.print("MM   SS");
  lcd.setCursor(4, 1);
  lcd.print("00:00");
}

// Buzzer beep
void beep() {
  digitalWrite(buzzerPin, HIGH);
  delay(150);
  digitalWrite(buzzerPin, LOW);
}