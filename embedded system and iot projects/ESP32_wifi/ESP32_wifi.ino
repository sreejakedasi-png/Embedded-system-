

#define BLYNK_TEMPLATE_ID "TMPL3grEu58VK"
#define BLYNK_TEMPLATE_NAME "Servo motor"
#define BLYNK_AUTH_TOKEN "blBntbSNLSSr-n-JuoDbcXKM8i4RJ8Cs"

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include <ESP32Servo.h>


char ssid[] = "Saikiran4Ggg";
char pass[] = "Sai@787027";


#define SERVO_PIN 18

Servo myServo;

BlynkTimer timer;



BLYNK_WRITE(V1)
{
  int angle = param.asInt();

  if(angle >= 0 && angle <= 180)
  {
    myServo.write(angle);

    Serial.print("Servo Angle: ");
    Serial.print(angle);
    Serial.println("°");
  }
}


void setup()
{
  Serial.begin(115200);

  
  myServo.attach(SERVO_PIN);

 
  myServo.write(90);

  Serial.println("Connecting to WiFi...");

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  Serial.println("Connected to Blynk!");
}


void loop()
{
  Blynk.run();
  timer.run();
}