#include <Arduino.h>

#include <TFT_eSPI.h>
#include <SPI.h>
TFT_eSPI tft = TFT_eSPI();

#define BUTTON_LEFT 0
#define BUTTON_RIGHT 35

void setup()
{
  // init serial
  Serial.begin(9600);
  Serial.println("\n[system] Hello, world!");
  
  // init TFT display
  tft.init();
  tft.setRotation(1);
  tft.setTextSize(2);
  Serial.println("[tft] Initialized");
  
  // welcome the user
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_WHITE);
  tft.drawString("Norcus keyboard", 20, 20, 2);
  tft.drawString("Firmware v0.1", 20, 50, 1);
  Serial.println("[tft] Welcome message displayed");

  // setup buttons
  pinMode(BUTTON_LEFT, INPUT_PULLUP);
  pinMode(BUTTON_RIGHT, INPUT_PULLUP);
}

void loop()
{
  bool leftPressed = digitalRead(BUTTON_LEFT) == LOW;
  bool rightPressed = digitalRead(BUTTON_RIGHT) == LOW;

  if (leftPressed) {
    tft.fillRect(0, 80, 135, 30, TFT_BLACK);
    tft.setTextColor(TFT_GREEN, TFT_BLACK);
    tft.drawString("LEFT", 20, 80, 2);
  } else if (rightPressed) {
    tft.fillRect(0, 80, 135, 30, TFT_BLACK);
    tft.setTextColor(TFT_BLUE, TFT_BLACK);
    tft.drawString("RIGHT", 20, 80, 2);
  } else {
    // delete text if buttons are not pressed
    tft.fillRect(0, 80, 135, 30, TFT_BLACK);
  }
  delay(50);
}

