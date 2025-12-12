#ifndef CONFIG_H
#define CONFIG_H

// Device ID Configuration
// Uncomment one of these defines to set which device this ESP32 is
// #define DEVICE_1
// #define DEVICE_2
// #define DEVICE_3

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

// Pin Definitions for ESP32 D1 Mini (Wemos)
// D-pad: 4 consecutive pins on LEFT side (GPIO26, 18, 19, 23 - top to bottom)
#define BUTTON_UP     GPIO_NUM_26  // W - Top pin
#define BUTTON_LEFT   GPIO_NUM_18  // A - Second pin
#define BUTTON_DOWN   GPIO_NUM_19  // S - Third pin  
#define BUTTON_RIGHT  GPIO_NUM_23  // D - Fourth pin

// Action button
#define BUTTON_ACTION GPIO_NUM_5   // Single action button

// Analog pins for joystick (optional)
#define ANALOG_X      GPIO_NUM_32
#define ANALOG_Y      GPIO_NUM_33

// Debounce delay in milliseconds
#define DEBOUNCE_DELAY 50

// Key mappings - customize these for your game
#ifdef DEVICE_1
    // Player 1 keys (WASD + 1)
    #define KEY_UP     'w'
    #define KEY_DOWN   's'
    #define KEY_LEFT   'a'
    #define KEY_RIGHT  'd'
    #define KEY_ACTION '1'
#elif defined(DEVICE_2)
    // Player 2 keys (Arrow keys + 2)
    #define KEY_UP     KEY_UP_ARROW
    #define KEY_DOWN   KEY_DOWN_ARROW
    #define KEY_LEFT   KEY_LEFT_ARROW
    #define KEY_RIGHT  KEY_RIGHT_ARROW
    #define KEY_ACTION '2'
#elif defined(DEVICE_3)
    // Player 3 keys (IJKL + 3)
    #define KEY_UP     'i'
    #define KEY_DOWN   'k'
    #define KEY_LEFT   'j'
    #define KEY_RIGHT  'l'
    #define KEY_ACTION '3'
#else
    // Default keys (WASD + 1)
    #define KEY_UP     'w'
    #define KEY_DOWN   's'
    #define KEY_LEFT   'a'
    #define KEY_RIGHT  'd'
    #define KEY_ACTION '1'
#endif

#endif // CONFIG_H
