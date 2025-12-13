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
 * Pin Assignments (physical order: Left, Up, Down, Right, Action):
 * Left side (4 consecutive pins):
 *   GPIO26 - LEFT (A / F / J) - First pin
 *   GPIO18 - UP (W / T / I) - Second pin
 *   GPIO19 - DOWN (S / G / K) - Third pin
 *   GPIO23 - RIGHT (D / H / L) - Fourth pin
 * 
 * Action button:
 *   GPIO5 - ACTION (1 / 2 / 3)
 * 
 * Setup Instructions:
 * 1. Upload the firmware to ESP32 modules
 * 2. Edit config.h to select device (DEVICE_1, DEVICE_2, or leave undefined for Master)
 * 3. Rebuild and upload with selected device configuration
 * 4. Controller will advertise with appropriate BLE name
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
