#include "config.h"
#include "hardware.h"
#include "system_fs.h"
#include "web_server.h"

unsigned long lastLogTime = 0;

void setup() {
  Serial.begin(115200);
  delay(1000);
  
  initHardware();
  initFS();
  initNetworkAndServer();
}

void loop() {
  handleClient(); 

  unsigned long currentMillis = millis();
  
  if (currentMillis - lastLogTime >= LOG_INTERVAL) {
    lastLogTime = currentMillis;
    
    float temp = bmp.readTemperature();
    int32_t pressure = bmp.readPressure();
    
    updateDisplay(temp, pressure);
    logData(temp, pressure);
  }
}