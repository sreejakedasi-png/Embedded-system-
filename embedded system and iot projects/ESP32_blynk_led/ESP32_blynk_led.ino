#include "BluetoothSerial.h"

BluetoothSerial SerialBT;

const int LED1 = 25;
const int LED2 = 26;
const int LED3 = 27;

void setup() {
  Serial.begin(115200);

  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);
  pinMode(LED3, OUTPUT);

  digitalWrite(LED1, LOW);
  digitalWrite(LED2, LOW);
  digitalWrite(LED3, LOW);

  SerialBT.begin("ESP32_BT_Control"); 

  Serial.println("Bluetooth Started");
  Serial.println("Pair with: ESP32_BT_Control");
}

void loop() {

  if (SerialBT.available()) {

    String cmd = SerialBT.readStringUntil('\n');
    cmd.trim();

    Serial.print("Received: ");
    Serial.println(cmd);

    if (cmd == "LED1 ON") digitalWrite(LED1, HIGH);
    else if (cmd == "LED1 OFF") digitalWrite(LED1, LOW);

    else if (cmd == "LED2 ON") digitalWrite(LED2, HIGH);
    else if (cmd == "LED2 OFF") digitalWrite(LED2, LOW);

    else if (cmd == "LED3 ON") digitalWrite(LED3, HIGH);
    else if (cmd == "LED3 OFF") digitalWrite(LED3, LOW);

    else if (cmd == "ALL ON") {
      digitalWrite(LED1, HIGH);
      digitalWrite(LED2, HIGH);
      digitalWrite(LED3, HIGH);
    }

    else if (cmd == "ALL OFF") {
      digitalWrite(LED1, LOW);
      digitalWrite(LED2, LOW);
      digitalWrite(LED3, LOW);
    }

    SerialBT.println("Command Executed");
  }
}