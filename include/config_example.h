/*
 * WiFi Configuration Example for Revox OSC Interface
 * 
 * INSTRUCTIONS:
 * 1. Copy this file to include/config.h
 * 2. Modify WIFI_SSID and WIFI_PASSWORD values for your network
 * 3. Adjust GATEWAY_ADDRESS if needed (usually 192.168.0.1 or 192.168.1.1)
 * 4. Recompile and upload the project
 */

#ifndef CONFIG_H
#define CONFIG_H

// WiFi Configuration - MUST MODIFY THESE VALUES!
#define WIFI_SSID "YourWiFiNetworkName"        // Replace with your WiFi network name
#define WIFI_PASSWORD "YourWiFiPassword"       // Replace with your WiFi password

// Static IP Configuration - NodeMCU will have this address
#define FIXED_IP_ADDRESS "192.168.0.50"       // NodeMCU static IP
#define GATEWAY_ADDRESS "192.168.0.1"         // Usually 192.168.0.1 or 192.168.1.1
#define SUBNET_MASK "255.255.255.0"           // Standard subnet mask

// OSC Port - NodeMCU will listen on this port
#define OSC_PORT 8200

// NodeMCU Control Pins (corresponding GPIO)
// These pins connect to relays to control the Revox
#define PIN_PLAY D1      // GPIO5 - PLAY command
#define PIN_STOP D2      // GPIO4 - STOP command
#define PIN_FORWARD D3   // GPIO0 - FORWARD command
#define PIN_BACKWARD D4  // GPIO2 - BACKWARD command

// Relay pulse duration (in milliseconds)
// Time the pin stays grounded when a command is received
#define PULSE_DURATION 100

// Supported OSC Messages
// These messages trigger the corresponding actions
#define OSC_PLAY_MSG "/play"
#define OSC_STOP_MSG "/stop"
#define OSC_FORWARD_MSG "/forward"
#define OSC_BACKWARD_MSG "/backward"

/*
 * OSC USAGE EXAMPLE:
 * 
 * From TouchOSC, Pure Data, Max/MSP, or any OSC client:
 * - Send to IP: 192.168.0.50, Port: 8200
 * - Messages: /play, /stop, /forward, /backward
 * 
 * Test with Python (after installing python-osc):
 * from pythonosc import udp_client
 * client = udp_client.SimpleUDPClient("192.168.0.50", 8200)
 * client.send_message("/play", [])
 */

#endif