// Smoke Sensor with 3 LEDs, Buzzer and Relay

const int smokeSensor = A0;

const int greenLED = 2;
const int yellowLED = 3;
const int redLED = 4;

const int buzzer = 5;
const int relay = 6;

int smokeValue = 0;

// Change these values according to your sensor
const int moderateLevel = 300;
const int dangerLevel = 500;

void setup() {
  pinMode(greenLED, OUTPUT);
  pinMode(yellowLED, OUTPUT);
  pinMode(redLED, OUTPUT);

  pinMode(buzzer, OUTPUT);
  pinMode(relay, OUTPUT);

  Serial.begin(9600);

  digitalWrite(relay, LOW);
}

void loop() {

  smokeValue = analogRead(smokeSensor);

  Serial.print("Smoke Value: ");
  Serial.println(smokeValue);

  if (smokeValue < moderateLevel) {
    // Safe

    digitalWrite(greenLED, HIGH);
    digitalWrite(yellowLED, LOW);
    digitalWrite(redLED, LOW);

    digitalWrite(buzzer, LOW);
    digitalWrite(relay, LOW);
  }

  else if (smokeValue >= moderateLevel && smokeValue < dangerLevel) {
    // Moderate Smoke

    digitalWrite(greenLED, LOW);
    digitalWrite(yellowLED, HIGH);
    digitalWrite(redLED, LOW);

    digitalWrite(buzzer, LOW);
    digitalWrite(relay, LOW);
  }

  else {
    // High Smoke

    digitalWrite(greenLED, LOW);
    digitalWrite(yellowLED, LOW);
    digitalWrite(redLED, HIGH);

    digitalWrite(buzzer, HIGH);
    digitalWrite(relay, HIGH);
  }

  delay(500);
}