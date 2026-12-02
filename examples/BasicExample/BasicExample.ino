/*
 * OnScreenKeyboard Basic Example
 * 
 * This example demonstrates basic usage of the OnScreenKeyboard library
 * 
 * Hardware required:
 * - ESP32 or Arduino board
 * - Adafruit ILI9341 TFT display
 * - 3 buttons (UP, DOWN, OK)
 * 
 * Connections:
 * - Button UP: GPIO 32 (with pull-up)
 * - Button DOWN: GPIO 33 (with pull-up)
 * - Button OK: GPIO 13 (with pull-up)
 * 
 * Author: NOXUSTIC
 */

#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>
#include <OnScreenKeyboard.h>

#define TFT_CS 5
#define TFT_DC 2
#define TFT_RST 4

Adafruit_ILI9341 tft = Adafruit_ILI9341(TFT_CS, TFT_DC, TFT_RST);
OnScreenKeyboard keyboard(&tft);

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
  
  // Initialize keyboard
  keyboard.begin(BTN_UP, BTN_DOWN, BTN_OK);
  
  Serial.println("OnScreenKeyboard Example Ready!");
}

void loop() {
  // Get user input with title
  String userInput = keyboard.getInput("Enter Name:", "");
  
  // Display result
  tft.fillScreen(TFT_BLACK);
  tft.setTextSize(2);
  tft.setTextColor(TFT_WHITE);
  tft.setCursor(40, 80);
  tft.print("You entered:");
  tft.setTextColor(TFT_CYAN);
  tft.setCursor(70, 110);
  tft.print(userInput);
  
  // Print to serial
  Serial.print("User entered: ");
  Serial.println(userInput);
  
  // Wait before showing keyboard again
  delay(3000);
}
