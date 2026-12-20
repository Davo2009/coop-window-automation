
#include <Servo.h>

int Green=3;
int Blue = 5;
int Red= 6;
int servor =10;
int pietro =8;
int temp = A0;
int targetAngle = 0;
Servo windowServo;
int currentAngle = 0;
unsigned long lastServoMove = 0;
unsigned long lastBeepTime = 0;
unsigned long lastSerialTime = 0;

enum Windowstate {
  CLOSED,
  OPENING,
  OPEN,
  CLOSING
};

Windowstate windowState = CLOSED;

void setup()
{
  pinMode(Green, OUTPUT);
  pinMode(Blue, OUTPUT);
  pinMode(Red, OUTPUT);
  pinMode(pietro, OUTPUT);
  Serial.begin(9600);
  windowServo.attach(servor);
  windowServo.write(0);
}

void loop()
{
  int temperature = analogRead(temp);
  float voltage = (temperature * 5.0 / 1023.0);
  float sensor = (voltage - 0.5) * 100;

  if (sensor >= 32 && targetAngle != 90) {
    targetAngle = 90;
    windowState = OPENING;
  }

  else if (sensor <= 28 && targetAngle != 0) {
    targetAngle = 0;
    windowState = CLOSING;
  }

  unsigned long now = millis();

  int thanos = now - lastServoMove;

  if (thanos >= 15) {

    lastServoMove = now;

    if (currentAngle < targetAngle) {
      currentAngle++;
      windowServo.write(currentAngle);
    }

    else if (currentAngle > targetAngle) {
      currentAngle--;
      windowServo.write(currentAngle);
    }
  }

  if (currentAngle == targetAngle) {

    if (targetAngle == 90) {
      windowState = OPEN;
    }

    else if (targetAngle == 0) {
      windowState = CLOSED;
    }
  }

  bool critical = (sensor >= 35 && windowState == OPEN);

  if (critical) {
    digitalWrite(Blue, LOW);
    digitalWrite(Red, HIGH);
    digitalWrite(Green, LOW);

    if (now - lastBeepTime >= 1000) {
      tone(pietro, 1000, 150);
      lastBeepTime = now;
    }
  }

  else {
    noTone(pietro);

    if (windowState == CLOSED) {
      digitalWrite(Green, HIGH);
      digitalWrite(Blue, LOW);
      digitalWrite(Red, LOW);
    }

    else {
      digitalWrite(Blue, HIGH);
      digitalWrite(Red, LOW);
      digitalWrite(Green, LOW);
    }
  }

  // SERIAL MONITOR

  if (now - lastSerialTime >= 750) {

    lastSerialTime = now;

    Serial.print("Temp: ");
    Serial.print(sensor, 1);
    Serial.print(" C | Window: ");

    switch (windowState) {

      case CLOSED:
        Serial.print("CLOSED");
        break;

      case OPENING:
        Serial.print("OPENING");
        break;

      case OPEN:
        Serial.print("OPEN");
        break;

      case CLOSING:
        Serial.print("CLOSING");
        break;
    }

    Serial.print(" | Angle: ");
    Serial.print(currentAngle);
    Serial.print(" deg | Status: ");

    if (critical) {
      Serial.println("CRITICAL");
    }

    else if (windowState == CLOSED) {
      Serial.println("NORMAL");
    }

    else {
      Serial.println("VENTING");
    }
  }
}
