#ifndef WEB_SERVER_H
#define WEB_SERVER_H

#include <WiFi.h>
#include <WebServer.h>
#include <LittleFS.h>
#include "config.h"

WebServer server(80);

void handleRoot() {
  if (LittleFS.exists("/index.html")) {
    File file = LittleFS.open("/index.html", "r");
    server.streamFile(file, "text/html");
    file.close();
  } else {
    server.send(404, "text/plain", "File index.html not found in LittleFS");
  }
}

void handleLog() {
  if (LittleFS.exists("/log.csv")) {
    File file = LittleFS.open("/log.csv", "r");
    server.streamFile(file, "text/csv");
    file.close();
  } else {
    server.send(404, "text/plain", "File log.csv not created yet");
  }
}

void initNetworkAndServer() {
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("Connecting to Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected! ip-adress:");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.on("/log.csv", handleLog);
  server.begin();
  Serial.println("HTTP server is started");
}

void handleClient() {
  server.handleClient();
}
#endif
