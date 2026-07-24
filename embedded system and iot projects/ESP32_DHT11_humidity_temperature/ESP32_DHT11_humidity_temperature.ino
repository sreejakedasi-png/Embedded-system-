


#define BLYNK_TEMPLATE_ID "TMPL3KKUeBX52"
#define BLYNK_TEMPLATE_NAME "DHT11"
#define BLYNK_AUTH_TOKEN "i9Tl8IKz9DO9aNB6GFY3alukG5aZm5q-"

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include <DHT.h>


char ssid[] = "Saikiran4Ggg";
char pass[] = "Sai@787027";


#define DHTPIN 4
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

BlynkTimer timer;

bool alertSent = false;


void sendSensor()
{
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  if (isnan(temperature) || isnan(humidity))
  {
    Serial.println("Failed to read from DHT11!");
    return;
  }

  
  Blynk.virtualWrite(V1, temperature);
  Blynk.virtualWrite(V2, humidity);


  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.print(" °C");

  Serial.print("    Humidity: ");
  Serial.print(humidity);
  Serial.println(" %");

  
  if (temperature > 34 && !alertSent)
  {
    Blynk.logEvent(
      "high_temp",
      "⚠ Warning! High Temperature Detected.\nTemperature: " + String(temperature) + " °C"
    );

    Serial.println("High Temperature Alert Sent!");
    alertSent = true;
  }

  
  if (temperature <= 34)
  {
    alertSent = false;
  }
}

void setup()
{
  Serial.begin(115200);

  dht.begin();

  Serial.println();
  Serial.println("Connecting to WiFi...");

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  Serial.println("Connected to Blynk!");

 
  timer.setInterval(2000L, sendSensor);
}

void loop()
{
  Blynk.run();
  timer.run();
}