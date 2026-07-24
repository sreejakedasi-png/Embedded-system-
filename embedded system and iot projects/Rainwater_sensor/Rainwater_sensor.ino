// Flame Sensor with 3 LEDs, Buzzer and Relay

const int flameSensor = 7;

const int greenLED = 2;
const int yellowLED = 3;
const int redLED = 4;

const int buzzer = 5;
const int relay = 6;

unsigned long flameStartTime = 0;
bool flameDetected = false;

void setup() {
  pinMode(flameSensor, INPUT);

  pinMode(greenLED, OUTPUT);
  pinMode(yellowLED, OUTPUT);
  pinMode(redLED, OUTPUT);

  pinMode(buzzer, OUTPUT);
  pinMode(relay, OUTPUT);

  Serial.begin(9600);

  digitalWrite(relay, LOW);
}

void loop() {

  int flame = digitalRead(flameSensor);

  Serial.print("Flame Status: ");
  Serial.println(flame);

  // Most flame sensors output LOW when flame is detected
  if (flame == LOW) {

    if (!flameDetected) {
      flameDetected = true;
      flameStartTime = millis();
    }

    if (millis() - flameStartTime < 3000) {
      // Warning

      digitalWrite(greenLED, LOW);
      digitalWrite(yellowLED, HIGH);
      digitalWrite(redLED, LOW);

      digitalWrite(buzzer, LOW);
      digitalWrite(relay, LOW);
    }
    else {
      // Danger

      digitalWrite(greenLED, LOW);
      digitalWrite(yellowLED, LOW);
      digitalWrite(redLED, HIGH);

      digitalWrite(buzzer, HIGH);
      digitalWrite(relay, HIGH);
    }
  }
  else {
    // Safe

    flameDetected = false;

    digitalWrite(greenLED, HIGH);
    digitalWrite(yellowLED, LOW);
    digitalWrite(redLED, LOW);

    digitalWrite(buzzer, LOW);
    digitalWrite(relay, LOW);
  }

  delay(100);
}