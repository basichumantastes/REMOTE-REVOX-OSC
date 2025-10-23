# Revox Tape Machine OSC Interface

This project allows controlling a Revox tape machine via OSC commands received on a NodeMCU ESP8266.

## Configuration

### 1. WiFi Setup
Modify in `include/config.h`:
- `WIFI_SSID`: Your WiFi network name
- `WIFI_PASSWORD`: Your WiFi network password

### 2. Network Configuration
The device is configured with static IP **192.168.0.50** on port **8200**.
Adjust `GATEWAY_ADDRESS` if needed according to your network configuration.

### 3. NodeMCU Pinout
- **D1**: PLAY command
- **D2**: STOP command
- **D3**: FORWARD command
- **D4**: BACKWARD command

Each pin is configured with internal pull-up and goes to ground when activated.

## OSC Commands

Send these OSC messages to address `192.168.0.50:8200`:

- `/play`: Start playback
- `/stop`: Stop playback
- `/forward`: Fast forward
- `/backward`: Fast backward

## Operation

1. Pins are normally HIGH (relays open)
2. When an OSC command is received, the corresponding pin goes LOW for 100ms (pulse)
3. Built-in LED indicates WiFi connection status

## Testing with OSC Tools

### With TouchOSC or similar
Create buttons that send messages to `192.168.0.50:8200`

### With Pure Data
```
[send 192.168.0.50 8200( 
|
[netsend -u -b]
|
[/play(
```

### With Python (example)
```python
from pythonosc import udp_client

client = udp_client.SimpleUDPClient("192.168.0.50", 8200)
client.send_message("/play", [])
```

## Installation

1. Connect the NodeMCU
2. Modify configuration in `include/config.h`
3. Compile and upload with PlatformIO

## Migration to RP2040-ETH

When you receive your Waveshare RP2040-ETH board, you'll just need to adapt:
- Pin mapping
- Network libraries (Ethernet instead of WiFi)
- IP configuration will be similar

The OSC code will remain identical.