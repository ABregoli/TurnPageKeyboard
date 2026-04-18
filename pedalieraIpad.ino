#include <Arduino.h>
#include <HijelHID_BLEKeyboard.h>

HijelHID_BLEKeyboard bleKeyboard("Pedaliera DIX", "ESP32", 100);

//#define _DEBUG
#define BUTTON_UP 4
#define BUTTON_DOWN 3
#define LED 8
#define BUZZER 10


void setup() {
  pinMode(BUTTON_UP, INPUT_PULLUP);
  pinMode(BUTTON_DOWN, INPUT_PULLUP);
  pinMode(LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

#ifdef _DEBUG
  Serial.begin(115200);
#endif

  bleKeyboard.begin();
}

void loop() {

  if(bleKeyboard.isConnected()) {
    digitalWrite(8, LOW);

    if(digitalRead(BUTTON_DOWN)==HIGH){
      bleKeyboard.tap(KEY_DOWN, KEY_MOD_LALT);
#ifdef _DEBUG 
      Serial.println("Down");
#endif
      delay(100);
    }

    if(digitalRead(BUTTON_UP)==HIGH){
      bleKeyboard.tap(KEY_UP, KEY_MOD_LALT);
#ifdef _DEBUG 
      Serial.println("Up");
#endif
      delay(100);
    }

  }else{
    digitalWrite(8, HIGH);
  }
}