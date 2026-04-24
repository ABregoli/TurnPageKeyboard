#include <Arduino.h>
#include <HijelHID_BLEKeyboard.h>

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#include "ABTime.h"
#include "Graphics.h"


HijelHID_BLEKeyboard bleKeyboard("DIX-PAD", "ESP32", 100);

#define _DEBUG
#define BUTTON_UP 1
#define BUTTON_DOWN 0
#define LED 10

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 32

#define OLED_ADDR 0x3C
#define I2C_SDA 8
#define I2C_SCL 9

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
GETimeMillis timerUpDown;

Graphics graphics(&display);

volatile bool buttonFlagUP = false;
volatile bool buttonFlagDOWN = false;

void IRAM_ATTR handleButtonUPInterrupt() {
  buttonFlagUP = true;
}

void IRAM_ATTR handleButtonDOWNInterrupt() {
  buttonFlagDOWN = true;
}

void setup() {
  pinMode(BUTTON_UP, INPUT_PULLUP);
  pinMode(BUTTON_DOWN, INPUT_PULLUP);
  pinMode(LED, OUTPUT);

  attachInterrupt(digitalPinToInterrupt(BUTTON_UP), handleButtonUPInterrupt, FALLING);
  attachInterrupt(digitalPinToInterrupt(BUTTON_DOWN), handleButtonDOWNInterrupt, FALLING);

#ifdef _DEBUG
  Serial.begin(115200);
#endif

  bleKeyboard.begin();
  
  Wire.begin(I2C_SDA, I2C_SCL);

  
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    #ifdef _DEBUG
    Serial.println("Errore inizializzazione SSD1306");
    #endif
  }
  display.clearDisplay();

  graphics.SetMainScreen();

}



void loop() {
  
  timerUpDown.run();

  //disegno simboli e controllo connessione
  if(bleKeyboard.isConnected()) {
    graphics.setBLEConnected();
  }else{
    graphics.setBLEDisconnected();
  }

  //Rilevamento pressione pulsanti
  if(buttonFlagDOWN){
    buttonFlagDOWN = false;
    
    if(timerUpDown.timeout()){
      Serial.println("DOWN");
      timerUpDown.Start(200);
      bleKeyboard.tap(KEY_DOWN, KEY_MOD_LALT);
    }
  }

  if(buttonFlagUP){
    buttonFlagUP = false;
    
    if(timerUpDown.timeout()){
      timerUpDown.Start(200);
      Serial.println("UP");
      bleKeyboard.tap(KEY_UP, KEY_MOD_LALT);
    }

  }

}