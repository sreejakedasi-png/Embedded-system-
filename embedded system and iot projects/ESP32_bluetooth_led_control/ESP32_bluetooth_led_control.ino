#include <WiFi.h>
#include <WebServer.h>
#include <DHT.h>


const char* ssid = "Saikiran4Ggg";
const char* password = "Sai@787027";


#define DHTPIN 4
#define DHTTYPE DHT11


#define RELAY_PIN 26

DHT dht(DHTPIN, DHTTYPE);
WebServer server(80);

void handleRoot() {

  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  String fanStatus = "OFF";

  
  if (!isnan(temperature) && !isnan(humidity)) {

  
    if (temperature > 33) {
      digitalWrite(RELAY_PIN, LOW);     
      fanStatus = "OFF";
    } else {
      digitalWrite(RELAY_PIN, HIGH);    
      fanStatus = "ON";
    }
  }

  String html = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta charset="UTF-8">
<meta http-equiv="refresh" content="1">
<title>ESP32 Smart Fan</title>
<style>
body{
    background:#0f172a;
    color:white;
    font-family:Arial;
    text-align:center;
}
.card{
    margin:auto;
    margin-top:50px;
    width:320px;
    background:#1e293b;
    border-radius:15px;
    padding:25px;
    box-shadow:0 0 15px cyan;
}
.value{
    font-size:34px;
    color:#38bdf8;
    font-weight:bold;
}
.status{
    font-size:30px;
    color:#00ff66;
}
</style>
</head>
<body>

<div class="card">

<h1>ESP32 Smart Fan</h1>

<p>🌡 Temperature</p>
<div class="value">
)rawliteral";

  if (isnan(temperature))
    html += "Error";
  else
    html += String(temperature, 1) + " °C";

  html += R"rawliteral(
</div>

<p>💧 Humidity</p>
<div class="value">
)rawliteral";

  if (isnan(humidity))
    html += "Error";
  else
    html += String(humidity, 1) + " %";

  html += R"rawliteral(
</div>

<p>🌀 Fan Status</p>
<div class="status">
)rawliteral";

  html += fanStatus;

  html += R"rawliteral(
</div>

</div>

</body>
</html>
)rawliteral";

  server.send(200, "text/html", html);
}

void setup() {

  Serial.begin(115200);

  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW); 

  dht.begin();

  Serial.println();
  Serial.print("Connecting to WiFi");

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi Connected Successfully!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.begin();

  Serial.println("Web Server Started");
}

void loop() {
  server.handleClient();
}