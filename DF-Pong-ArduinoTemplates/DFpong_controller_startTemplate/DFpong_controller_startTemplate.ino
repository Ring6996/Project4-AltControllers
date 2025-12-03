//Kexuan Zhuang: This code mainly uses the tutorial on FSR in Arduino to interact through pressure intensity
//Reference: https://arduinogetstarted.com/tutorials/arduino-force-sensor


/*********************************************************************
 * DF Pong Controller
 * 
 * This program implements a Bluetooth Low Energy controller for Pong.
 * It sends movement data to a central device running in the browser and
 * provides audio feedback through a buzzer.
 *
 * Game Link : https://digitalfuturesocadu.github.io/df-pong/
 * 
 * Movement Values:
 * 0 = No movement / Neutral position
 * 1 = UP movement (paddle moves up)
 * 2 = DOWN movement (paddle moves down)
 * 3 = Handshake signal (used for initial connection verification)
 * 
 * Key Functions:
 * - handleInput(): Process the inputs to generate the states
 * - sendMovement(): Sends movement data over BLE (0-3)
 * - updateBLE(): Handles BLE connection management and updates
 * - updateBuzzer(): Provides different buzzer patterns for different movements
 * 
 * Key Variables:
 * - currentMovement: Stores current movement state (0-2)
 * - deviceName : GIVE YOUR DEVICE AN APPROPRIATE NAME
 * - LED_PIN : It is important to see the status of the arduino through the LED. 
      if you can see the built-in add an external one and update the pin it is connected to
 * 

 *********************************************************************/


#include <ArduinoBLE.h>
#include "ble_functions.h"
#include "buzzer_functions.h"

// ============================================
// IMPORTANT: SET YOUR DEVICE NUMBER HERE (1-25)
// ============================================
const int DEVICE_NUMBER = 25;  // ← CHANGE THIS TO YOUR ASSIGNED NUMBER!
// ============================================

// Device name is generated from device number
String deviceNameStr = "DFPONG-" + String(DEVICE_NUMBER);
const char* deviceName = deviceNameStr.c_str();

// Pin definitions
const int BUZZER_PIN = 11;       // Buzzer
const int LED_PIN = LED_BUILTIN; // Status LED
const int FSR_PIN = A0;          // FSR to A0

// Movement state tracking
int currentMovement = 0;         // 0=none, 1=up, 2=down, 3=handshake

void setup() 
{
  Serial.begin(9600);
   
  delay(1000);
  
  Serial.println("=== DF Pong Controller (FSR) Starting ===");
  
  // LED
  pinMode(LED_PIN, OUTPUT);
  
  // Buzzer
  pinMode(BUZZER_PIN, OUTPUT);
  
  // BLE
  setupBLE(deviceName, DEVICE_NUMBER, LED_PIN);
  
  
  setupBuzzer(BUZZER_PIN);
}

void loop() 
{
  // Update BLE connection
  updateBLE();
  
  
  handleInput();

  // Send movement to DF Pong
  sendMovement(currentMovement);

  
}

void handleInput() 
{
  int fsrVal = analogRead(FSR_PIN);  //Read the pressure value
  int threshold = 750;  

  if (fsrVal > threshold) {
    
    currentMovement = 1;  //Press FSR → up
    digitalWrite(BUZZER_PIN, HIGH);  
  } 
  else {
    
    currentMovement = 2;  //Not press FSR → down
    digitalWrite(BUZZER_PIN, LOW);   
  }

  Serial.print("FSR Value = ");
  Serial.print(fsrVal);
  Serial.print(" | Movement = ");
  Serial.println(currentMovement);
}
