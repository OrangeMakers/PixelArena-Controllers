# ESP32 D1 Mini BLE Keyboard Game Controller

This PlatformIO project turns ESP32 D1 Mini modules into BLE HID keyboards for game control. You can use up to 3 controllers simultaneously for multiplayer gaming.

## Features

- **🎯 Automatic Role Detection**: Same firmware for all controllers - role detected at boot!
- **BLE HID Keyboard Emulation**: Works with any device that supports Bluetooth keyboards
- **Multiple Controllers**: Support for up to 3 independent controllers (2 players + 1 game master)
- **Low Latency**: Optimized for gaming with minimal input delay
- **Easy Setup**: No need to recompile - just press button during boot
- **5 Buttons per Controller**: D-pad (up/down/left/right) + 1 Action button
- **Simple Design**: Minimal button layout, easy to wire and use

## Hardware Requirements

- ESP32 D1 Mini (3 units for 3-player setup)
- Push buttons (5 per controller)
- 10kΩ resistors (optional, ESP32 has internal pull-ups)
- Breadboard and wires
- USB cable for programming

## Pin Configuration

Each ESP32 D1 Mini uses 5 GPIO pins total:

### Physical Layout

**Left Side (D-Pad) - 4 consecutive pins:**
| Button | GPIO Pin | Physical Position |
|--------|----------|-------------------|
| UP (W)    | GPIO 26  | Top               |
| LEFT (A)  | GPIO 18  | Second            |
| DOWN (S)  | GPIO 19  | Third             |
| RIGHT (D) | GPIO 23  | Fourth            |

**Action Button:**
| Button | GPIO Pin | Physical Position |
|--------|----------|-------------------|
| ACTION | GPIO 5   | Right side (fourth pin from top) |

**Note**: Connect buttons between GPIO pin and GND (internal pull-up resistors are used).

## Key Mappings Overview - All 3 Controllers

**All controllers use the SAME firmware!** Role is auto-detected at boot.

### Complete Pin and Key Assignment Table

| Function | GPIO Pin | Device 1 Key | Device 2 Key | Device 3 Key |
|----------|----------|--------------|--------------|-------------|
| **LEFT SIDE (D-Pad)** | | | | |
| UP       | GPIO 26  | W            | T            | J           |
| LEFT     | GPIO 18  | A            | F            | I           |
| DOWN     | GPIO 19  | S            | G            | K           |
| RIGHT    | GPIO 23  | D            | H            | L           |
| **ACTION BUTTON** | | | | |
| ACTION   | GPIO 5   | 1            | 2            | 3           |

### Device Names (BLE)
- **Device 1**: "ESP32 Game Pad 1" - WASD Layout (Player 1)
- **Device 2**: "ESP32 Game Pad 2" - TFGH Layout (Player 2)
- **Device 3**: "ESP32 Game Pad 3" - IJKL Layout (Player 3)

### Key Mapping Details

**Device 1 (WASD Layout - Player 1)**
- D-Pad: W/A/S/D
- Action: 1

**Device 2 (TFGH Layout - Player 2)**
- D-Pad: T/F/G/H
- Action: 2

**Device 3 (IJKL Layout - Player 3)**
- D-Pad: I/J/K/L
- Action: 3

## Setup Instructions

### 1. Upload Firmware (Same for All Controllers!)

**The same firmware works for all controllers!** No need to edit any files.

Upload to all your ESP32 modules:

```bash
# Open project in PlatformIO
pio run

# Upload to ESP32
pio run --target upload

# Monitor serial output
pio device monitor
```

### 2. Set Controller Role at Boot

**Each ESP32 detects its role automatically based on button press during boot:**

1. **For Player 1**: Press and hold **LEFT button** (GPIO18) while powering on
2. **For Player 2**: Press and hold **RIGHT button** (GPIO23) while powering on  
3. **For Game Master**: Power on **without pressing any button**

Watch the serial monitor to confirm detected role:
```
=== ESP32 BLE Game Controller Boot ===
Detecting controller role...
>>> PLAYER 1 DETECTED (WASD + 1)
Device ID: 1
BLE Name: ESP32 Game Pad 1
```

### 3. Connect to Your Device

1. Power on the ESP32
2. On your computer/console, open Bluetooth settings
3. Look for "ESP32 Game Pad 1", "ESP32 Game Pad 2", or "ESP32 Game Pad 3"
4. Pair the device (no PIN required)
5. The controller is ready to use!

### 4. Test the Controller

Open a text editor and press the buttons - you should see the corresponding characters appear.

## Customization

### Changing Key Mappings

Edit `include/config.h` and modify the `KEY_*` definitions for each device:

```cpp
#define KEY_UP    'w'  // Change to any character
#define KEY_DOWN  's'
// etc...
```

### Adding More Buttons

1. Define new GPIO pins in `config.h`:
   ```cpp
   #define BUTTON_X GPIO_NUM_4
   ```

2. Add key mapping:
   ```cpp
   #define KEY_X 'x'
   ```

3. Add button to array in `main.cpp`:
   ```cpp
   Button buttons[] = {
       // ... existing buttons ...
       {BUTTON_X, KEY_X, HIGH, 0}
   };
   ```

### Adjusting Debounce Delay

In `config.h`, modify:
```cpp
#define DEBOUNCE_DELAY 50  // milliseconds
```

## Wiring Diagram

### Left Side (D-Pad) - 4 Consecutive Pins
```
     ESP32 D1 Mini (Left Side)
     
GPIO26 ---[Button UP]--- GND
GPIO18 ---[Button LEFT]--- GND
GPIO19 ---[Button DOWN]--- GND
GPIO23 ---[Button RIGHT]--- GND
```

### Action Button
```
     ESP32 D1 Mini (Right Side)
     
GPIO5  ---[Button ACTION]--- GND
```

**Advantage**: Simple 5-button layout with D-pad on 4 consecutive pins!

## Troubleshooting

### Controller Not Appearing in Bluetooth

- Check serial monitor for "Waiting for BLE connection..."
- Ensure ESP32 is powered properly
- Try restarting the ESP32
- Check if device name is unique

### Buttons Not Responding

- Verify wiring connections
- Check serial monitor for button press messages
- Ensure controller is connected (paired)
- Test with a text editor to verify key output

### Multiple Key Presses Detected

- Increase `DEBOUNCE_DELAY` value
- Check for loose wire connections
- Verify button quality

### Compilation Errors

- Ensure ESP32-BLE-Keyboard library is installed
- Check PlatformIO platform version
- Verify `platformio.ini` configuration

## Library Dependencies

This project uses:
- **ESP32-BLE-Keyboard**: BLE HID keyboard implementation
  - GitHub: https://github.com/T-vK/ESP32-BLE-Keyboard

Libraries are automatically installed by PlatformIO.

## Technical Details

- **Platform**: ESP32 (Espressif32)
- **Framework**: Arduino
- **BLE Profile**: HID (Human Interface Device)
- **Battery Support**: Can be powered via USB or battery (3.3V-5V)
- **Range**: ~10 meters (typical BLE range)

## Future Enhancements

- [ ] Analog joystick support (ADC input)
- [ ] Battery level reporting
- [ ] Custom HID gamepad profile
- [ ] Configuration via web interface
- [ ] Multiple button combinations (macros)
- [ ] LED status indicators

## License

This project is provided as-is for educational and personal use.

## Support

For issues or questions:
- Check serial monitor output for debugging
- Verify hardware connections
- Review ESP32-BLE-Keyboard library documentation

## Credits

Built using the ESP32-BLE-Keyboard library by T-vK.
