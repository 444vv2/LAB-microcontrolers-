#ifndef SYSTEM_FS_H
#define SYSTEM_FS_H

#include <LittleFS.h>

void initFS() {
  const char *partitionLabel = "vfs";
  if (!LittleFS.begin(true, "/littlefs", 10, partitionLabel)) {
    Serial.println("LittleFS mount error!");
    return;
  }
  Serial.println("LittleFS mount success.");
  
  if (!LittleFS.exists("/index.html")) {
    File file = LittleFS.open("/index.html", FILE_WRITE);
    if (file) {
      file.print("<!DOCTYPE html>\n<html lang=\"uk\">\n<head>\n<meta charset=\"UTF-8\">\n<meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0\">\n<title>Lab №3</title>\n<style>\nbody { font-family: sans-serif; text-align: center; margin-top: 50px; background: #000000; }\n.container { background: black; padding: 20px; border-radius: 8px; display: inline-block; box-shadow: 0 0 10px rgba(0,0,0,0.1); }\nh1 { color: #bb5353; }\n.btn { display: inline-block; margin-top: 20px; padding: 10px 20px; background: #9c0707; color: rgb(0, 0, 0); text-decoration: none; border-radius: 5px; }\n.btn:hover { background: #4e0300; }\n</style>\n</head>\n<body>\n<div class=\"container\">\n<h1>Web-Lab-3-MC ESP32</h1>\n<p>The microcontroller successfully reads data from the BMP180 and stores it in LittleFS.</p>\n<a class=\"btn\" href=\"/log.csv\">Look log.csv file</a>\n</div>\n</body>\n</html>\n");
      file.close();
      Serial.println("Created new file /index.html dynamically");
    }
  }

  if (!LittleFS.exists("/log.csv")) {
    File file = LittleFS.open("/log.csv", FILE_WRITE);
    if (file) {
      file.print("Time(ms),Temperature(C),Pressure(Pa)\n");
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
