#include <DHT.h>

#define DHTPIN 2
#define DHTTYPE DHT11      

DHT dht(DHTPIN, DHTTYPE);

const int greenLED = 8;
const int yellowLED = 9;
const int redLED = 10;

void setup() {
  Serial.begin(9600);
  dht.begin();

  pinMode(greenLED, OUTPUT);
  pinMode(yellowLED, OUTPUT);
  pinMode(redLED, OUTPUT);
}

void loop() {

  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();

  if (isnan(humidity) || isnan(temperature)) {
    Serial.println("Failed to read from DHT sensor!");
    delay(2000);
    return;
  }

  
  Serial.println("-----------------------------");
  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" °C");

  Serial.print("Humidity: ");
  Serial.print(humidity);
  Serial.println(" %");


  if (temperature < 25) {
    digitalWrite(greenLED, HIGH);
    digitalWrite(yellowLED, LOW);
    digitalWrite(redLED, LOW);

    Serial.println("Status: LOW Temperature");
  }
  else if (temperature >= 25 && temperature <= 35) {
    digitalWrite(greenLED, LOW);
    digitalWrite(yellowLED, HIGH);
    digitalWrite(redLED, LOW);

    Serial.println("Status: NORMAL Temperature");
  }
  else {
    digitalWrite(greenLED, LOW);
    digitalWrite(yellowLED, LOW);
    digitalWrite(redLED, HIGH);

    Serial.println("Status: HIGH Temperature");
  }

  delay(2000);
}