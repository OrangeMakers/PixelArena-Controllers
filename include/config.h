#ifndef CONFIG_H
#define CONFIG_H

/*
 * Configuration file for ESP32 D1 Mini BLE Game Controller
 * 
 * DEVICE SELECTION:
 * Uncomment DEVICE_1 or DEVICE_2 for player controllers, or leave undefined for Master.
 * Each device has unique key mappings and BLE name.
 * 
 * Pin Assignments (physical order: Left, Up, Down, Right, Action):
 * Left side (4 consecutive pins):
 *   GPIO26 - LEFT (A / F / J) - First pin [RTC GPIO - can wake from deep sleep]
 *   GPIO18 - UP (W / T / I) - Second pin
 *   GPIO19 - DOWN (S / G / K) - Third pin
 *   GPIO23 - RIGHT (D / H / L) - Fourth pin
 * 
 * Action button:
 *   GPIO5 - ACTION (1 / 2 / 3)
 * 
 * Key Mappings:
 *   Player 1 (DEVICE_1): WASD + 1 → BLE: "PixelArena-P1"
 *   Player 2 (DEVICE_2): TFGH + 2 → BLE: "PixelArena-P2"
 *   Master (default):    IJKL + 3 → BLE: "PixelArena-Mstr"
 * 
 * Deep Sleep:
 *   - Automatically enters after 10 minutes of inactivity
 *   - Only GPIO26 (LEFT button) can wake from deep sleep (RTC GPIO limitation)
 *   - Power consumption: ~100mA active, ~10µA deep sleep
 *   - BLE pairing preserved across sleep/wake cycles
 * 
 * Setup Instructions:
 * 1. Edit this file to uncomment DEVICE_1 or DEVICE_2 (or leave for Master)
 * 2. Upload firmware: pio run --target upload
 * 3. Pair via Bluetooth on your device
 * 4. Controller ready to use - auto-sleeps after 10min idle
 */

// ============================================================================
// DEVICE ID CONFIGURATION
// Uncomment ONE of these defines for Player controllers, or leave all commented for Game Master
// ============================================================================
// #define DEVICE_1  // Uncomment for Player 1 (WASD + 1)
// #define DEVICE_2  // Uncomment for Player 2 (TFGH + 2)
// Default (nothing defined): Game Master (IJKL + 3)

// ============================================================================
// BLE DEVICE NAMES (Auto-configured based on device ID)
// ============================================================================

// BLE Device Names
#ifdef DEVICE_1
    #define BLE_DEVICE_NAME "PixelArena-P1"
    #define DEVICE_ID 1
#elif defined(DEVICE_2)
    #define BLE_DEVICE_NAME "PixelArena-P2"
    #define DEVICE_ID 2
#else
    #define BLE_DEVICE_NAME "PixelArena-Mstr"
    #define DEVICE_ID 3
#endif

// Randomize advertised BLE name with a short chip-ID suffix to reduce predictability.
// Example: PixelArena-P1-7A (name stays within 15-character BLE limit)
#define RANDOMIZE_BLE_NAME 1

// ============================================================================
// PIN DEFINITIONS - ESP32 D1 Mini (Wemos)
// ============================================================================
// Physical pin order: Left, Up, Down, Right, Action (GPIO26, 18, 19, 23, 5)
// Connect each button between the GPIO pin and GND
#define BUTTON_LEFT   GPIO_NUM_26  // First pin - sends LEFT key (A/F/J)
#define BUTTON_UP     GPIO_NUM_18  // Second pin - sends UP key (W/T/I)
#define BUTTON_DOWN   GPIO_NUM_19  // Third pin - sends DOWN key (S/G/K)
#define BUTTON_RIGHT  GPIO_NUM_23  // Fourth pin - sends RIGHT key (D/H/L)

// Action button (right side)
#define BUTTON_ACTION GPIO_NUM_5   // Single action button

// Debounce delay in milliseconds
#define DEBOUNCE_DELAY 50

// ============================================================================
// DEEP SLEEP CONFIGURATION
// ============================================================================
// Deep sleep automatically activates after inactivity timeout to save battery.
// Power consumption: Active ~100mA, Deep sleep ~10µA (1000x reduction)
// 
// Wakeup: Only GPIO26 (LEFT button) is RTC-capable on standard ESP32.
// Pressing LEFT button will wake the device and re-establish BLE connection.
// 
// Timeout: 10 minutes (production) - change to 30 seconds for testing if needed
// #define SLEEP_TIMEOUT_MS (30 * 1000)  // 30 seconds for testing
#define SLEEP_TIMEOUT_MS (10 * 60 * 1000)  // 10 minutes for production

// Security hardening: If never connected after boot, stop advertising after this window.
// Set to 0 to disable this behavior.
#define PAIRING_WINDOW_MS (2 * 60 * 1000)  // 2 minutes

// Wakeup configuration - Only GPIO26 is RTC GPIO on standard ESP32
// EXT0 wakeup method is used for reliable single-pin wakeup
// Other pins (18, 19, 23, 5) are NOT RTC GPIOs and cannot wake from deep sleep
#define WAKEUP_PIN_MASK (1ULL << GPIO_NUM_26)

// ============================================================================
// KEY MAPPINGS (Auto-configured based on device ID)
// ============================================================================
// Each device maps the same physical buttons to different keys for multiplayer

#ifdef DEVICE_1
    // Player 1: A (left), W (up), S (down), D (right) + Action '1'
    #define KEY_LEFT   'a'
    #define KEY_UP     'w'
    #define KEY_DOWN   's'
    #define KEY_RIGHT  'd'
    #define KEY_ACTION '1'
#elif defined(DEVICE_2)
    // Player 2: F (left), T (up), G (down), H (right) + Action '2'
    #define KEY_LEFT   'f'
    #define KEY_UP     't'
    #define KEY_DOWN   'g'
    #define KEY_RIGHT  'h'
    #define KEY_ACTION '2'
#else
    // Game Master (default): J (left), I (up), K (down), L (right) + Action '3'
    #define KEY_LEFT   'j'
    #define KEY_UP     'i'
    #define KEY_DOWN   'k'
    #define KEY_RIGHT  'l'
    #define KEY_ACTION '3'
#endif

#endif // CONFIG_H
