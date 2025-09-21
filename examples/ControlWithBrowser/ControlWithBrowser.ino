#include <ControlWithBrowser.h>

const char* ssid = "Wi-Fi_Test";
const char* password = "12345678";

ControlWithBrowser wifi(ssid, password);

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, LOW);

  wifi.begin();
}

void loop() {
  
}

void loop1(){
  wifi.handleClient();
}