#define BLYNK_PRINT Serial

#define BLYNK_TEMPLATE_ID "TMPL3WmQkEnjN"
#define BLYNK_TEMPLATE_NAME "IOT BASED HOME AUTOMATION SYSTEM"
#define BLYNK_AUTH_TOKEN "l0MBYNCbOzPbbxagvEAGzUSrz5Bo4U38"

#include <ESP8266WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp8266.h>
#include <SoftwareSerial.h>

// VC02 connection pins
SoftwareSerial Serial2(5, 4); // RX=D1, TX=D2

unsigned int receivedValue = 0;
byte prevByte = 0; 

// WiFi credentials
char ssid[] = "UJJWAL";
char pass[] = "UJJWAL12";

// ===== RELAY PINS =====
// Change pins if needed
#define RELAY1 14   // D5 → Light
#define RELAY2 12   // D6 → Motor
#define RELAY3 13   // D7 → Heater
#define RELAY4 15   // D8 → Fan

// ===== BLYNK CONTROL =====
BLYNK_WRITE(V0) { digitalWrite(RELAY1, param.asInt()); } // Light
BLYNK_WRITE(V1) { digitalWrite(RELAY2, param.asInt()); } // Motor
BLYNK_WRITE(V2) { digitalWrite(RELAY3, param.asInt()); } // Heater
BLYNK_WRITE(V3) { digitalWrite(RELAY4, param.asInt()); } // Fan

void setup() {
  Serial.begin(9600);
  Serial2.begin(9600);

  pinMode(RELAY1, OUTPUT);
  pinMode(RELAY2, OUTPUT);
  pinMode(RELAY3, OUTPUT);
  pinMode(RELAY4, OUTPUT);

  // All OFF initially
  digitalWrite(RELAY1, LOW);
  digitalWrite(RELAY2, LOW);
  digitalWrite(RELAY3, LOW);
  digitalWrite(RELAY4, LOW);

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
}

void loop() {
  Blynk.run();

  if (Serial2.available()) {

  byte currentByte = Serial2.read();

  // Only accept valid starting bytes
  if (prevByte == 0xAA || prevByte == 0xBB || 
      prevByte == 0xCC || prevByte == 0xFF) {

    receivedValue = (prevByte << 8) | currentByte;

    Serial.print("Received HEX value: 0x");
    Serial.println(receivedValue, HEX);
  }

  // Update previous byte for next cycle
  prevByte = currentByte;
}
    
  

  // ===== VC02 VOICE CONTROL =====

  if (receivedValue==0XAA11){
    digitalWrite(RELAY1, HIGH);
      Blynk.virtualWrite(V0, 1);

  }else if(receivedValue==0XAA00){
    digitalWrite(RELAY1, LOW);
      Blynk.virtualWrite(V0, 0);
  
  }else if(receivedValue==0XAA02){
    digitalWrite(RELAY2, LOW);
      Blynk.virtualWrite(V1, 1);
  
  }else if(receivedValue==0XAA01){
    digitalWrite(RELAY2, HIGH);
      Blynk.virtualWrite(V1, 0);

  }else if(receivedValue==0XFF01){
    digitalWrite(RELAY3, HIGH);
      Blynk.virtualWrite(V2, 1);

  }else if(receivedValue==0XFF02){
    digitalWrite(RELAY3, LOW);
      Blynk.virtualWrite(V2, 0);

  }else if(receivedValue==0XFF11){
    digitalWrite(RELAY4, HIGH);
      Blynk.virtualWrite(V3, 1);

  }else if(receivedValue==0XFF00){
    digitalWrite(RELAY4, LOW);
      Blynk.virtualWrite(V3, 0);

  }
 

  delay(10);
  receivedValue = 0;
}