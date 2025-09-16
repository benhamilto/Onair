#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <DNSServer.h>
#include <ArduinoJson.h>
#include <Preferences.h>
#include <ESPmDNS.h>
#include "webpage.h"

const int LED_PIN = 32;
const int USB_OFF_PIN = 15;  // Connect to Pololu OFF pin
const int USB_ON_PIN = 33;   // Connect to Pololu ON pin
const char* AP_SSID = "ESP32-Setup";
const char* AP_PASSWORD = "12345678";

WebServer server(80);
DNSServer dnsServer;
Preferences preferences;

bool isConfigMode = true;
unsigned long configTimeout = 300000; // 5 minutes
unsigned long configStartTime = 0;

const unsigned long SECONDS = 1000; // define a second

bool ledState = false;
unsigned long lastOnTime = 0;
unsigned long ledTimeout = 60 * SECONDS;

void turnUSBOn() {
  digitalWrite(USB_ON_PIN, HIGH);   // Send pulse to turn ON
  delay(10);                        // Brief pulse duration
  digitalWrite(USB_ON_PIN, LOW);    // Return to low
  Serial.println("USB switch ON");
}

void turnUSBOff() {
  digitalWrite(USB_OFF_PIN, HIGH);  // Send pulse to turn OFF
  delay(10);                        // Brief pulse duration
  digitalWrite(USB_OFF_PIN, LOW);   // Return to low
  Serial.println("USB switch OFF");
}

void setupAccessPoint() {
  WiFi.mode(WIFI_AP_STA);
  WiFi.softAP(AP_SSID, AP_PASSWORD);
  
  IPAddress IP = WiFi.softAPIP();
  Serial.print("AP IP address: ");
  Serial.println(IP);
  
  dnsServer.start(53, "*", IP);
}

void setupWebServer() {
  server.on("/", [](){
    server.send(200, "text/html", homePage);
  });
  
  server.onNotFound([](){
    server.send(200, "text/html", homePage);
  });
  
  server.on("/scan", [](){
    String json = "{\"networks\":[";
    int n = WiFi.scanNetworks();
    for (int i = 0; i < n; ++i) {
      if (i > 0) json += ",";
      json += "{";
      json += "\"ssid\":\"" + WiFi.SSID(i) + "\",";
      json += "\"rssi\":" + String(WiFi.RSSI(i));
      json += "}";
    }
    json += "]}";
    server.send(200, "application/json", json);
  });
  
  server.on("/connect", HTTP_POST, [](){
    if (server.hasArg("plain")) {
      JsonDocument doc;
      deserializeJson(doc, server.arg("plain"));
      
      String ssid = doc["ssid"];
      String password = doc["password"];
      
      preferences.putString("wifi_ssid", ssid);
      preferences.putString("wifi_pass", password);
      
      WiFi.begin(ssid.c_str(), password.c_str());
      
      unsigned long startTime = millis();
      while (WiFi.status() != WL_CONNECTED && millis() - startTime < 10000) {
        delay(500);
      }
      
      String response;
      if (WiFi.status() == WL_CONNECTED) {
        response = "{\"success\":true,\"ip\":\"" + WiFi.localIP().toString() + "\"}";
        isConfigMode = false;
        
        // Start mDNS service
        if (MDNS.begin("onair")) {
          MDNS.addService("http", "tcp", 80);
          Serial.println("mDNS responder started as onair.local");
        }
      } else {
        response = "{\"success\":false,\"message\":\"Connection timeout\"}";
      }
      
      server.send(200, "application/json", response);
    } else {
      server.send(400, "application/json", "{\"success\":false,\"message\":\"No data received\"}");
    }
  });
  
  server.on("/status", [](){
    String response;
    if (WiFi.status() == WL_CONNECTED) {
      response = "{\"connected\":true,\"ssid\":\"" + WiFi.SSID() + "\",\"ip\":\"" + WiFi.localIP().toString() + "\"}";
    } else {
      response = "{\"connected\":false}";
    }
    server.send(200, "application/json", response);
  });
  
  server.on("/on", [](){
    ledState = true;
    lastOnTime = millis();
    // digitalWrite(LED_PIN, HIGH);
    turnUSBOn();
    server.send(200, "application/json", "{\"led\":\"on\"}");
  });
  
  server.on("/off", [](){
    ledState = false;
    // digitalWrite(LED_PIN, LOW);
    turnUSBOff();
    server.send(200, "application/json", "{\"led\":\"off\"}");
  });
  
  server.begin();
}

void setup() {
  Serial.begin(115200);
  // pinMode(LED_PIN, OUTPUT);
  pinMode(USB_OFF_PIN, OUTPUT);
  pinMode(USB_ON_PIN, OUTPUT);
  
  // Initialize USB switch to OFF state
  turnUSBOff();
  
  preferences.begin("wifi-config", false);
  
  // Try to connect to saved WiFi
  String savedSSID = preferences.getString("wifi_ssid", "");
  String savedPass = preferences.getString("wifi_pass", "");
  
  if (savedSSID.length() > 0) {
    Serial.println("Attempting to connect to saved WiFi: " + savedSSID);
    WiFi.begin(savedSSID.c_str(), savedPass.c_str());
    
    unsigned long startTime = millis();
    while (WiFi.status() != WL_CONNECTED && millis() - startTime < 10000) {
      delay(500);
      Serial.print(".");
    }
    
    if (WiFi.status() == WL_CONNECTED) {
      Serial.println();
      Serial.println("Connected to WiFi!");
      Serial.print("IP address: ");
      Serial.println(WiFi.localIP());
      isConfigMode = false;
      
      // Start mDNS service
      if (MDNS.begin("onair")) {
        MDNS.addService("http", "tcp", 80);
        Serial.println("mDNS responder started as onair.local");
      }
    } else {
      Serial.println();
      Serial.println("Failed to connect to saved WiFi");
    }
  }
  
  if (isConfigMode) {
    Serial.println("Starting configuration mode...");
    setupAccessPoint();
    configStartTime = millis();
  }
  
  setupWebServer();
  Serial.println("Web server started");
}

void loop() {
  server.handleClient();
  
  if (isConfigMode) {
    dnsServer.processNextRequest();
    
    // Exit config mode after timeout
    if (millis() - configStartTime > configTimeout) {
      Serial.println("Config mode timeout, restarting...");
      ESP.restart();
    }
    
    // Blink LED in config mode
    // digitalWrite(LED_PIN, HIGH);
    delay(200);
    turnUSBOn();
    // digitalWrite(LED_PIN, LOW);
    delay(200);
    turnUSBOff();
  } else {
    // Normal operation - handle LED state and auto-off
    if (ledState && millis() - lastOnTime > ledTimeout) {
      ledState = false;
      turnUSBOff();
      Serial.println("LED auto-off after 60 seconds of inactivity");
    }
    
    // Check WiFi connection
    if (WiFi.status() != WL_CONNECTED) {
      Serial.println("WiFi connection lost, restarting...");
      ESP.restart();
    }
    
    delay(1000);
  }
}