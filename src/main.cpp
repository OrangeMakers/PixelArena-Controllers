/*
 * ESP32 D1 Mini BLE Keyboard Game Controller
 * 
 * This firmware turns an ESP32 D1 Mini into a BLE HID keyboard for gaming.
 * Configure which device (1, 2, or 3) by uncommenting the appropriate DEVICE_X in config.h
 * 
 * Hardware:
 * - ESP32 D1 Mini (Wemos)
 * - 5 push buttons (4 directional + 1 action)
 * 
 * Pin Layout:
 * - GPIO26, 18, 19, 23: D-pad (UP, LEFT, DOWN, RIGHT) - 4 consecutive pins on left side
 * - GPIO5: Action button
 * 
 * Features:
 * - BLE HID keyboard emulation
 * - 5 buttons (4 directional + 1 action)
 * - Low latency input with debouncing
 * - Support for up to 3 independent controllers with unique key mappings
 * - Auto-reconnect on power cycle
 */

#include <Arduino.h>
#include <BleKeyboard.h>
#include "config.h"

// Create BLE Keyboard instance
BleKeyboard bleKeyboard(BLE_DEVICE_NAME, "ESP32 Controllers", 100);

// Button state tracking
struct Button {
    gpio_num_t pin;
    uint8_t key;
    bool lastState;
    unsigned long lastDebounceTime;
};

Button buttons[] = {
    {BUTTON_UP,     KEY_UP,     HIGH, 0},
    {BUTTON_DOWN,   KEY_DOWN,   HIGH, 0},
    {BUTTON_LEFT,   KEY_LEFT,   HIGH, 0},
    {BUTTON_RIGHT,  KEY_RIGHT,  HIGH, 0},
    {BUTTON_ACTION, KEY_ACTION, HIGH, 0}
};

const int numButtons = sizeof(buttons) / sizeof(Button);

void setup() {
    Serial.begin(115200);
    Serial.println("Starting BLE Keyboard Controller...");
    Serial.print("Device ID: ");
    Serial.println(DEVICE_ID);
    Serial.print("Device Name: ");
    Serial.println(BLE_DEVICE_NAME);
    
    // Initialize all button pins as INPUT_PULLUP
    for (int i = 0; i < numButtons; i++) {
        pinMode(buttons[i].pin, INPUT_PULLUP);
    }
    
    // Initialize BLE Keyboard
    bleKeyboard.begin();
    
    Serial.println("Waiting for BLE connection...");
}

void loop() {
    if (bleKeyboard.isConnected()) {
        // Check each button
        for (int i = 0; i < numButtons; i++) {
            bool currentState = digitalRead(buttons[i].pin);
            unsigned long currentTime = millis();
            
            // Check if state changed and debounce delay has passed
            if (currentState != buttons[i].lastState && 
                (currentTime - buttons[i].lastDebounceTime) > DEBOUNCE_DELAY) {
                
                buttons[i].lastDebounceTime = currentTime;
                
                // Button pressed (LOW because of INPUT_PULLUP)
                if (currentState == LOW) {
                    bleKeyboard.press(buttons[i].key);
                    Serial.print("Button pressed: ");
                    Serial.println(buttons[i].key);
                }
                // Button released
                else {
                    bleKeyboard.release(buttons[i].key);
                    Serial.print("Button released: ");
                    Serial.println(buttons[i].key);
                }
                
                buttons[i].lastState = currentState;
            }
        }
    } else {
        // Blink built-in LED when not connected
        static unsigned long lastBlink = 0;
        if (millis() - lastBlink > 1000) {
            lastBlink = millis();
            Serial.println("Waiting for BLE connection...");
        }
    }
    
    // Small delay to prevent overwhelming the BLE stack
    delay(10);
}
