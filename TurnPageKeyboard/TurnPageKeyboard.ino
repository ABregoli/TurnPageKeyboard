#include <Arduino.h>
#include <HijelHID_BLEKeyboard.h>

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#include "Button.h"
#include "Graphics.h"


HijelHID_BLEKeyboard bleKeyboard("DIX-PAD", "ESP32", 100);

#define _DEBUG
#define BUTTON_UP 1
#define BUTTON_DOWN 0

// Livello letto quando il pulsante e' premuto:
//   LOW  = pulsante collegato tra GPIO e GND
//   HIGH = pulsante collegato tra GPIO e 3V3 (come in Sketch.pdf)
#define BUTTON_PRESSED LOW

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 32

#define OLED_ADDR 0x3C
#define I2C_SDA 8
#define I2C_SCL 9

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

Graphics graphics(&display);

Button buttonUP(BUTTON_UP, BUTTON_PRESSED);
Button buttonDOWN(BUTTON_DOWN, BUTTON_PRESSED);

void setup() {
  buttonUP.begin();
  buttonDOWN.begin();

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
  //disegno simboli e controllo connessione
  if(bleKeyboard.isConnected()) {
    graphics.setBLEConnected();
  }else{
    graphics.setBLEDisconnected();
  }

  //Rilevamento pressione pulsanti
  if(buttonDOWN.pressed()){
#ifdef _DEBUG
    Serial.println("DOWN");
#endif
    bleKeyboard.tap(KEY_DOWN, KEY_MOD_LALT);
  }

  if(buttonUP.pressed()){
#ifdef _DEBUG
    Serial.println("UP");
#endif
    bleKeyboard.tap(KEY_UP, KEY_MOD_LALT);
  }

}
