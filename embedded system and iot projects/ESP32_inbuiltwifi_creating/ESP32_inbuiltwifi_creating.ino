#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "Saikiran4Ggg";
const char* password = "Sai@787027";

WebServer server(80);

String message = "Hello!";

void handleRoot() {
  String page = "<!DOCTYPE html><html>";
  page += "<head>";
  page += "<meta http-equiv='refresh' content='1'>";
  page += "<title>ESP32 Web Server</title>";
  page += "</head>";
  page += "<body style='font-family:Arial;text-align:center;margin-top:50px;'>";
  page += "<h1>ESP32 Web Page</h1>";
  page += "<h2>" + message + "</h2>";
  page += "</body></html>";

  server.send(200, "text/html", page);
}

void setup() {
  Serial.begin(115200);

  WiFi.begin(ssid, password);

  Serial.print("Connecting");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected!");
  Serial.print("ESP32 IP Address: ");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.begin();

  Serial.println("Web Server Started");
}

void loop() {

  server.handleClient();

  if (Serial.available()) {
    message = Serial.readStringUntil('\n');
    message.trim();

    Serial.print("Received: ");
    Serial.println(message);
  }
}