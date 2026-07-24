// PIR Sensor with 3 LEDs, Buzzer and Relay

const int pirSensor = 7;

const int greenLED = 2;
const int yellowLED = 3;
const int redLED = 4;

const int buzzer = 5;
const int relay = 6;

unsigned long motionStartTime = 0;
bool motionDetected = false;

void setup() {
  pinMode(pirSensor, INPUT);

  pinMode(greenLED, OUTPUT);
  pinMode(yellowLED, OUTPUT);
  pinMode(redLED, OUTPUT);

  pinMode(buzzer, OUTPUT);
  pinMode(relay, OUTPUT);

  Serial.begin(9600);

  digitalWrite(relay, LOW);
}

void loop() {

  int motion = digitalRead(pirSensor);

  Serial.print("Motion Status: ");
  Serial.println(motion);

  if (motion == HIGH) {

    if (!motionDetected) {
      motionDetected = true;
      motionStartTime = millis();
    }

    if (millis() - motionStartTime < 5000) {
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

    motionDetected = false;

    digitalWrite(greenLED, HIGH);
    digitalWrite(yellowLED, LOW);
    digitalWrite(redLED, LOW);

    digitalWrite(buzzer, LOW);
    digitalWrite(relay, LOW);
  }

  delay(100);
}