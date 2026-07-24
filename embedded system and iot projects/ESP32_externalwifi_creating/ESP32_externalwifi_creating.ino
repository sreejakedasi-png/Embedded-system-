

#define BLYNK_TEMPLATE_ID "TMPL36vPN72R6"
#define BLYNK_TEMPLATE_NAME "pallavi iot"
#define BLYNK_AUTH_TOKEN "UA61IzP_YtmazZhZ3tCr1jc_K8yYT68j"

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>


char ssid[] = "Saikiran4Ggg";
char pass[] = "Sai@787027";


#define LED1 23
#define LED2 22
#define LED3 21

void setup()
{
  Serial.begin(115200);

  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);
  pinMode(LED3, OUTPUT);

  digitalWrite(LED1, LOW);
  digitalWrite(LED2, LOW);
  digitalWrite(LED3, LOW);

  Serial.println("Connecting to WiFi and Blynk...");

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  Serial.println("Connected!");
}


BLYNK_WRITE(V1)
{
  int value = param.asInt();
  digitalWrite(LED1, value);

  Serial.print("LED1: ");
  Serial.println(value ? "ON" : "OFF");
}


BLYNK_WRITE(V2)
{
  int value = param.asInt();
  digitalWrite(LED2, value);

  Serial.print("LED2: ");
  Serial.println(value ? "ON" : "OFF");
}


BLYNK_WRITE(V3)
{
  int value = param.asInt();
  digitalWrite(LED3, value);

  Serial.print("LED3: ");
  Serial.println(value ? "ON" : "OFF");
}

void loop()
{
  Blynk.run();
}