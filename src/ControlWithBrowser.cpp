#include <ControlWithBrowser.h>

ControlWithBrowser::ControlWithBrowser(const char *ssid, const char *password) {
  _ssid = ssid;
  _password = password;
}

ControlWithBrowser::~ControlWithBrowser() {}

void ControlWithBrowser::begin() {
  IPAddress ipAdr = IPAddress(192, 168, 46, 1);
  IPAddress ipSubnet = IPAddress(255, 255, 255, 0);

  WiFi.mode(WIFI_AP);
  WiFi.softAPConfig(ipAdr, ipAdr, ipSubnet);
  WiFi.softAP(_ssid, _password);
  dnsServer.start(DNS_PORT, "*", WiFi.softAPIP());

  pinMode(LED_BUILTIN, OUTPUT);
  while (WiFi.status() != WL_CONNECTED) {
    digitalWrite(LED_BUILTIN, 1 - digitalRead(LED_BUILTIN));
    delay(100);
  }
  digitalWrite(LED_BUILTIN, HIGH);

  server.on("/", std::bind(&ControlWithBrowser::handleRoot, this));
  server.on("/redirect", std::bind(&ControlWithBrowser::handleRedirect, this));
  server.onNotFound(std::bind(&ControlWithBrowser::handleNotFound, this));
  server.begin();
}

void ControlWithBrowser::handleRoot() {
  server.sendHeader("Cache-Control", "no-cache, no-store, must-revalidate");
  server.sendHeader("Pragma", "no-cache");
  server.sendHeader("Expires", "-1");
  server.send(200, "text/html", html_root);
}

void ControlWithBrowser::handleRedirect() {
  server.sendHeader("Cache-Control", "no-cache, no-store, must-revalidate");
  server.sendHeader("Pragma", "no-cache");
  server.sendHeader("Expires", "-1");
  server.send(200, "text/html", html_redirect);
}

void ControlWithBrowser::handleNotFound() {
  String redirectPage = "http://" + WiFi.localIP().toString() + "/redirect";
  server.sendHeader("Location", redirectPage);
  server.sendHeader("Cache-Control", "no-cache, no-store, must-revalidate");
  server.sendHeader("Pragma", "no-cache");
  server.sendHeader("Expires", "-1");
  server.send(302, "text/plain", "");
  Serial.println("A client access to NotFound Page.");
}

void ControlWithBrowser::handleClient() {
  dnsServer.processNextRequest();
  server.handleClient();
}