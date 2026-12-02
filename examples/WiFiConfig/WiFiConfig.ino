/*
 * OnScreenKeyboard WiFi Configuration Example
 * 
 * This example shows how to use the keyboard for WiFi setup
 * 
 * Hardware required:
 * - ESP32 board
 * - Adafruit ILI9341 TFT display
 * - 3 buttons (UP, DOWN, OK)
 * 
 * Author: NOXUSTIC
 */

#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>
#include <OnScreenKeyboard.h>
#include <WiFi.h>
#include <Preferences.h>

#define TFT_CS 5
#define TFT_DC 2
#define TFT_RST 4

Adafruit_ILI9341 tft = Adafruit_ILI9341(TFT_CS, TFT_DC, TFT_RST);
OnScreenKeyboard keyboard(&tft);
Preferences preferences;

void drawCenteredText(const String& text, int16_t centerX, int16_t centerY) {
  int16_t x1, y1;
  uint16_t w, h;
  tft.getTextBounds(text.c_str(), 0, 0, &x1, &y1, &w, &h);
  tft.setCursor(centerX - w / 2 - x1, centerY - h / 2 - y1);
  tft.print(text);
}

// Button pins
#define BTN_UP 32
#define BTN_DOWN 33
#define BTN_OK 13

void setup() {
  Serial.begin(115200);
  
  // Initialize buttons
  pinMode(BTN_UP, INPUT_PULLUP);
  pinMode(BTN_DOWN, INPUT_PULLUP);
  pinMode(BTN_OK, INPUT_PULLUP);
  
  // Initialize display
  tft.begin();
  tft.setRotation(0);
  tft.fillScreen(TFT_BLACK);
  
  // Initialize keyboard with custom colors
  keyboard.begin(BTN_UP, BTN_DOWN, BTN_OK);
  keyboard.setColorScheme(
    0x0020,  // Background
    0x18C3,  // Key
    0x07FF,  // Key selected
    0xFFFF,  // Text
    0x8410,  // Text dim
    0x39C7,  // Border
    0xFBE0   // Special
  );
  
  // Load preferences
  preferences.begin("wifi_config", false);
  
  Serial.println("WiFi Configuration Ready!");
  
  // Run WiFi config
  wifiConfig();
}

void loop() {
  // Main loop - WiFi is configured
  tft.fillScreen(TFT_BLACK);
  
  if (WiFi.status() == WL_CONNECTED) {
    tft.setTextSize(2);
    tft.setTextColor(TFT_GREEN);
    drawCenteredText("WiFi Connected!", 120, 100);
    tft.setTextColor(TFT_WHITE);
    drawCenteredText(WiFi.localIP().toString(), 120, 130);
  } else {
    tft.setTextSize(2);
    tft.setTextColor(TFT_RED);
    drawCenteredText("Not Connected", 120, 120);
  }
  
  delay(5000);
  
  // Press OK to reconfigure
  if (!digitalRead(BTN_OK)) {
    while (!digitalRead(BTN_OK)) delay(10);
    wifiConfig();
  }
}

void wifiConfig() {
  tft.fillScreen(TFT_BLACK);
  
  // Show title
  tft.setTextSize(2);
  tft.setTextColor(TFT_CYAN);
  drawCenteredText("WIFI CONFIG", 120, 20);
  
  // Get SSID
  tft.setTextSize(1);
  tft.setTextColor(TFT_WHITE);
  tft.setCursor(10, 35);
  tft.print("Enter WiFi SSID:");
  
  String ssid = keyboard.getInput("", "");
  
  if (ssid.length() == 0) {
    showError("SSID required!");
    return;
  }
  
  // Get Password
  tft.fillScreen(TFT_BLACK);
  tft.setTextSize(2);
  tft.setTextColor(TFT_CYAN);
  drawCenteredText("WIFI CONFIG", 120, 20);
  
  tft.setTextSize(1);
  tft.setTextColor(TFT_WHITE);
  tft.setCursor(10, 35);
  tft.print("Enter Password:");
  
  String password = keyboard.getInput("", "");
  
  // Save to preferences
  preferences.putString("wifi_ssid", ssid);
  preferences.putString("wifi_pass", password);
  
  // Show connecting screen
  tft.fillScreen(TFT_BLACK);
  tft.setTextSize(2);
  tft.setTextColor(TFT_YELLOW);
  drawCenteredText("CONNECTING...", 120, 100);
  tft.setTextColor(TFT_WHITE);
  drawCenteredText(ssid, 120, 130);
  
  // Connect to WiFi
  WiFi.begin(ssid.c_str(), password.c_str());
  
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 20) {
    delay(500);
    tft.fillCircle(90 + (attempts % 5) * 12, 160, 4, TFT_CYAN);
    attempts++;
  }
  
  // Show result
  tft.fillScreen(TFT_BLACK);
  
  if (WiFi.status() == WL_CONNECTED) {
    tft.setTextSize(3);
    tft.setTextColor(TFT_GREEN);
    drawCenteredText("SUCCESS!", 120, 90);
    
    tft.setTextSize(2);
    tft.setTextColor(TFT_WHITE);
    drawCenteredText(WiFi.localIP().toString(), 120, 140);
  } else {
    tft.setTextSize(3);
    tft.setTextColor(TFT_RED);
    drawCenteredText("FAILED", 120, 90);
    
    tft.setTextSize(1);
    tft.setTextColor(TFT_WHITE);
    drawCenteredText("Check password", 120, 140);
  }
  
  delay(3000);
}

void showError(String msg) {
  tft.fillScreen(TFT_BLACK);
  tft.setTextSize(2);
  tft.setTextColor(TFT_RED);
  drawCenteredText("ERROR", 120, 100);
  tft.setTextColor(TFT_WHITE);
  drawCenteredText(msg, 120, 130);
  delay(2000);
}
