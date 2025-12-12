#ifndef CONFIG_H
#define CONFIG_H

/*
 * Configuration file for ESP32 D1 Mini BLE Game Controller
 * 
 * Pin Assignments:
 * Left side (4 consecutive pins):
 *   GPIO26 - UP (W / Arrow Up / I)
 *   GPIO18 - LEFT (A / Arrow Left / J)
 *   GPIO19 - DOWN (S / Arrow Down / K)
 *   GPIO23 - RIGHT (D / Arrow Right / L)
 * 
 * Action button:
 *   GPIO5 - ACTION (1 / 2 / 3)
 * 
 * Instructions:
 * 1. Uncomment ONE device define below (DEVICE_1, DEVICE_2, or DEVICE_3)
 * 2. Build and upload firmware
 * 3. Each device will have unique BLE name and key mappings
 * 4. Repeat for each of the 3 controllers with different device IDs
 */

// ============================================================================
// DEVICE ID CONFIGURATION
// Uncomment ONLY ONE of these defines to set which device this ESP32 is
// ============================================================================
// #define DEVICE_1  // Uncomment for first controller (WASD + 1)
// #define DEVICE_2  // Uncomment for second controller (Arrows + 2)
// #define DEVICE_3  // Uncomment for third controller (IJKL + 3)

// ============================================================================
// BLE DEVICE NAMES (Auto-configured based on device ID)
// ============================================================================

// BLE Device Names
#ifdef DEVICE_1
    #define BLE_DEVICE_NAME "ESP32 Game Pad 1"
    #define DEVICE_ID 1
#elif defined(DEVICE_2)
    #define BLE_DEVICE_NAME "ESP32 Game Pad 2"
    #define DEVICE_ID 2
#elif defined(DEVICE_3)
    #define BLE_DEVICE_NAME "ESP32 Game Pad 3"
    #define DEVICE_ID 3
#else
    #define BLE_DEVICE_NAME "ESP32 Game Pad"
    #define DEVICE_ID 0
#endif

// ============================================================================
// PIN DEFINITIONS - ESP32 D1 Mini (Wemos)
// ============================================================================
// D-pad: 4 consecutive pins on LEFT side (GPIO26, 18, 19, 23 - top to bottom)
// Connect each button between the GPIO pin and GND
#define BUTTON_UP     GPIO_NUM_26  // W - Top pin
#define BUTTON_LEFT   GPIO_NUM_18  // A - Second pin
#define BUTTON_DOWN   GPIO_NUM_19  // S - Third pin  
#define BUTTON_RIGHT  GPIO_NUM_23  // D - Fourth pin

// Action button (right side)
#define BUTTON_ACTION GPIO_NUM_5   // Single action button

// Debounce delay in milliseconds
#define DEBOUNCE_DELAY 50

// ============================================================================
// KEY MAPPINGS (Auto-configured based on device ID)
// ============================================================================
// Each device maps the same physical buttons to different keys for multiplayer

#ifdef DEVICE_1
    // Player 1: WASD layout + Action key '1'
    #define KEY_UP     'w'
    #define KEY_DOWN   's'
    #define KEY_LEFT   'a'
    #define KEY_RIGHT  'd'
    #define KEY_ACTION '1'
#elif defined(DEVICE_2)
    // Player 2: Arrow keys + Action key '2'
    #define KEY_UP     KEY_UP_ARROW
    #define KEY_DOWN   KEY_DOWN_ARROW
    #define KEY_LEFT   KEY_LEFT_ARROW
    #define KEY_RIGHT  KEY_RIGHT_ARROW
    #define KEY_ACTION '2'
#elif defined(DEVICE_3)
    // Player 3: IJKL layout + Action key '3'
    #define KEY_UP     'i'
    #define KEY_DOWN   'k'
    #define KEY_LEFT   'j'
    #define KEY_RIGHT  'l'
    #define KEY_ACTION '3'
#else
    // Default (no device defined): WASD layout + Action key '1'
    #define KEY_UP     'w'
    #define KEY_DOWN   's'
    #define KEY_LEFT   'a'
    #define KEY_RIGHT  'd'
    #define KEY_ACTION '1'
#endif

#endif // CONFIG_H
