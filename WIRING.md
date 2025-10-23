# NodeMCU Wiring Diagram - Revox OSC Interface

## NodeMCU Pinout

```
NodeMCU      GPIO    Function        Relay Connection
-------      ----    --------        ----------------
D1           GPIO5   PLAY            → Relay 1 (control)
D2           GPIO4   STOP            → Relay 2 (control) 
D3           GPIO0   FORWARD         → Relay 3 (control)
D4           GPIO2   BACKWARD        → Relay 4 (control)

3V3          -       Power           → VCC relay (if 3.3V)
GND          -       Ground          → GND relay + common ground
VIN          -       5V (if USB)     → VCC relay (if 5V)
```

## Typical Relay Connections

### Option 1: Active LOW Relay (recommended)
```
NodeMCU D1 → IN1 (relay module)
NodeMCU GND → GND (relay module)  
NodeMCU 3V3 → VCC (relay module)

Relay output:
COM → Revox ground
NO  → Revox command signal (play, stop, etc.)
```

### Option 2: Transistors + discrete relays
```
NodeMCU D1 → 1kΩ resistor → NPN base (2N2222, BC547...)
NPN emitter → GND
NPN collector → Relay coil (to GND)
+12V → Relay coil → NPN collector
Flyback diode (1N4007) in parallel with coil

Relay contacts:
→ Connected between ground and Revox signal
```

## Typical Revox Signals
Revox tape machines generally use:
- Ground-activated commands
- Voltages: 5V, 12V or 24V depending on model
- Impedance: few kΩ with internal pull-up

## Default State
- All NodeMCU pins are HIGH (3.3V)
- Relays are open (no connection)
- On OSC command: pin goes LOW for 100ms

## Status LED
- NodeMCU built-in LED blinking = no WiFi
- NodeMCU built-in LED steady on = WiFi connected, OSC ready

## Power Supply
- USB: 5V to NodeMCU
- External: 3.3V to 3V3 or 5-12V to VIN
- Consumption: ~100mA NodeMCU + relays

## Testing without Revox
Connect LEDs + resistors (220Ω) instead of relays:
- LED anode → +3V3
- LED cathode → NodeMCU pin (D1, D2, D3, D4)
- LED briefly lights up during OSC commands