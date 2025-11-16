#include <ESP8266WiFi.h>
#include <ESP8266httpUpdate.h>
#include <ESP8266HTTPClient.h>


const char* ssid = "Airbox-C398";
const char* password = "10261250";

const char* firmwareURL = "http://192.168.1.120:8000/sketch_may19b_copy_20251116143217.ino.ino.bin";

WiFiClient client;  // Normal client for HTTP

void setup() {
  Serial.begin(115200);
  delay(100);

  WiFi.begin(ssid, password);
  Serial.print("Connecting to Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected!");
}

void loop() {
  checkForUpdate();
  delay(60000);
}

void checkForUpdate() {
  Serial.println("Checking for firmware update...");
  
  t_httpUpdate_return ret = ESPhttpUpdate.update(client, firmwareURL);

  switch(ret) {
    case HTTP_UPDATE_FAILED:
      Serial.printf("Update failed. Error (%d): %s\n", 
                    ESPhttpUpdate.getLastError(),
                    ESPhttpUpdate.getLastErrorString().c_str());
      break;

    case HTTP_UPDATE_NO_UPDATES:
      Serial.println("No update available.");
      break;

    case HTTP_UPDATE_OK:
      Serial.println("Update successful! Device will restart automatically.");
      break;
  }
}
