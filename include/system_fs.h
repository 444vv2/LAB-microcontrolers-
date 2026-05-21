#ifndef SYSTEM_FS_H
#define SYSTEM_FS_H

#include <LittleFS.h>
#include "web_page.h"

void initFS() {

  if (!LittleFS.begin(true, "/littlefs", 10, "vfs")) {
    Serial.println("LittleFS mount error!");
    return;
  }
  Serial.println("LittleFS mount success.");

  if (!LittleFS.exists("/index.html")) {
    File file = LittleFS.open("/index.html", FILE_WRITE);
    if (file) {
      file.print(PAGE_HTML);
      file.close();
      Serial.println("Created new file /index.html");
    }
  }

  if (!LittleFS.exists("/log.csv")) {
    File file = LittleFS.open("/log.csv", FILE_WRITE);
    if (file) {
      file.print("Time(ms)  ,Temperature(C)  ,Pressure(Pa)\n");
      file.close();
      Serial.println("Created new file /log.csv");
    }
  }
}

void logData(float temp, int32_t pressure) {
  File file = LittleFS.open("/log.csv", FILE_APPEND);
  if (file) {
    file.print(millis());
    file.print(",");
    file.print(temp);
    file.print(",");
    file.print(pressure);
    file.print("\n");
    file.close();
    Serial.println("New data written in /log.csv");
  } else {
    Serial.println("Open error /log.csv for writing");
  }
}
#endif
