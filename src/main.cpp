#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <ArduinoOSCWiFi.h>
#include "config.h"

// WiFi configuration
const char* ssid = WIFI_SSID;
const char* password = WIFI_PASSWORD;

// Static IP configuration
IPAddress local_IP;
IPAddress gateway;
IPAddress subnet(255, 255, 255, 0);
IPAddress primaryDNS(8, 8, 8, 8);
IPAddress secondaryDNS(8, 8, 4, 4);

// Built-in LED for status indication
const int PIN_LED = LED_BUILTIN;

// Variables for relay pulse management
unsigned long pulseStartTime[4] = {0, 0, 0, 0};
bool pulsing[4] = {false, false, false, false};

// Function declarations
void handlePlay(const OscMessage& m);
void handleStop(const OscMessage& m);
void handleForward(const OscMessage& m);
void handleBackward(const OscMessage& m);
void triggerRelay(int relayIndex, int pin);
void managePulses();

void setup() {
  Serial.begin(115200);
  Serial.println("Starting Revox OSC interface...");
  
  // Convert IP addresses from strings
  local_IP.fromString(FIXED_IP_ADDRESS);
  gateway.fromString(GATEWAY_ADDRESS);
  
  // Configure pins as OUTPUT with pull-up (HIGH state by default)
  pinMode(PIN_PLAY, OUTPUT);
  pinMode(PIN_STOP, OUTPUT);
  pinMode(PIN_FORWARD, OUTPUT);
  pinMode(PIN_BACKWARD, OUTPUT);
  pinMode(PIN_LED, OUTPUT);
  
  // Initial state: all pins HIGH (relays open)
  digitalWrite(PIN_PLAY, HIGH);
  digitalWrite(PIN_STOP, HIGH);
  digitalWrite(PIN_FORWARD, HIGH);
  digitalWrite(PIN_BACKWARD, HIGH);
  digitalWrite(PIN_LED, HIGH); // LED off
  
  // Static IP configuration
  if (!WiFi.config(local_IP, gateway, subnet, primaryDNS, secondaryDNS)) {
    Serial.println("Static IP configuration failed");
  }
  
  // WiFi connection
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  
  Serial.println();
  Serial.println("WiFi connected!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
  Serial.print("OSC Port: ");
  Serial.println(OSC_PORT);
  
  // OSC callback configuration
  OscWiFi.subscribe(OSC_PORT, OSC_PLAY_MSG, handlePlay);
  OscWiFi.subscribe(OSC_PORT, OSC_STOP_MSG, handleStop);
  OscWiFi.subscribe(OSC_PORT, OSC_FORWARD_MSG, handleForward);
  OscWiFi.subscribe(OSC_PORT, OSC_BACKWARD_MSG, handleBackward);
  
  Serial.println("OSC server started and callbacks configured");
  
  // LED on to indicate system ready
  digitalWrite(PIN_LED, LOW);
}

void loop() {
  // Process OSC messages
  OscWiFi.update();
  
  // Manage relay pulses
  managePulses();
  
  // Check WiFi connection
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi disconnected, attempting reconnection...");
    WiFi.reconnect();
    digitalWrite(PIN_LED, HIGH); // LED off if no WiFi
  } else {
    digitalWrite(PIN_LED, LOW);  // LED on if WiFi OK
  }
}

// OSC command handlers
void handlePlay(const OscMessage& m) {
  Serial.println("PLAY command received");
  triggerRelay(0, PIN_PLAY);
}

void handleStop(const OscMessage& m) {
  Serial.println("STOP command received");
  triggerRelay(1, PIN_STOP);
}

void handleForward(const OscMessage& m) {
  Serial.println("FORWARD command received");
  triggerRelay(2, PIN_FORWARD);
}

void handleBackward(const OscMessage& m) {
  Serial.println("BACKWARD command received");
  triggerRelay(3, PIN_BACKWARD);
}

// Function to trigger relay with pulse
void triggerRelay(int relayIndex, int pin) {
  if (!pulsing[relayIndex]) {
    digitalWrite(pin, LOW);  // Activate relay (ground connection)
    pulsing[relayIndex] = true;
    pulseStartTime[relayIndex] = millis();
    Serial.print("Relay ");
    Serial.print(relayIndex);
    Serial.println(" activated");
  }
}

// Relay pulse management
void managePulses() {
  unsigned long currentTime = millis();
  
  for (int i = 0; i < 4; i++) {
    if (pulsing[i] && (currentTime - pulseStartTime[i] >= PULSE_DURATION)) {
      // End pulse, set pin back to HIGH
      int pin;
      switch (i) {
        case 0: pin = PIN_PLAY; break;
        case 1: pin = PIN_STOP; break;
        case 2: pin = PIN_FORWARD; break;
        case 3: pin = PIN_BACKWARD; break;
      }
      digitalWrite(pin, HIGH);
      pulsing[i] = false;
      Serial.print("Relay ");
      Serial.print(i);
      Serial.println(" deactivated");
    }
  }
}