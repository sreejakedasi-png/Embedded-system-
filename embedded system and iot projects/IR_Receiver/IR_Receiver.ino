#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "Saikiran4gGG";
const char* password = "Sai@787027";

WebServer server(80);

const int led1 = 25;
const int led2 = 26;
const int led3 = 27;

bool state1 = false;
bool state2 = false;
bool state3 = false;

void handleRoot() {

  String page = R"====(
<!DOCTYPE html>
<html>
<head>

<title>ESP32 LED Control</title>

<style>

body{
background:#f4f4f4;
font-family:Arial;
text-align:center;
}

h1{
color:#333;
}

button{
width:180px;
height:60px;
font-size:22px;
margin:15px;
border:none;
border-radius:10px;
cursor:pointer;
background:#2196F3;
color:white;
}

button:hover{
background:#0b7dda;
}

</style>

</head>

<body>

<h1>ESP32 LED Control</h1>

<p><button onclick="location.href='/led1'">Toggle LED 1</button></p>

<p><button onclick="location.href='/led2'">Toggle LED 2</button></p>

<p><button onclick="location.href='/led3'">Toggle LED 3</button></p>

</body>
</html>

)====";

  server.send(200, "text/html", page);
}

void handleLED1() {
  state1 = !state1;
  digitalWrite(led1, state1);
  server.sendHeader("Location", "/");
  server.send(303);
}

void handleLED2() {
  state2 = !state2;
  digitalWrite(led2, state2);
  server.sendHeader("Location", "/");
  server.send(303);
}

void handleLED3() {
  state3 = !state3;
  digitalWrite(led3, state3);
  server.sendHeader("Location", "/");
  server.send(303);
}

void setup() {

  Serial.begin(115200);

  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  pinMode(led3, OUTPUT);

  digitalWrite(led1, LOW);
  digitalWrite(led2, LOW);
  digitalWrite(led3, LOW);

  WiFi.softAP(ssid, password);

  Serial.println();
  Serial.println("ESP32 Access Point Started");
  Serial.print("SSID: ");
  Serial.println(ssid);

  Serial.print("Password: ");
  Serial.println(password);

  Serial.print("IP Address: ");
  Serial.println(WiFi.softAPIP());

  server.on("/", handleRoot);
  server.on("/led1", handleLED1);
  server.on("/led2", handleLED2);
  server.on("/led3", handleLED3);

  server.begin();

  Serial.println("Web Server Started");
}

void loop() {
  server.handleClient();
}