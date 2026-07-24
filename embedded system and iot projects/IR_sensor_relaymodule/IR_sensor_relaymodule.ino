#include <IRremote.hpp>

#define IR_RECEIVE_PIN 2
#define LED_PIN 8

const uint32_t ON_CODE  = 0xFE01EF00;
const uint32_t OFF_CODE = 0xFF00EF00;

void setup() {
  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  IrReceiver.begin(IR_RECEIVE_PIN, ENABLE_LED_FEEDBACK);

  Serial.println("IR LED Control Ready");
}

void loop() {

  if (IrReceiver.decode()) {

    uint32_t receivedCode = IrReceiver.decodedIRData.decodedRawData;

    Serial.print("Received Code: 0x");
    Serial.println(receivedCode, HEX);

    if (receivedCode == ON_CODE) {
      digitalWrite(LED_PIN, HIGH);
      Serial.println("LED ON");
    }
    else if (receivedCode == OFF_CODE) {
      digitalWrite(LED_PIN, LOW);
      Serial.println("LED OFF");
    }

    IrReceiver.resume();
  }
}