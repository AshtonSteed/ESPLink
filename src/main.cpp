#include "latency.h"
// #include "address.h"
//  --- Setup ---
//  This function runs once when the board boots up.
void setup()
{
    // Start the serial communication for debugging
    Serial.begin(115200);

    // Set the device as a Wi-Fi station
    WiFi.mode(WIFI_STA);

    // Initialize the ESP-NOW communication protocol
    if (esp_now_init() != ESP_OK)
    {
        Serial.println("Error initializing ESP-NOW");
        return;
    }

// Register peers and callbacks based on the SENDER flag in latency.h
#if defined(SENDER)
    Serial.println("Board configured as INITIATOR (SENDER)");
    Serial.begin(115200);
    registerLatencySend();
#else
    Serial.println("Board configured as ECHO");
    registerLatencyRecv();
#endif
}

// --- Loop ---
// This function runs repeatedly after setup() is complete.
void loop()
{
    // The loopLatency() function contains all the necessary logic for the sender.
    // For the echo board, this function will do nothing.
    loopLatency();
}
