
// IR Sensor with LED, Buzzer and Relay

const int irSensor = 7;
const int led = 2;
const int buzzer = 5;
const int relay = 6;

void setup() {
  pinMode(irSensor, INPUT);

  pinMode(led, OUTPUT);
  pinMode(buzzer, OUTPUT);
  pinMode(relay, OUTPUT);

  Serial.begin(9600);

  digitalWrite(relay, LOW);
}

void loop() {

  int sensorValue = digitalRead(irSensor);

  Serial.print("IR Sensor: ");
  Serial.println(sensorValue);

  // Most IR obstacle sensors output LOW when an object is detected
  if (sensorValue == LOW) {
    // Object Detected

    digitalWrite(led, HIGH);
    digitalWrite(buzzer, HIGH);
    digitalWrite(relay, HIGH);
  }
  else {
    // No Object

    digitalWrite(led, LOW);
    digitalWrite(buzzer, LOW);
    digitalWrite(relay, LOW);
  }

  delay(100);
}