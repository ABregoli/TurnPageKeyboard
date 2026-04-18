#include <Arduino.h>
#include <HijelHID_BLEKeyboard.h>

HijelHID_BLEKeyboard bleKeyboard("Pedaliera DIX", "ESP32", 100);

//#define _DEBUG
#define BUTTON_UP 4
#define BUTTON_DOWN 3
#define LED 8


void setup() {
  pinMode(BUTTON_UP, INPUT_PULLUP);
  pinMode(BUTTON_DOWN, INPUT_PULLUP);
  pinMode(LED, OUTPUT);

#ifdef _DEBUG
  Serial.begin(115200);
#endif

  bleKeyboard.begin();
}

int stato = 0;

void loop() {

  if(bleKeyboard.isConnected()) {
    digitalWrite(8, LOW);

    switch(stato){
      case 0:
        if(digitalRead(BUTTON_DOWN)==HIGH){
          bleKeyboard.tap(KEY_DOWN, KEY_MOD_LALT);
          delay(200);
          stato = 1;
          break;
        }

        if(digitalRead(BUTTON_UP)==HIGH){
          bleKeyboard.tap(KEY_UP, KEY_MOD_LALT);
          delay(200);
          stato = 4;
          break;
        }
      break;
      case 1:
        if(digitalRead(BUTTON_UP)==HIGH){
          bleKeyboard.tap(KEY_UP, KEY_MOD_LALT);
          delay(200);
          stato = 4;
          break;
        }

        if(digitalRead(BUTTON_DOWN)==LOW){
          stato = 0;
          break;
        }
      break;

      case 4:
        if(digitalRead(BUTTON_DOWN)==HIGH){
          bleKeyboard.tap(KEY_DOWN, KEY_MOD_LALT);
          delay(200);
          stato = 1;
          break;
        }
        if(digitalRead(BUTTON_UP)==LOW){
          stato = 0;
          break;
        }
      break;
    }
 

  }else{
    digitalWrite(8, HIGH);
    stato = 0;
  }
}