#ifndef SYSTEM_FS_H
#define SYSTEM_FS_H

#include <LittleFS.h>
void createDefaultHtml() {
    const char* PAGE_HTML = R"=====(
<!DOCTYPE html>
<html lang="uk">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Lab №3</title>
    <style>
        body { font-family: sans-serif; text-align: center; margin-top: 50px; background: #000000; }
        .container { background: black; padding: 20px; border-radius: 8px; display: inline-block; box-shadow: 0 0 10px rgba(0,0,0,0.1); }
        h1 { color: #bb5353; }
        p { color: #ffffff; }
        .btn { display: inline-block; margin-top: 20px; padding: 10px 20px; background: #9c0707; color: rgb(0, 0, 0); text-decoration: none; border-radius: 5px; }
        .btn:hover { background: #4e0300; }

        .terminal {
            background: #1e1e1e;
            border-radius: 6px;
            border: 1px solid #094d15;
            padding: 15px;
            text-align: left;
            height: 250px;
            overflow-y: auto;
            font-family: monospace;
            color: #4af626;
            font-size: 15px;
            border: 1px solid #333;
            margin-top: 10px;
        }
        .log-entry { margin: 4px 0; }
    </style>
</head>
<body>
    <div class="container">
        <h1>Web-Lab-3-MC ESP32</h1>
        <p>The microcontroller successfully reads data from the BMP180 and stores it in LittleFS.</p>
        <a class="btn" href="/log.csv">Look log.csv file</a>

        <div class="terminal" id="logTerminal">
            <div class="log-entry">Loading logs...</div>
        </div>
    </div>

    <script>
        async function updateLogs() {
            try {
                const response = await fetch('/log.csv');
                if (!response.ok) {
                    return;
                }
                
                const text = await response.text();
                const lines = text.trim().split('\n');
                
                const terminal = document.getElementById('logTerminal');
                terminal.innerHTML = '';
                
                for (let i = 1; i < lines.length; i++) {
                    if (lines[i].trim() !== '') {
                        const parts = lines[i].split(',');
                        const timeMs = parts[0];
                        const temp = parts[1];
                        const press = parts[2];
                        
                        const div = document.createElement('div');
                        div.className = 'log-entry';
                        div.textContent = `[${timeMs} ms] Temp: ${temp}°C  Press: ${press} Pa`;
                        terminal.appendChild(div);
                    }
                }
                
                terminal.scrollTop = terminal.scrollHeight;
                
            } catch (error) {
                console.error('Помилка завантаження логів:', error);
            }
        }

        setInterval(updateLogs, 5000);
        updateLogs();
    </script>
</body>
</html> 
)=====";

    File file = LittleFS.open("/index.html", FILE_WRITE);
    if (file) {
        file.print(PAGE_HTML);
        file.close();
    }
}

void initFS() {

  if (!LittleFS.begin(true, "/littlefs", 10, "vfs")) {
    Serial.println("LittleFS mount error!");
    return;
  }
  Serial.println("LittleFS mount success.");

  if (!LittleFS.exists("/index.html")) {
        createDefaultHtml();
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
