// LDR Sensor using Analog Input with 1 LED, Buzzer and Relay

const int ldrPin = A0;
const int led = 2;
const int buzzer = 5;
const int relay = 6;

int ldrValue;

// Adjust this threshold after checking Serial Monitor
const int threshold = 400;

void setup() {
  pinMode(led, OUTPUT);
  pinMode(buzzer, OUTPUT);
  pinMode(relay, OUTPUT);

  Serial.begin(9600);

  digitalWrite(relay, LOW);
}

void loop() {

  ldrValue = analogRead(ldrPin);

  Serial.print("LDR Value: ");
  Serial.println(ldrValue);

  if (ldrValue < threshold) {
    // Dark detected

    digitalWrite(led, HIGH);
    digitalWrite(buzzer, HIGH);
    digitalWrite(relay, HIGH);
  }
  else {
    // Bright light

    digitalWrite(led, LOW);
    digitalWrite(buzzer, LOW);
    digitalWrite(relay, LOW);
  }

  delay(500);
}