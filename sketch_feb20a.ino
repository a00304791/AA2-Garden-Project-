#include <LiquidCrystal_I2C.h>

#include <Wire.h>

// AA2--Garden Environment Monitoring System--Makayla Baker A00304791--Prof:Yousef Elarian

// all pins

#define TEMP_SENSOR A0
#define LDR A1

// Single leds
#define LED_BLUE 11
#define LED_GREEN 12
#define LED_RED 13

// RGB Pins 
#define RGB_RED 3
#define RGB_GREEN 5
#define RGB_BLUE 6

#define BUZZER 10

LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  Serial.begin(9600);

  lcd.init();
  lcd.backlight();

  pinMode(LED_BLUE, OUTPUT);
  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_RED, OUTPUT);

  pinMode(RGB_RED, OUTPUT);
  pinMode(RGB_GREEN, OUTPUT);
  pinMode(RGB_BLUE, OUTPUT);

  pinMode(BUZZER, OUTPUT);
}

// RGB helper 
void setColor(bool r, bool g, bool b) {
  digitalWrite(RGB_RED, r);
  digitalWrite(RGB_GREEN, g);
  digitalWrite(RGB_BLUE, b);
}

// melodies
void playColdMelody() {
  int notes[] = {400, 300, 200, 150};
  for (int i = 0; i < 4; i++) {
    tone(BUZZER, notes[i]);
    delay(200);
  }
  noTone(BUZZER);
}

void playHotMelody() {
  int notes[] = {1200, 1500, 1800, 2000};
  for (int i = 0; i < 4; i++) {
    tone(BUZZER, notes[i]);
    delay(200);
  }
  noTone(BUZZER);
}

void loop() {

  int tempValue = analogRead(TEMP_SENSOR);
  int lightValue = analogRead(LDR);

  bool tooCold = tempValue < 300;
  bool tooHot = tempValue > 700;
  bool lightBad = lightValue < 300 || lightValue > 700;

  // PRIORITY: Temp
  if (tooCold) {

    // single LED
    digitalWrite(LED_BLUE, HIGH);
    digitalWrite(LED_GREEN, LOW);
    digitalWrite(LED_RED, LOW);

    // RGB blue
    setColor(LOW, LOW, HIGH);

    playColdMelody();
  }
   // RGB red if too hot
  else if (tooHot) {

    digitalWrite(LED_RED, HIGH);
    digitalWrite(LED_BLUE, LOW);
    digitalWrite(LED_GREEN, LOW);

    setColor(HIGH, LOW, LOW);

    playHotMelody();
  }

  // Light
  else if (lightBad) {

    digitalWrite(LED_BLUE, HIGH);
    digitalWrite(LED_GREEN, LOW);
    digitalWrite(LED_RED, LOW);

    setColor(HIGH, LOW, HIGH); // purple/blue for light issue
  }

 
  else {

    digitalWrite(LED_GREEN, HIGH);
    digitalWrite(LED_BLUE, LOW);
    digitalWrite(LED_RED, LOW);

    setColor(LOW, HIGH, LOW);
    noTone(BUZZER);
  }

  // LCD Display
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Temp: ");
  lcd.print(tempValue);

  lcd.setCursor(0, 1);
  lcd.print("Light: ");
  lcd.print(lightValue);

  // Serial output
  Serial.print("Temp: ");
  Serial.print(tempValue);
  Serial.print("  Light: ");
  Serial.println(lightValue);

  delay(500);
}