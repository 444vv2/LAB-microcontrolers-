#ifndef HARDWARE_H
#define HARDWARE_H

#include <Wire.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_BMP085.h>
#include "config.h"

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
Adafruit_BMP085 bmp;

void initHardware() {
  Wire.setPins(SDA_PIN, SCL_PIN);
  Wire.begin();
  
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("SSD1306 Error");
  }
  display.clearDisplay();
  display.setTextColor(WHITE);
  display.setTextSize(1);

  if (!bmp.begin()) {
    Serial.println("BMP180 not found! Check the connection.");
    display.setCursor(0,0);
    display.println("BMP180 Error!");
    display.display();
  }
}

void updateDisplay(float temp, int pressure) {
  display.clearDisplay();
  display.setCursor(0, 0);
  display.println("Lab 3 - ESP32");
  display.println("----------------");
  
  display.print("Temp: ");
  display.print(temp);
  display.println(" C");
  
  display.print("Press: ");
  display.print(pressure);
  display.println(" Pa");
  
  display.display();
}
#endif
