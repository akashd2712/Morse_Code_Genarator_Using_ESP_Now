# Morse Code Generator Using ESP-NOW

A wireless Morse code communication system using ESP32 microcontrollers with ESP-NOW protocol. This project enables two-way Morse code transmission with OLED display feedback and LED visualization.

## Features

- **Wireless Communication**: Uses ESP-NOW protocol for low-latency, low-power wireless communication between ESP32 devices
- **Morse Code Generation**: Convert text input to Morse code representation
- **OLED Display**: Visual feedback on 128x64 OLED display
- **LED Indicator**: LED blinks to visualize Morse code transmission
- **Push Button Interface**: 5-button control system for input and mode switching
  - **Star (*)**: Morse code dot
  - **Slash (/)**: Morse code dash
  - **Space**: Word separator
  - **Enter**: Send message
  - **Mode**: Toggle between sender/receiver mode

## Hardware Requirements

- 2x ESP32 Development Board
- 2x 128x64 OLED Display (I2C)
- 2x Push Button Switch (x5 buttons per device)
- Jumper wires and breadboard
- USB cable for programming

## Pinout

### Button Pins
- GPIO 27: BTN_STAR (.)
- GPIO 26: BTN_MODE
- GPIO 14: BTN_SLASH (-)
- GPIO 12/13: BTN_SPACE and BTN_ENTER (varies between devices)

### Other Pins
- GPIO 2: LED_PIN (Onboard LED)
- I2C: GPIO 21 (SDA), GPIO 22 (SCL)

## Installation

### Dependencies

- Arduino IDE or PlatformIO
- Required Libraries:
  - `esp_now.h` (built-in)
  - `WiFi.h` (built-in)
  - `Wire.h` (built-in)
  - `Adafruit_GFX.h`
  - `Adafruit_SSD1306.h`

### Setup Steps

1. Install the required Adafruit libraries via Arduino Library Manager
2. Update the peer MAC address in the code (`peerAddress[]`) to match your target ESP32
3. Upload `Morse_Code_01.ino` to the first ESP32
4. Upload `Morse_Code_02.ino` to the second ESP32

## Usage

1. Power both ESP32 devices
2. Each device will display its MAC address and mode on startup
3. Use the push buttons to input Morse code
4. Press Enter to send the message
5. The received message will display on the other device
6. Press Mode button to toggle between sender and receiver mode

## Project Structure

```
Morse_Code_Generator_Using_ESP_Now/
├── Morse_Code_Generator/
│   ├── Morse_Code_01/
│   │   └── Morse_Code_01.ino
│   └── Morse_Code_02/
│       └── Morse_Code_02.ino
└── README.md
```

## Morse Code Reference

- **Dot**: Press Star (*)
- **Dash**: Press Slash (/)
- **Space between letters**: Automatic
- **Space between words**: Press Space

## Troubleshooting

- **No communication**: Verify peer MAC addresses match on both devices
- **Display not showing**: Check I2C connections and verify OLED address (usually 0x3C)
- **Buttons not responding**: Check GPIO pin assignments and button wiring
- **LED not blinking**: Verify GPIO 2 is not being used for other purposes

## License

Open source project. Feel free to modify and distribute.

## Author

Created for wireless Morse code communication demonstration.
