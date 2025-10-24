#ifndef LATENCY_H
#define LATENCY_H

#include <Arduino.h>
#include <esp_now.h>
#include <WiFi.h>

// --- Configuration ---

// Replace with the MAC address of your receiver board (the ECHO)
extern uint8_t echo_address[];

// Replace with the MAC address of your sender board (the INITIATOR)
extern uint8_t initiator_address[];

// --- Data Structure ---
// This struct holds the data you want to send.
typedef struct sixDof
{
    union
    {
        // Can be accessed as individual degrees of freedom
        struct
        {
            float x, y, z, yaw, pitch, roll;
        };
        // or as a stream of bytes, useful for reading data from matlab serial stream
        struct
        {
            byte byteArray[24];
        };
    };
} six_dof;

// droneState is volatile and globally accessible, like for the control loop
extern volatile sixDof droneState;

// --- Function Prototypes ---

/**
 * @brief Gathers serial bytestream from MATLAB and assignes sixDof on ground station side
 */
void gatherSerialBytestream();

/**
 * @brief Prints the contents of a sixDof struct to the Serial monitor.
 * @param state Pointer to the sixDof struct to print.
 */
void print_sixdof_state(const sixDof *state);

/**
 * @brief Registers the ESP-NOW callbacks and peer for the Initiator (Sender) board.
 */
void registerLatencySend();

/**
 * @brief Registers the ESP-NOW callbacks and peer for the Echo board.
 */
void registerLatencyRecv();

/**
 * @brief Contains the periodic logic for the Initiator to send pings.
 * Should be called in the main loop() of the sender.
 */
void loopLatency();

/**
 * @brief Callback function for when ESP-NOW data is sent.
 */
void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status);

/**
 * @brief Callback function for when ESP-NOW data is received.
 * Handles both pong reception for the Initiator and ping reception for the Echo.
 */
void OnDataRecv(const uint8_t *mac, const uint8_t *incomingData, int len);

#endif // LATENCY_H