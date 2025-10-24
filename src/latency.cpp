#include "latency.h"

// --- MAC Addresses ---
uint8_t echo_address[] = {0x58, 0x8C, 0x81, 0xAD, 0x8E, 0x10};      // Board 1 (Echo)
uint8_t initiator_address[] = {0x58, 0x8C, 0x81, 0xAD, 0x35, 0xBC}; // Board 2 (Initiator)

// --- Module-specific Variables ---

// Create a variable to store drone state data
volatile sixDof droneState;

#if defined(SENDER)
// RTT Measurement Variables (Initiator only)
static byte byteStream[sizeof(droneState)];
static volatile unsigned long ping_send_time;
static volatile bool pong_received = false;
static long last_ping_time = 0;
static int ping_interval = 1000; // Send a ping every 1000 ms (1 second)
static uint32_t sequence_counter = 0;
#endif

// --- Function Implementations ---
void gatherSerialBytestream()
{
    Serial.println("Gathering serial bytestream...");
#if defined(SENDER)
    {
        // If theres a full sixDof struct available, read it into droneState
        if (Serial.available() >= sizeof(droneState.byteArray))
        {
            Serial.println("Reading from serial...");
            Serial.readBytes(byteStream, sizeof(byteStream));
            memcpy((void *)&droneState, byteStream, sizeof(byteStream));
        }
    }
#endif
}

void print_sixdof_state(const sixDof *state)
{
    // Print Position (X, Y, Z)
    Serial.print("Pos [X, Y, Z]: ");
    Serial.print(state->x, 4); // Print with 4 decimal places
    Serial.print(", ");
    Serial.print(state->y, 4);
    Serial.print(", ");
    Serial.print(state->z, 4);
    Serial.println(); // New line

    // Print Orientation (Pitch, Roll, Yaw)
    Serial.print("Orient [P, R, Y]: ");
    Serial.print(state->pitch, 4);
    Serial.print(", ");
    Serial.print(state->roll, 4);
    Serial.print(", ");
    Serial.print(state->yaw, 4);
    Serial.println();
}
// Only the ground station (Initiator) gathers data from serial
void registerLatencySend()
{
    // INITIATOR needs to add the ECHO as a peer
    esp_now_peer_info_t peerInfo = {}; // Initialize with {}
    memcpy(peerInfo.peer_addr, echo_address, 6);
    peerInfo.channel = 0;
    peerInfo.encrypt = false;
    if (esp_now_add_peer(&peerInfo) != ESP_OK)
    {
        Serial.println("Failed to add echo peer");
        return;
    }
    // Register the callbacks after adding peer
    esp_now_register_send_cb(OnDataSent);
    esp_now_register_recv_cb(OnDataRecv);
}

void registerLatencyRecv()
{
    // ECHO needs to add the INITIATOR as a peer to send data back
    esp_now_peer_info_t peerInfo = {}; // Initialize with {}
    memcpy(peerInfo.peer_addr, initiator_address, 6);
    peerInfo.channel = 0;
    peerInfo.encrypt = false;
    if (esp_now_add_peer(&peerInfo) != ESP_OK)
    {
        Serial.println("Failed to add initiator peer");
        return;
    }
    // Register the callbacks after adding peer
    esp_now_register_send_cb(OnDataSent);
    esp_now_register_recv_cb(OnDataRecv);
}

void loopLatency()
{

#if defined(SENDER)
    // --- INITIATOR Loop: Periodically send a "ping" ---
    // if (millis() - last_ping_time > ping_interval)
    //{
    gatherSerialBytestream(); // Update droneState from serial input
    last_ping_time = millis();

    // Update data to be sent
    // droneState.x += 0.1; // For testing, increment x value each send

    // Record the time just before sending
    // ping_send_time = millis();
    // pong_received = false;

    // Send the data
    // esp_err_t result = esp_now_send(echo_address, (uint8_t *)&droneState, sizeof(droneState));

    Serial.print("Data received from Serial: ");
    print_sixdof_state((const sixDof *)&droneState);
    sleep(500);
    /*
            if (result == ESP_OK)
            {
                Serial.print("Ping sent. Sequence: ");
            }
            else
            {
                Serial.println("Error sending ping.");
            }*/
    //}
#endif
    // The Echo board has no logic in the main loop, so this function does nothing for it.
}

void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status)
{
    // This is useful for debugging but not essential for RTT logic.
    // Serial.print("\r\nLast Packet Send Status:\t");
    // Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Delivery Success" : "Delivery Fail");
}

void OnDataRecv(const uint8_t *mac, const uint8_t *incomingData, int len)
{
#if defined(SENDER)
    // --- INITIATOR Logic: A "pong" has been received ---
    unsigned long pong_receive_time = millis();
    unsigned long rtt = pong_receive_time - ping_send_time;
    float latency = rtt / 2.0f;

    // Serial.print("Pong received. RTT: ");
    // Serial.print(rtt);
    // Serial.print(" ms, Estimated Latency: ");
    // Serial.print(latency);
    // Serial.println(" ms");

    // You can also inspect the received data here to make sure it matches what was sent
    memcpy((void *)&droneState, incomingData, sizeof(droneState));
    pong_received = true;

#else
    // --- ECHO Logic: A "ping" has been received ---
    // The Echo's only job is to immediately send the data back to the sender.
    // The 'mac' address parameter gives us the address of the initiator.

    // Copy data to our local struct
    memcpy((void *)&droneState, incomingData, sizeof(droneState));

    esp_err_t result = esp_now_send(mac, (uint8_t *)&droneState, sizeof(droneState));

    if (result != ESP_OK)
    {
        Serial.println("Error sending echo.");
    }
#endif
}