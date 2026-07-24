// IR Sensor with LED and Buzzer

const int irSensor = 7;
const int led = 2;
const int buzzer = 5;

void setup() {
  pinMode(irSensor, INPUT);
  pinMode(led, OUTPUT);
  pinMode(buzzer, OUTPUT);

  Serial.begin(9600);
}

void loop() {

  int sensorValue = digitalRead(irSensor);

  Serial.print("IR Sensor: ");
  Serial.println(sensorValue);

  // Most IR sensors output LOW when an object is detected
  if (sensorValue == LOW) {
    // Object Detected
    digitalWrite(led, HIGH);
    digitalWrite(buzzer, HIGH);
  }
  else {
    // No Object Detected
    digitalWrite(led, LOW);
    digitalWrite(buzzer, LOW);
  }

  delay(100);
}