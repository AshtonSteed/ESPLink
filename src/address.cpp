#include <WiFi.h>
#include "address.h"

void setupAddress(){
  Serial.begin(115200);

  // Set WiFi to station mode to initialize the WiFi hardware
  WiFi.mode(WIFI_STA);
  
  delay(1500);
  // The WiFi.macAddress() function gets the address as a ready-to-print String
  Serial.print("[DEFAULT] ESP32 Board MAC Address: ");
  Serial.println(WiFi.macAddress());
}
 
void loopAddress(){
  Serial.println("HELLO!");
  delay(1000);
  // The loop is empty because we only need to get the MAC address once at startup.
}