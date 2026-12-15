
#include <SPI.h>
#include <MFRC522.h>

MFRC522 rfid(10, 9);

int unlockPin = A0;
int lockPin = A1;
int red = A2;
int green = A3;

int buttonA = 2;
int buttonB = 3;

int RPWM = 5;
int LPWM = 6;
int REN = 7;
int LEN = 8;

byte card[4] = {0xA7, 0xB1, 0xD9, 0x31};

int lastA = HIGH;
int lastB = HIGH;

void setup() {
  digitalWrite(unlockPin, HIGH);
  digitalWrite(lockPin, HIGH);

  pinMode(unlockPin, OUTPUT);
  pinMode(lockPin, OUTPUT);
  pinMode(red, INPUT);
  pinMode(green, INPUT);

  pinMode(buttonA, INPUT_PULLUP);
  pinMode(buttonB, INPUT_PULLUP);

  pinMode(RPWM, OUTPUT);
  pinMode(LPWM, OUTPUT);
  pinMode(REN, OUTPUT);
  pinMode(LEN, OUTPUT);

  analogWrite(RPWM, 0);
  analogWrite(LPWM, 0);
  digitalWrite(REN, LOW);
  digitalWrite(LEN, LOW);

  SPI.begin();
  rfid.PCD_Init();

  digitalWrite(lockPin, LOW);
  delay(50);
  digitalWrite(lockPin, HIGH);

  lastA = digitalRead(buttonA);
  lastB = digitalRead(buttonB);
}

void loop() {
  bool unlock = false;
  bool lock = false;

  int a = digitalRead(buttonA);
  int b = digitalRead(buttonB);

  if(a == LOW && lastA == HIGH && b == HIGH) {
    unlock = true;
  }

  if(b == LOW && lastB == HIGH && a == HIGH) {
    lock = true;
  }

  lastA = a;
  lastB = b;

  if(rfid.PICC_IsNewCardPresent() && rfid.PICC_ReadCardSerial()) {
    bool correct = true;

    if(rfid.uid.size != 4) correct = false;

    if(correct) {
      for(int i = 0; i < 4; i++) {
        if(rfid.uid.uidByte[i] != card[i]) correct = false;
      }
    }

    if(correct) unlock = true;

    rfid.PICC_HaltA();
    rfid.PCD_StopCrypto1();
  }

  int redValue = analogRead(red);
  int greenValue = analogRead(green);

  if(unlock && redValue < 200 && greenValue > 450) {
    digitalWrite(unlockPin, LOW);
    delay(50);
    digitalWrite(unlockPin, HIGH);

    delay(20);

    if(analogRead(red) > 450 && analogRead(green) < 200) {
      digitalWrite(REN, HIGH);
      digitalWrite(LEN, HIGH);
      analogWrite(RPWM, 180);
      delay(300);
    }
  }

  if(lock && redValue > 450 && greenValue < 200) {
    digitalWrite(lockPin, LOW);
    delay(50);
    digitalWrite(lockPin, HIGH);

    delay(20);

    if(analogRead(red) < 200 && analogRead(green) > 450) {
      digitalWrite(REN, HIGH);
      digitalWrite(LEN, HIGH);
      analogWrite(LPWM, 180);
      delay(300);
    }
  }

  analogWrite(RPWM, 0);
  analogWrite(LPWM, 0);
  digitalWrite(REN, LOW);
  digitalWrite(LEN, LOW);
}


