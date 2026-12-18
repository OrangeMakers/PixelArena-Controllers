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
 * Pin Layout (Physical Order):
 * - GPIO26: LEFT button (RTC GPIO - used for deep sleep wakeup)
 * - GPIO18: UP button
 * - GPIO19: DOWN button
 * - GPIO23: RIGHT button
 * - GPIO5: ACTION button
 * 
 * Features:
 * - BLE HID keyboard emulation
 * - 5 buttons (4 directional + 1 action)
 * - Low latency input with debouncing
 * - Support for up to 3 independent controllers with unique key mappings
 * - Deep sleep power saving (10 minutes inactivity timeout)
 * - Wake on LEFT button press (GPIO26 only - RTC GPIO limitation)
 * - Battery-friendly: ~10µA in deep sleep vs ~100mA active
 */

#include <Arduino.h>
#include <BleKeyboard.h>
#include <string>
#include "esp_sleep.h"
#include "config.h"

// Create BLE Keyboard instance
BleKeyboard bleKeyboard(BLE_DEVICE_NAME, "ESP32 Controllers", 100);

// Deep sleep management
unsigned long lastActivityTime = 0;
bool hasEverConnected = false;
std::string runtimeBleName;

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
    
    // Check if we woke from deep sleep or power-on reset
    esp_sleep_wakeup_cause_t wakeup_reason = esp_sleep_get_wakeup_cause();
    if (wakeup_reason == ESP_SLEEP_WAKEUP_EXT0 || wakeup_reason == ESP_SLEEP_WAKEUP_EXT1) {
        Serial.println("Woke up from deep sleep by button press (GPIO26)");
    } else {
        Serial.println("Starting BLE Keyboard Controller...");
    }
    
    Serial.print("Device ID: ");
    Serial.println(DEVICE_ID);

#if RANDOMIZE_BLE_NAME
    // Add a short per-device suffix so names are less predictable in public spaces.
    uint8_t suffix = static_cast<uint8_t>(ESP.getEfuseMac() & 0xFF);
    char suffixHex[3];
    snprintf(suffixHex, sizeof(suffixHex), "%02X", suffix);

    std::string baseName = BLE_DEVICE_NAME;
    const size_t maxBaseLen = 15 - 1 - 2;  // 15 char BLE limit minus "-XX"
    if (baseName.length() > maxBaseLen) {
        baseName = baseName.substr(0, maxBaseLen);
    }

    runtimeBleName = baseName + "-" + suffixHex;
    bleKeyboard.setName(runtimeBleName);
#else
    runtimeBleName = BLE_DEVICE_NAME;
#endif

    Serial.print("BLE Name: ");
    Serial.println(runtimeBleName.c_str());
    
    // Initialize all button pins as INPUT_PULLUP
    for (int i = 0; i < numButtons; i++) {
        pinMode(buttons[i].pin, INPUT_PULLUP);
    }
    
    // Initialize BLE Keyboard
    bleKeyboard.begin();
    
    // Initialize activity timer
    lastActivityTime = millis();
    
    Serial.println("Waiting for BLE connection...");
    Serial.print("Sleep timeout: ");
    Serial.print(SLEEP_TIMEOUT_MS / 1000);
    Serial.println(" seconds");
}

/*
 * Enter deep sleep mode to conserve battery power
 * 
 * Deep sleep reduces power consumption from ~100mA to ~10µA
 * Only GPIO26 (LEFT button) can wake the device (RTC GPIO limitation)
 * 
 * Note: We do NOT call bleKeyboard.end() to preserve BLE pairing info.
 * The BLE connection will be lost during deep sleep, but pairing remains
 * valid so Windows/devices will automatically reconnect on wake.
 */
void enterDeepSleep() {
    Serial.println("\n=== Entering deep sleep due to inactivity ===");
    
    // Check GPIO states before sleeping
    Serial.println("Checking GPIO states before sleep:");
    Serial.print("  GPIO26: "); Serial.println(digitalRead(GPIO_NUM_26) == HIGH ? "HIGH (released)" : "LOW (PRESSED!)");
    Serial.print("  GPIO18: "); Serial.println(digitalRead(GPIO_NUM_18) == HIGH ? "HIGH (released)" : "LOW (PRESSED!)");
    Serial.print("  GPIO19: "); Serial.println(digitalRead(GPIO_NUM_19) == HIGH ? "HIGH (released)" : "LOW (PRESSED!)");
    Serial.print("  GPIO23: "); Serial.println(digitalRead(GPIO_NUM_23) == HIGH ? "HIGH (released)" : "LOW (PRESSED!)");
    Serial.print("  GPIO5:  "); Serial.println(digitalRead(GPIO_NUM_5) == HIGH ? "HIGH (released)" : "LOW (PRESSED!)");
    
    // Check if GPIO26 is LOW - it will wake immediately if so
    if (digitalRead(GPIO_NUM_26) == LOW) {
        Serial.println("WARNING: GPIO26 is LOW! ESP will wake immediately!");
        Serial.println("Waiting for button release...");
        while (digitalRead(GPIO_NUM_26) == LOW) {
            delay(100);
        }
        Serial.println("Button released, now entering sleep");
    }
    
    Serial.println("Press LEFT button (GPIO26) to wake up");
    Serial.println("NOTE: Only GPIO26 is RTC-capable for deep sleep wakeup");
    Serial.flush();
    
    // Note: We do NOT call bleKeyboard.end() to preserve BLE pairing
    // Deep sleep will disconnect anyway, but pairing info remains
    
    // Configure EXT0 wakeup for GPIO26 - wake on LOW (button press)
    // EXT0 is more reliable for single pin wakeup than EXT1
    Serial.println("Configuring EXT0 wakeup on GPIO26 (level: LOW)");
    esp_sleep_enable_ext0_wakeup(GPIO_NUM_26, 0);  // 0 = LOW level
    
    Serial.println("Entering deep sleep NOW...");
    Serial.flush();
    delay(100);
    
    // Enter deep sleep
    esp_deep_sleep_start();
}

void loop() {
    static bool wasConnected = false;
    bool connected = bleKeyboard.isConnected();

    if (connected && !wasConnected) {
        hasEverConnected = true;
        lastActivityTime = millis();
        Serial.print("[");
        Serial.print(millis());
        Serial.println("] BLE connected");
    } else if (!connected && wasConnected) {
        Serial.print("[");
        Serial.print(millis());
        Serial.println("] BLE disconnected");
    }
    wasConnected = connected;

    // Reduce open pairing surface: if never connected, stop advertising after window.
    if (!connected && !hasEverConnected && PAIRING_WINDOW_MS > 0 && millis() > PAIRING_WINDOW_MS) {
        Serial.println("Pairing window expired without connection.");
        Serial.println("Going to deep sleep. Press LEFT (GPIO26) to wake and retry pairing.");
        enterDeepSleep();
    }

    // Check for sleep timeout
    if (millis() - lastActivityTime > SLEEP_TIMEOUT_MS) {
        Serial.print("[");
        Serial.print(millis());
        Serial.print("] Sleep triggered - inactivity: ");
        Serial.print((millis() - lastActivityTime) / 1000);
        Serial.println(" seconds");
        enterDeepSleep();
    }
    
    // Check all buttons regardless of BLE connection status
    for (int i = 0; i < numButtons; i++) {
        bool currentState = digitalRead(buttons[i].pin);
        unsigned long currentTime = millis();
        
        // Check if state changed and debounce delay has passed
        if (currentState != buttons[i].lastState && 
            (currentTime - buttons[i].lastDebounceTime) > DEBOUNCE_DELAY) {
            
            buttons[i].lastDebounceTime = currentTime;
            
            // Button pressed (LOW because of INPUT_PULLUP)
            if (currentState == LOW) {
                // Reset activity timer on button press
                lastActivityTime = millis();
                
                // Only send keys if BLE is connected
                if (connected) {
                    bleKeyboard.press(buttons[i].key);
                    Serial.print("[");
                    Serial.print(millis());
                    Serial.print("] Button pressed: ");
                    Serial.println(buttons[i].key);
                } else {
                    Serial.print("[");
                    Serial.print(millis());
                    Serial.print("] Button pressed (not connected): ");
                    Serial.println(buttons[i].key);
                }
            }
            // Button released
            else {
                if (connected) {
                    bleKeyboard.release(buttons[i].key);
                    Serial.print("[");
                    Serial.print(millis());
                    Serial.print("] Button released: ");
                    Serial.println(buttons[i].key);
                }
            }
            
            buttons[i].lastState = currentState;
        }
    }
    
    // Status message with countdown (both connected and disconnected)
    static unsigned long lastStatusMsg = 0;
    if (millis() - lastStatusMsg > 5000) {  // Every 5 seconds
        lastStatusMsg = millis();
        unsigned long idleSeconds = (millis() - lastActivityTime) / 1000;
        
        Serial.print("[");
        Serial.print(millis());
        Serial.print("] ");
        
        if (connected) {
            Serial.print("BLE Connected - idle: ");
        } else {
            Serial.print("Waiting for BLE - idle: ");
        }
        Serial.print(idleSeconds);
        Serial.print("/");
        Serial.print(SLEEP_TIMEOUT_MS / 1000);
        Serial.print("s (lastActivity: ");
        Serial.print(lastActivityTime);
        Serial.println(")");
    }
    
    // Small delay to prevent overwhelming the BLE stack
    delay(10);
}
