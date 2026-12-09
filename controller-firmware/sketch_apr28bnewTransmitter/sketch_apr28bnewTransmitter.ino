#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

// ----------------------
// Author: Adnan Alahdab
// Participants: Joshua Owald, Omar Yasin
// Description:
// Defines the GPIO pins connected to buttons. Each button controls a direction:
// btnPin1: Forward, btnPin2: Backward, btnPin3: Left, btnPin4: Right.
// ----------------------
const int btnPin1 = 21;  // Button 1 (Forward)
const int btnPin2 = 22;  // Button 2 (Backward)
const int btnPin3 = 26;  // Button 3 (Left)
const int btnPin4 = 27;  // Button 4 (Right)

// ----------------------
// Author: Adnan Alahdab
// Participants: N/A
// Description:
// Setup for the nRF24L01 radio module including CE and CSN pins.
// Also defines the receiver address and a byte (btnStatus) to store all button states.
// ----------------------
RF24 radio(4, 5); // CE, CSN pins
const byte address[6] = "00001"; // Receiver address
uint8_t btnStatus = 0b00000000;  // 8-bit byte to store button states (0 = not pressed, 1 = pressed)

// ----------------------
// Author: Adnan Alahdab
// Participants: N/A
// Description:
// FreeRTOS task handles for button reading and radio transmission tasks.
// ----------------------
TaskHandle_t btnReadTask1Handle;
TaskHandle_t btnReadTask2Handle;
TaskHandle_t radioSendTaskHandle;

void setup() {
  Serial.begin(9600);

  // ----------------------
  // Author: Adnan Alahdab
  // Participants: Joshua Owald
  // Description:
  // Configure button pins as input with internal pull-up resistors enabled.
  // ----------------------
  pinMode(btnPin1, INPUT_PULLUP);
  pinMode(btnPin2, INPUT_PULLUP);
  pinMode(btnPin3, INPUT_PULLUP);
  pinMode(btnPin4, INPUT_PULLUP);

  // ----------------------
  // Author: Adnan Alahdab
  // Participants: N/A
  // Description:
  // Initialize the nRF24L01 radio module.
  // Checks for successful initialization and chip connectivity.
  // Configures radio parameters such as data rate, power level, retry count, and sets transmitter mode.
  // ----------------------
  if (!radio.begin()) {
    Serial.println("Radio hardware not responding!");
    while (1);
  }

  if (!radio.isChipConnected()) {
    Serial.println("nRF24L01 not connected properly.");
    while (1);
  }

  radio.setDataRate(RF24_250KBPS);
  radio.setPALevel(RF24_PA_LOW);
  radio.setRetries(15, 15);
  radio.openWritingPipe(address);
  radio.stopListening(); // Set to transmitter mode

  Serial.println("Transmitter ready.");
  radio.printDetails();

  // ----------------------
  // Author: Adnan Alahdab
  // Participants: N/A
  // Description:
  // Create FreeRTOS tasks pinned to specific CPU cores:
  // - Task 1 reads buttons 1 & 2 on Core 0
  // - Task 2 reads buttons 3 & 4 on Core 1
  // - Task 3 sends button status via radio on Core 0
  // This concurrency improves responsiveness and task separation.
  // ----------------------
  xTaskCreatePinnedToCore(
    readButtonStates1,   // Task function
    "Read Button States 1", // Task name
    2000,               // Stack size
    NULL,               // Parameters
    1,                  // Priority
    &btnReadTask1Handle, // Task handle
    0                   // Core 0
  );

  xTaskCreatePinnedToCore(
    readButtonStates2,   // Task function
    "Read Button States 2", // Task name
    2000,               // Stack size
    NULL,               // Parameters
    1,                  // Priority
    &btnReadTask2Handle, // Task handle
    1                   // Core 1
  );

  xTaskCreatePinnedToCore(
    sendRadioData,      // Task function
    "Send Radio Data",  // Task name
    2000,               // Stack size
    NULL,               // Parameters
    1,                  // Priority
    &radioSendTaskHandle, // Task handle
    0                   // Core 0 (or Core 1)
  );
}

void loop() {
  // Empty loop
}

// ----------------------
// Author: Adnan Alahdab
// Participants: Joshua Owald, Omar Yasin
// Description:
// Task function running on Core 0.
// Reads buttons 1 (Forward) and 2 (Backward).
// Updates bits 7 and 6 of btnStatus to reflect the button state (active low).
// Includes a small delay to reduce CPU load.
// Debug prints included to monitor button presses.
// ----------------------
void readButtonStates1(void *pvParameters) {
  for (;;) {
    Serial.println("heja");

    // Clear bits 7 and 6 before setting new states
    btnStatus &= 0b00111111;

    if (digitalRead(btnPin1) == LOW) { // Button 1 (Forward)
      btnStatus |= (1 << 7);
    }
    if (digitalRead(btnPin2) == LOW) { // Button 2 (Backward)
      btnStatus |= (1 << 6);
      Serial.print("backward");
    }

    vTaskDelay(100 / portTICK_PERIOD_MS);
  }
}

// ----------------------
// Author: Adnan Alahdab
// Participants: Joshua Owald, Omar Yasin
// Description:
// Task function running on Core 1.
// Reads buttons 3 (Left) and 4 (Right).
// Updates bits 3 and 2 of btnStatus accordingly (active low).
// Debug prints included.
// ----------------------
void readButtonStates2(void *pvParameters) {
  for (;;) {
    Serial.println("då");

    // Clear bits 3 and 2 before setting new states
    btnStatus &= 0b11000000;

    if (digitalRead(btnPin3) == LOW) { // Button 3 (Left)
      btnStatus |= (1 << 3);
    }
    if (digitalRead(btnPin4) == LOW) { // Button 4 (Right)
      btnStatus |= (1 << 2);
    }

    vTaskDelay(100 / portTICK_PERIOD_MS);
  }
}

// ----------------------
// Author: Adnan Alahdab
// Participants: N/A
// Description:
// Task function running on Core 0.
// Sends the current button state byte via nRF24L01 radio every 100 ms.
// Reports success or failure of transmission over serial.
// ----------------------
void sendRadioData(void *pvParameters) {
  for (;;) {
    if (radio.write(&btnStatus, sizeof(btnStatus))) {
      Serial.print("Sent button status: ");
      Serial.println(btnStatus, BIN);
    } else {
      Serial.println("Failed to send data");
    }
    vTaskDelay(100 / portTICK_PERIOD_MS);
  }
}
