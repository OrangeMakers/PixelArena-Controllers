# ESP32 D1 Mini BLE Keyboard Game Controller

This PlatformIO project turns ESP32 D1 Mini modules into BLE HID keyboards for game control. You can use up to 3 controllers simultaneously for multiplayer gaming.

## Features

- **🎯 Multiple Controller Support**: Up to 3 independent controllers (2 players + 1 game master)
- **BLE HID Keyboard Emulation**: Works with any device that supports Bluetooth keyboards
- **Low Latency**: Optimized for gaming with minimal input delay
- **5 Buttons per Controller**: D-pad (up/down/left/right) + 1 Action button
- **Simple Design**: Minimal button layout, easy to wire and use
- **🔋 Battery Friendly**: Deep sleep after 10 minutes idle (~10µA vs ~100mA active)
- **Quick Wake**: Press LEFT button to wake from sleep instantly
- **Persistent Pairing**: BLE pairing survives sleep/wake cycles - no re-pairing needed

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
| Button | GPIO Pin | Physical Position | Notes |
|--------|----------|-------------------|-------|
| LEFT   | GPIO 26  | First (Top)       | ⚡ RTC GPIO - wakes from deep sleep |
| UP     | GPIO 18  | Second            |       |
| DOWN   | GPIO 19  | Third             |       |
| RIGHT  | GPIO 23  | Fourth            |       |

**Action Button:**
| Button | GPIO Pin | Physical Position |
|--------|----------|-------------------|
| ACTION | GPIO 5   | Right side        |

**Important Notes:**
- Connect buttons between GPIO pin and GND (internal pull-up resistors are used)
- **Only GPIO26 (LEFT button) can wake device from deep sleep** (RTC GPIO limitation)
- Controller enters deep sleep after 10 minutes of inactivity to save battery

## Key Mappings Overview - All 3 Controllers

Controller role is selected at compile time in `include/config.h`.

### Complete Pin and Key Assignment Table

| Function | GPIO Pin | Device 1 Key | Device 2 Key | Device 3 Key |
|----------|----------|--------------|--------------|-------------|
| **LEFT SIDE (D-Pad)** | | | | |
| LEFT     | GPIO 26  | A            | F            | J           |
| UP       | GPIO 18  | W            | T            | I           |
| DOWN     | GPIO 19  | S            | G            | K           |
| RIGHT    | GPIO 23  | D            | H            | L           |
| **ACTION BUTTON** | | | | |
| ACTION   | GPIO 5   | 1            | 2            | 3           |

### Device Names (BLE)
- **Device 1**: "PixelArena-P1-XX" - Player 1
- **Device 2**: "PixelArena-P2-XX" - Player 2
- **Device 3 (default)**: "PixelArena-Ms-XX" - Game Master

`XX` is an automatic 2-hex suffix derived from the ESP32 chip ID. This makes BLE names less predictable while staying inside the 15-character BLE name limit.

### Key Mapping Details

**Device 1 (Player 1)**
- D-Pad: A (left), W (up), S (down), D (right)
- Action: 1

**Device 2 (Player 2)**
- D-Pad: F (left), T (up), G (down), H (right)
- Action: 2

**Device 3 (Game Master - default)**
- D-Pad: J (left), I (up), K (down), L (right)
- Action: 3

## Setup Instructions

### 1. Select Controller Role (Compile Time)

Edit `include/config.h` and choose exactly one role before each upload:

- Uncomment `#define DEVICE_1` for Player 1
- Uncomment `#define DEVICE_2` for Player 2
- Leave both commented for Game Master (default)

### 2. Build and Upload Firmware

Upload to the ESP32 for the selected role:

```bash
# Open project in PlatformIO
pio run

# Upload to ESP32
pio run --target upload

# Monitor serial output
pio device monitor
```

Repeat this step for each controller, changing `DEVICE_1` / `DEVICE_2` between uploads.

### 3. Connect to Your Device

1. Power on the ESP32
2. On your computer/console, open Bluetooth settings
3. Look for "PixelArena-P1-XX", "PixelArena-P2-XX", or "PixelArena-Ms-XX"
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

### Changing Sleep Timeout

In `config.h`, modify the sleep timeout:
```cpp
// For testing (30 seconds)
#define SLEEP_TIMEOUT_MS (30 * 1000)

// For production (10 minutes) - default
#define SLEEP_TIMEOUT_MS (10 * 60 * 1000)
```

### Pairing Window Hardening

If the controller has never connected after boot, it stops advertising after a pairing window and enters deep sleep:

```cpp
#define PAIRING_WINDOW_MS (2 * 60 * 1000)  // 2 minutes
```

Set `PAIRING_WINDOW_MS` to `0` to disable this behavior.

## Wiring Diagram

### Left Side (D-Pad) - 4 Consecutive Pins
```
     ESP32 D1 Mini (Left Side)
     
GPIO26 ---[Button LEFT]--- GND
GPIO18 ---[Button UP]--- GND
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
- If controller went to sleep, press LEFT button (GPIO26) to wake

### Buttons Not Responding

- Verify wiring connections
- Check serial monitor for button press messages
- Ensure controller is connected (paired)
- Test with a text editor to verify key output
- If in deep sleep, only LEFT button (GPIO26) will wake the device
- After waking, wait 1-2 seconds for BLE reconnection

### Controller Goes to Sleep Too Fast/Slow

- Edit `SLEEP_TIMEOUT_MS` in `include/config.h`
- Default is 10 minutes (600000 ms)
- For testing, use 30 seconds (30000 ms)
- Recompile and upload after changes

### Keys Not Working After Sleep

- BLE pairing may have been lost - remove and re-pair device
- Check Windows Device Manager for connection status
- Press LEFT button to ensure wake from sleep occurred
- Try disconnecting/reconnecting Bluetooth on host device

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

## Deep Sleep & Power Management

### Automatic Sleep
- **Timeout**: 10 minutes of button inactivity
- **Power Savings**: ~100mA active → ~10µA sleeping (1000x reduction!)
- **Ideal for**: Battery-powered gaming setups

### Waking from Sleep
- **Press LEFT button (GPIO26)** to wake instantly
- **Limitation**: Only GPIO26 can wake (other buttons won't work)
- **BLE Reconnection**: Happens automatically - no re-pairing needed
- **Boot time**: ~1 second from sleep to ready
- **Pairing Window**: If never connected after boot, advertising closes after 2 minutes

### Battery Life Estimates
- **Active Use**: ~20 hours on 2000mAh battery
- **With Sleep**: Months of standby, ~20 hours active play time
- **Recommendation**: Use 3.7V LiPo battery with protection circuit

## Technical Details

- **Platform**: ESP32 (Espressif32)
- **Framework**: Arduino
- **BLE Profile**: HID (Human Interface Device)
- **Battery Support**: Can be powered via USB or battery (3.3V-5V)
- **Range**: ~10 meters (typical BLE range)
- **Sleep Mode**: EXT0 wakeup on GPIO26 (RTC GPIO)
- **Power Draw**: Active ~100mA, Sleep ~10µA

## Security and Privacy Notes

- This firmware behaves as a BLE keyboard and sends configured keystrokes to the currently focused app on a paired host.
- The project source does not include Wi-Fi networking or telemetry/data-collection logic.
- BLE names include an automatic per-device suffix (XX) to reduce predictability.
- Pairing surface is reduced by a first-boot pairing window (`PAIRING_WINDOW_MS`).
- The BLE library configures Secure Connections + bonding internally; some hosts may still present a no-PIN flow for HID keyboards.

## Project Quality Automation

- CI build workflow: [.github/workflows/ci.yml](.github/workflows/ci.yml)
- Code scanning workflow (CodeQL): [.github/workflows/codeql.yml](.github/workflows/codeql.yml)

## Current Features Status

- ✅ BLE HID keyboard emulation
- ✅ Multiple controller support (3 devices)
- ✅ Deep sleep power management (10 min timeout)
- ✅ Wake on button press (GPIO26)
- ✅ Persistent BLE pairing
- ✅ Low latency input (<10ms)
- ✅ Button debouncing

## Future Enhancements

- [ ] Analog joystick support (ADC input)
- [ ] Battery level reporting via BLE
- [ ] Custom HID gamepad profile (instead of keyboard)
- [ ] Configuration via web interface
- [ ] Multiple button combinations (macros)
- [ ] LED status indicators (power, BLE, sleep)
- [ ] Wake on any button (requires external circuit)

## License

This project is licensed under the MIT License. See the `LICENSE` file.

## Support

For issues or questions:
- Check serial monitor output for debugging
- Verify hardware connections
- Review ESP32-BLE-Keyboard library documentation

## Credits

Built using the ESP32-BLE-Keyboard library by T-vK.
