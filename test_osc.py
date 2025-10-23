#!/usr/bin/env python3
"""
Test script for Revox OSC interface
Allows testing commands from a computer
"""

from pythonosc import udp_client
import time
import argparse

def main():
    parser = argparse.ArgumentParser(description="Revox OSC Test")
    parser.add_argument("--ip", default="192.168.0.50", 
                       help="NodeMCU IP address (default: 192.168.0.50)")
    parser.add_argument("--port", type=int, default=8200,
                       help="OSC port (default: 8200)")
    parser.add_argument("--command", choices=['play', 'stop', 'forward', 'backward'],
                       help="Command to send")
    
    args = parser.parse_args()
    
    # Create OSC client
    client = udp_client.SimpleUDPClient(args.ip, args.port)
    
    if args.command:
        # Send specific command
        command_map = {
            'play': '/play',
            'stop': '/stop', 
            'forward': '/forward',
            'backward': '/backward'
        }
        
        osc_msg = command_map[args.command]
        print(f"Sending command: {osc_msg} to {args.ip}:{args.port}")
        client.send_message(osc_msg, [])
        
    else:
        # Interactive mode
        print(f"OSC client connected to {args.ip}:{args.port}")
        print("Available commands:")
        print("  p - play")
        print("  s - stop") 
        print("  f - forward")
        print("  b - backward")
        print("  q - quit")
        print("  t - automatic test")
        
        while True:
            try:
                cmd = input("\nCommand > ").lower().strip()
                
                if cmd == 'q':
                    break
                elif cmd == 'p':
                    print("Sending: /play")
                    client.send_message("/play", [])
                elif cmd == 's':
                    print("Sending: /stop")
                    client.send_message("/stop", [])
                elif cmd == 'f':
                    print("Sending: /forward")
                    client.send_message("/forward", [])
                elif cmd == 'b':
                    print("Sending: /backward")
                    client.send_message("/backward", [])
                elif cmd == 't':
                    print("Automatic test of all commands...")
                    commands = ["/play", "/stop", "/forward", "/backward"]
                    for osc_cmd in commands:
                        print(f"Testing: {osc_cmd}")
                        client.send_message(osc_cmd, [])
                        time.sleep(1)
                    print("Test completed")
                else:
                    print("Unknown command")
                    
            except KeyboardInterrupt:
                print("\nGoodbye!")
                break
            except Exception as e:
                print(f"Error: {e}")

if __name__ == "__main__":
    main()