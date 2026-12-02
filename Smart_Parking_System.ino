
/* SMART PARKING SYSTEM
   ENTRY ONLY - 3 PARKING SLOTS
*/

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

// Components
Servo servo1;
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Sensor Pins
int IN = 2;

int p1 = 4;
int p2 = 5;
int p3 = 6;

// Output Pins
int buzzer = 7;

int led1 = 10;
int led2 = 11;
int led3 = 12;

// Servo Pin
int servoPin = 9;

// Servo Positions (REVERSED)
const int GATE_OPEN = 90;
const int GATE_CLOSED = 180;

// Sensor States
int ENTER;
int S1, S2, S3;

// Parking Information
int occupied = 0;
int cars = 3;

// Gate Control
bool gateOpen = false;
bool entryHandled = false;
bool waitingToClose = false;

unsigned long closeTimer = 0;
unsigned long buzzerTimer = 0;

bool buzzerActive = false;

// Timing
const unsigned long gateCloseDelay = 2000;
const unsigned long buzzerDuration = 1000;


void setup() {

  Serial.begin(9600);

  // LCD
  lcd.init();
  lcd.backlight();

  lcd.setCursor(3, 0);
  lcd.print("WELCOME!");

  // Servo
  servo1.attach(servoPin);
  servo1.write(GATE_CLOSED);

  // Sensors
  pinMode(IN, INPUT);

  pinMode(p1, INPUT);
  pinMode(p2, INPUT);
  pinMode(p3, INPUT);

  // LEDs and Buzzer
  pinMode(buzzer, OUTPUT);

  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  pinMode(led3, OUTPUT);

  digitalWrite(buzzer, LOW);

  delay(1500);
  lcd.clear();

  Serial.println("SMART PARKING SYSTEM");
  Serial.println("ENTRY ONLY - 3 SLOTS");
}


void loop() {

  readSensors();

  calculateParking();

  controlLEDs();

  controlGate();

  controlBuzzer();

  updateLCD();

  printStatus();
}


// Read all sensors
void readSensors() {

  ENTER = digitalRead(IN);

  S1 = digitalRead(p1);
  S2 = digitalRead(p2);
  S3 = digitalRead(p3);
}


// Calculate occupied and available spaces
void calculateParking() {

  occupied = 0;

  if (S1 == LOW) occupied++;
  if (S2 == LOW) occupied++;
  if (S3 == LOW) occupied++;

  cars = 3 - occupied;
}


// Control LEDs
void controlLEDs() {

  digitalWrite(led1, S1 == LOW ? HIGH : LOW);
  digitalWrite(led2, S2 == LOW ? HIGH : LOW);
  digitalWrite(led3, S3 == LOW ? HIGH : LOW);
}


// Entry Gate Logic
void controlGate() {

  // Detect a new car at the entrance
  if (ENTER == LOW && !entryHandled) {

    entryHandled = true;

    if (cars > 0) {

      Serial.println("CAR DETECTED - GATE OPEN");

      servo1.write(GATE_OPEN);

      gateOpen = true;
      waitingToClose = false;

    }

    else {

      Serial.println("PARKING FULL - ENTRY DENIED");

      digitalWrite(buzzer, HIGH);

      buzzerActive = true;
      buzzerTimer = millis();

    }
  }


  // When car leaves the entry sensor
  if (ENTER == HIGH && entryHandled) {

    if (gateOpen) {

      if (!waitingToClose) {

        waitingToClose = true;
        closeTimer = millis();

      }

      // Close gate after 2 seconds
      if (millis() - closeTimer >= gateCloseDelay) {

        servo1.write(GATE_CLOSED);

        gateOpen = false;
        waitingToClose = false;
        entryHandled = false;

        Serial.println("GATE CLOSED");

      }
    }

    else {

      entryHandled = false;

    }
  }
}


// Buzzer Control
void controlBuzzer() {

  if (buzzerActive &&
      millis() - buzzerTimer >= buzzerDuration) {

    digitalWrite(buzzer, LOW);

    buzzerActive = false;

  }
}


// LCD Display
void updateLCD() {

  static unsigned long lastUpdate = 0;

  if (millis() - lastUpdate < 500) {
    return;
  }

  lastUpdate = millis();

  lcd.setCursor(0, 0);
  lcd.print("PARKING SYSTEM  ");

  lcd.setCursor(0, 1);

  if (cars == 0) {

    lcd.print("PARKING FULL    ");

  }

  else {

    lcd.print("Places left: ");
    lcd.print(cars);
    lcd.print("  ");

  }
}


// Serial Monitor
void printStatus() {

  static unsigned long lastPrint = 0;

  if (millis() - lastPrint < 1000) {
    return;
  }

  lastPrint = millis();

  Serial.println("\n--- PARKING STATUS ---");

  Serial.print("ENTRY : ");
  Serial.println(ENTER == LOW ? "DETECTED" : "CLEAR");

  Serial.print("SLOT 1 : ");
  Serial.println(S1 == LOW ? "OCCUPIED" : "EMPTY");

  Serial.print("SLOT 2 : ");
  Serial.println(S2 == LOW ? "OCCUPIED" : "EMPTY");

  Serial.print("SLOT 3 : ");
  Serial.println(S3 == LOW ? "OCCUPIED" : "EMPTY");

  Serial.print("OCCUPIED : ");
  Serial.println(occupied);

  Serial.print("PLACES LEFT : ");
  Serial.println(cars);

  Serial.print("GATE : ");
  Serial.println(gateOpen ? "OPEN" : "CLOSED");

  Serial.println("----------------------");

}
