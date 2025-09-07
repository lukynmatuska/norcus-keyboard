#include <Arduino.h>
#include <TFT_eSPI.h>
#include <SPI.h>
#include <BleKeyboard.h>

String getBleName()
{
  // Get unique device ID (last 3 bytes of ESP32 MAC)
  uint64_t chipid = ESP.getEfuseMac();
  char buf[32];
  snprintf(buf, sizeof(buf), "Norcus KB %06X", (uint32_t)(chipid & 0xFFFFFF));
  return String(buf);
}

TFT_eSPI tft = TFT_eSPI();
BleKeyboard bleKeyboard(std::string(getBleName().c_str()));

#define BUTTON_LEFT 0
#define BUTTON_RIGHT 35
const int display_height = 135; // pixels
const int display_width = 240; // pixels

void tftPrintTitle(int fgColor = TFT_WHITE, int bgColor = TFT_BLACK)
{
  tft.setTextColor(fgColor, bgColor);
  tft.drawString("Norcus keyboard", 20, 0, 2);
}

void tftPrintWelcome()
{
  tft.fillScreen(TFT_BLACK);
  tftPrintTitle();
  tft.drawString("Firmware v0.1", 20, 30, 1);
  Serial.println("[tft] Welcome message displayed");
}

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
  tftPrintWelcome();

  // setup buttons
  pinMode(BUTTON_LEFT, INPUT_PULLUP);
  pinMode(BUTTON_RIGHT, INPUT_PULLUP);

  // init BLE keyboard
  bleKeyboard.begin();
  Serial.println("[bleKeyboard] Initialized");
}

void bleShowStatus(
    const bool connected,
    const int tft_x = 0,
    const int tft_y = (display_height-16),
    const int font = 1)
{
  if (connected)
  {
    tft.setTextColor(TFT_GREEN, TFT_BLACK);
    tft.drawString("BLE OK ", tft_x, tft_y, font);
    Serial.println("[bleKeyboard] Connected");
  }
  else
  {
    tft.setTextColor(TFT_BLACK, TFT_RED);
    tft.drawString("BLE NOK", tft_x, tft_y, font);
    Serial.println("[bleKeyboard] Disconnected");
  }
}

void loop()
{
  static bool leftWasPressed = false;
  static bool rightWasPressed = false;

  bool leftPressed = digitalRead(BUTTON_LEFT) == LOW;
  bool rightPressed = digitalRead(BUTTON_RIGHT) == LOW;

  if (bleKeyboard.isConnected())
  {
    static bool wasConnected = false;
    if (!wasConnected)
    {
      bleShowStatus(true);
      wasConnected = true;
    }

    if (leftPressed && !leftWasPressed)
    {
      bleKeyboard.press(KEY_LEFT_ARROW);
      tft.fillRect(0, 80, 135, 30, TFT_BLACK);
      tft.setTextColor(TFT_GREEN, TFT_BLACK);
      tft.drawString("LEFT", 20, 80, 2);
    }
    else if (!leftPressed && leftWasPressed)
    {
      bleKeyboard.release(KEY_LEFT_ARROW);
      tft.fillRect(0, 80, 135, 30, TFT_BLACK);
    }

    if (rightPressed && !rightWasPressed)
    {
      bleKeyboard.press(KEY_RIGHT_ARROW);
      tft.fillRect(0, 80, 135, 30, TFT_BLACK);
      tft.setTextColor(TFT_BLUE, TFT_BLACK);
      tft.drawString("RIGHT", 20, 80, 2);
    }
    else if (!rightPressed && rightWasPressed)
    {
      bleKeyboard.release(KEY_RIGHT_ARROW);
      tft.fillRect(0, 80, 135, 30, TFT_BLACK);
    }
  }
  else
  {
    static bool wasConnected = true;
    if (wasConnected)
    {
      bleShowStatus(false);
      wasConnected = false;
    }
  }

  leftWasPressed = leftPressed;
  rightWasPressed = rightPressed;
  delay(20);
}
