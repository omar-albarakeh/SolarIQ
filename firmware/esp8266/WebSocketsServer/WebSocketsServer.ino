#include <Servo.h>
#include <ESP8266WiFi.h>
#include <WebSocketsServer.h>
#include <ArduinoJson.h>

Servo myServo;
const int servoPin = D4;
const int minAngle = 0;
const int maxAngle = 190;
const int stepDelay = 3;
bool servoEnabled = false;
int angle = 0;

const char* ssid = "test";
const char* password = "testtest";

WebSocketsServer webSocket = WebSocketsServer(81);

const int potentiometerPin = A0;

const int datasetSize = 50;
float voltageDataset[datasetSize] = {
  24.0, 23.8, 23.6, 23.4, 23.2, 23.0, 22.8, 22.6, 22.4, 22.2,
  22.0, 21.8, 21.6, 21.4, 21.2, 21.0, 20.8, 20.6, 20.4, 20.2,
  20.0, 19.8, 19.6, 19.4, 19.2, 19.0, 18.8, 18.6, 18.4, 18.2,
  18.0, 17.8, 17.6, 17.4, 17.2, 17.0, 16.8, 16.6, 16.4, 16.2,
  16.0, 15.8, 15.6, 15.4, 15.2, 15.0, 14.8, 14.6, 14.4, 14.2
};
float currentDataset[datasetSize] = {
  10.0, 10.2, 10.4, 10.6, 10.8, 11.0, 11.2, 11.4, 11.6, 11.8,
  12.0, 12.2, 12.4, 12.6, 12.8, 13.0, 13.2, 13.4, 13.6, 13.8,
  14.0, 14.2, 14.4, 14.6, 14.8, 15.0, 15.2, 15.4, 15.6, 15.8,
  16.0, 16.2, 16.4, 16.6, 16.8, 17.0, 17.2, 17.4, 17.6, 17.8,
  18.0, 18.2, 18.4, 18.6, 18.8, 19.0, 19.2, 19.4, 19.6, 19.8
};
int datasetIndex = 0;

void setup() {
  Serial.begin(115200);

  myServo.attach(servoPin);

  Serial.println("Connecting to Wi-Fi...");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected to Wi-Fi");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());

  webSocket.begin();
  webSocket.onEvent(webSocketEvent);
  Serial.println("WebSocket server started on port 81");
}

void loop() {
  webSocket.loop();

  if (servoEnabled) {
    for (angle = minAngle; angle <= maxAngle; angle++) {
      myServo.write(angle);
      delay(stepDelay);
    }
    delay(1000);

    for (angle = maxAngle; angle >= minAngle; angle--) {
      myServo.write(angle);
      delay(stepDelay);
    }
    delay(1000);
  }

  if (datasetIndex < datasetSize) {
    float voltage = voltageDataset[datasetIndex];
    float current = currentDataset[datasetIndex];
    float soc = calculateSoC(voltage, current);

    int potentiometerValue = analogRead(potentiometerPin);
    int potentio = map(potentiometerValue, 0, 1023, 0, 100);

    StaticJsonDocument<128> doc;
    doc["potentio"] = potentio;
    doc["voltage"] = voltage;
    doc["current"] = current;
    doc["soc"] = soc;
    String jsonMessage;
    serializeJson(doc, jsonMessage);

    webSocket.broadcastTXT(jsonMessage);
    Serial.println("Sent: " + jsonMessage);

    datasetIndex++;
  } else {
    datasetIndex = 0;
  }

  delay(1000);
}

void webSocketEvent(uint8_t clientNum, WStype_t type, uint8_t* payload, size_t length) {
  switch (type) {
    case WStype_DISCONNECTED:
      Serial.printf("[%u] Disconnected\n", clientNum);
      break;
    case WStype_CONNECTED: {
      IPAddress ip = webSocket.remoteIP(clientNum);
      Serial.printf("[%u] Connected from %s\n", clientNum, ip.toString().c_str());
      break;
    }
    case WStype_TEXT: {
      String message = String((char *)payload);
      Serial.printf("[%u] Received: %s\n", clientNum, payload);

      if (message == "on") {
        servoEnabled = true;
        Serial.println("Servo enabled");
      } else if (message == "off") {
        servoEnabled = false;
        Serial.println("Servo disabled");
      }
      break;
    }
  }
}

float calculateSoC(float voltage, float current) {
  const float minVoltage = 14.0;
  const float maxVoltage = 24.0;
  return ((voltage - minVoltage) / (maxVoltage - minVoltage)) * 100;
}