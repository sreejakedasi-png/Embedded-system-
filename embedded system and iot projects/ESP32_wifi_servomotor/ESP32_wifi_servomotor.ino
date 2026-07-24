#include <WiFi.h>
#include <WebServer.h>


const char* ssid = "ESP32_Sreeja";
const char* password = "12345678";

WebServer server(80);

void handleRoot() {
  String html = "<!DOCTYPE html>";
  html += "<html>";
  html += "<head><title>ESP32 Web Server</title></head>";
  html += "<body style='text-align:center; font-family:Arial;'>";
  html += "<h1>Welcome</h1>";
  html += "<h2>My Name is shishir</h2>";
  html += "</body></html>";

  server.send(200, "text/html", html);
}

void setup() {
  Serial.begin(115200);

  
  WiFi.softAP(ssid, password);

  Serial.println("WiFi Started");
  Serial.print("IP Address: ");
  Serial.println(WiFi.softAPIP());

  server.on("/", handleRoot);
  server.begin();

  Serial.println("Web Server Started");
}

void loop() {
  server.handleClient();
}