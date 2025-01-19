#include <Servo.h>
#include <ESP8266WiFi.h>
#include <WebSocketsServer.h>
#include <ArduinoJson.h>

const char* ssid = "test";
const char* password = "testtest";

WebSocketsServer webSocket = WebSocketsServer(81);


const int potentiometerPin = A0;

Servo myServo;
const int servoPin = D4;
const int minAngle = 0;
const int maxAngle = 190;
const int stepDelay = 3;
bool servoEnabled = false;
int angle = 0;

void setup() {
  // put your setup code here, to run once:

}

void loop() {
  // put your main code here, to run repeatedly:

}
