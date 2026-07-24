
// MQ-3 Smoke Sensor with Arduino Uno

const int smokeSensorPin = A0;
int sensorValue = 0;

void setup() {
  Serial.begin(9600);
}

void loop() {
  // Read the analog value from the sensor
  sensorValue = analogRead(smokeSensorPin);

  Serial.print("Smoke Sensor Value: ");
  Serial.println(sensorValue);

  // Check if smoke level is high
  if (sensorValue > 400) {   // Adjust this threshold as needed
    Serial.println("Warning: Smoke Detected!");
  } else {
    Serial.println("Air Quality Normal");
  }

  delay(1000);
}