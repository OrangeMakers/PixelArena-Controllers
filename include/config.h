#ifndef CONFIG_H
#define CONFIG_H

/*
 * Configuration file for ESP32 D1 Mini BLE Game Controller
 * 
 * AUTOMATIC ROLE DETECTION AT BOOT:
 * The controller automatically detects its role based on button press during boot:
 * 
 *   No button pressed    → Game Master (IJKL + 3)
 *   LEFT button pressed  → Player 1 (WASD + 1)
 *   RIGHT button pressed → Player 2 (TFGH + 2)
 * 
 * Pin Assignments:
 * Left side (4 consecutive pins):
 *   GPIO26 - UP (W / T / J)
 *   GPIO18 - LEFT (A / F / I) - Also boot detection for Player 1
 *   GPIO19 - DOWN (S / G / K)
 *   GPIO23 - RIGHT (D / H / L) - Also boot detection for Player 2
 * 
 * Action button:
 *   GPIO5 - ACTION (1 / 2 / 3)
 * 
 * Setup Instructions:
 * 1. Upload the SAME firmware to all ESP32 modules
 * 2. On boot, press and hold LEFT for Player 1, RIGHT for Player 2, or nothing for Game Master
 * 3. Watch serial monitor for confirmation of detected role
 * 4. Controller will advertise with appropriate BLE name
 */

// ============================================================================
// DEVICE ID CONFIGURATION
// Uncomment ONLY ONE of these defines to set which device this ESP32 is
// ============================================================================
// #define DEVICE_1  // Uncomment for first controller (WASD + 1)
// #define DEVICE_2  // Uncomment for second controller (TFGH + 2)
#define DEVICE_3  // Uncomment for third controller (IJKL + 3)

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
    // Player 2: TFGH layout + Action key '2'
    #define KEY_UP     't'
    #define KEY_DOWN   'g'
    #define KEY_LEFT   'f'
    #define KEY_RIGHT  'h'
    #define KEY_ACTION '2'
#elif defined(DEVICE_3)
    // Player 3: IJKL layout + Action key '3'
    #define KEY_UP     'j'
    #define KEY_DOWN   'k'
    #define KEY_LEFT   'i'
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
