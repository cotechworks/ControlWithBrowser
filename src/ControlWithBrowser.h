#pragma once

#include <Arduino.h>
#include <DNSServer.h>
#include <WebServer.h>
#include <WiFi.h>
#include <WiFiClient.h>

const byte DNS_PORT = 53;
const String html_redirect =
    "<!DOCTYPE html><html>"
    "<head><style>body { font-size: 2vw;}</style></head>"
    "<body>"
    "Click <a href='/'>Here</a> to Root page."
    "</body>"
    "</html>";
const String html_root_default =
    "<!DOCTYPE html><html>"
    "<head><style>body { font-size: 2vw;}</style></head>"
    "<body>"
    "This page is Root.<br>"
    "Click <a href='/redirect'>Here</a> to Redirect page."
    "</body>"
    "</html>";

class ControlWithBrowser {
public:
  ControlWithBrowser(const char *ssid, const char *password);
  ~ControlWithBrowser();

  void begin();
  void handleRoot();
  void handleRedirect();
  void handleNotFound();
  void handleClient();
  WebServer server = WebServer(80);
  DNSServer dnsServer;
  String html_root = html_root_default;

private:
  const char *_ssid;
  const char *_password;
};