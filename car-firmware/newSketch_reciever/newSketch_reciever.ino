// ------------------- INCLUDE LIBRARIES -------------------
// Author: Adnan Alahdab
// Participants: N/A

#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>
#include "freertos/semphr.h"
#include <ESP32Servo.h>
#include <WiFi.h>
#include <Wire.h>

// ------------------- ADXL345 ACCELEROMETER CONFIG -------------------
// Author: Adnan Alahdab
// Participants: N/A

#define ADXL345_ADDR 0x53
#define POWER_CTL 0x2D
#define DATA_FORMAT 0x31
#define DATAX0 0x32

// ------------------- WIFI SETTINGS -------------------
// Author: Adnan Alahdab
// Participants: N/A

WiFiClient client;
const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";
const char* server = "172.20.10.2";
const int port = 8080;
boolean responseStatus = false;

// ------------------- COLLISION DETECTION SETTINGS -------------------
// Author: Adnan Alahdab
// Participants: N/A

float previousMagnitude = 0;
float threshold = 2; // G-force threshold for detecting a collision

// ------------------- MOTOR AND SERVO SETTINGS -------------------
// Author: Adnan Alahdab
// Participants: N/A

Servo servo;
const int servoPin = 26;
int motorPin1 = 12;
int motorPin2 = 27;

// ------------------- RECEIVED DATA FROM RADIO -------------------
// Author: Adnan Alahdab
// Participants: N/A

int receivedData2;
uint8_t btnStatus = 0b00000000; // 8-bit button status

// ------------------- TASK & MULTITHREADING CONFIG -------------------
// Author: Adnan Alahdab
// Participants: N/A

TaskHandle_t ReceiverTask1;
TaskHandle_t ReceiverTask2;
TaskHandle_t CollisionTask1;
SemaphoreHandle_t radioMutex;
void ReceiverTask1Code(void *pvParameters);
void ReceiverTask2Code(void *pvParameters);
void ReceiverRadioTask(void *pvParameters);
void CollisionTask(void *pvParameters);

// ------------------- RADIO CONFIG -------------------
// Author: Adnan Alahdab
// Participants: N/A

RF24 radio(4, 5); // CE, CSN
const byte address[6] = "00001"; // Must match the transmitter

/*
  ---------------------------------------------------------
  SETUP FUNCTION
  // Author: Adnan Alahdab
  // Participants: Joshua Owald - Omar Yasin

  - Connects to WiFi and server
  - Waits for start signal
  - Initializes hardware (radio, accelerometer, motors, servo)
  - Starts FreeRTOS tasks
  ---------------------------------------------------------
*/
void setup() {
  Serial.begin(9600);

  // Connect to WiFi
  WiFi.mode(WIFI_STA);
  Serial.println("Connecting to WiFi...");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  // Connect to server
  Serial.println("Connecting to server...");
  boolean connectionStatus = client.connect(server, port);
  while (!connectionStatus) {
    delay(500);
    Serial.print(".");
    connectionStatus = client.connect(server, port);
  }
  Serial.println("Connected to WiFi and server.");
  client.println("Hello from car1");

  // Initialize ADXL345 accelerometer
  Wire.begin();
  Wire.beginTransmission(ADXL345_ADDR);
  Wire.write(POWER_CTL);
  Wire.write(0x08); 
  Wire.endTransmission();

  Wire.beginTransmission(ADXL345_ADDR);
  Wire.write(DATA_FORMAT);
  Wire.write(0x0B); 
  Wire.endTransmission();

  // Motor initialization
  pinMode(motorPin1, OUTPUT);
  pinMode(motorPin2, OUTPUT);
  digitalWrite(motorPin1, LOW);
  digitalWrite(motorPin2, LOW);
  Serial.println("Motor initialized");

  // Servo initialization
  servo.attach(servoPin);
  servo.write(90); // Center position
  Serial.println("Servo initialized");

  // Radio initialization
  if (!radio.begin() || !radio.isChipConnected()) {
    Serial.println("Radio not responding!");
    while (1);
  }

  // Wait for server to start the match
  Serial.println("Waiting for 'start' from server...");
  while (!responseStatus) {
    String response = client.readStringUntil('\n');
    response.trim();
    Serial.println("Received: " + response);
    if (response == "start") {
      responseStatus = true;

      // Setup radio
      radio.setDataRate(RF24_250KBPS);
      radio.setPALevel(RF24_PA_LOW);
      radio.setRetries(15, 15);
      radio.openReadingPipe(1, address);
      radio.startListening();
      Serial.println("Radio ready.");
      radio.printDetails();

      // Create mutex
      radioMutex = xSemaphoreCreateMutex();

      // Create tasks
      xTaskCreatePinnedToCore(ReceiverTask1Code, "Receiver Task 1", 2000, NULL, 2, &ReceiverTask1, 0);
      xTaskCreatePinnedToCore(ReceiverTask2Code, "Receiver Task 2", 2000, NULL, 2, &ReceiverTask2, 1);
      xTaskCreatePinnedToCore(ReceiverRadioTask, "Radio Reader", 2000, NULL, 3, NULL, 0);
      xTaskCreatePinnedToCore(CollisionTask, "Collision Detector", 2000, NULL, 3, &CollisionTask1, 1);
    } else {
      Serial.print(".");
    }
  }
  Serial.println("Match started.");
}

void loop() {
  // Nothing here; everything is handled by FreeRTOS tasks
}

// ------------------- TASK: MOTOR CONTROL -------------------
  // Author: Adnan Alahdab
  // Participants: Joshua Owald

// This task continuously checks for button input related to forward or backward movement.
// It reads the btnStatus variable threadsafely.
// If the "forward" button is pressed (bit 7 is 1), it drives the motor forward.
// If the "backward" button is pressed (bit 6 is 1), it drives the motor backward.
// If neither button is pressed (bits are 0), it stops the motor.
// ------------------------------------------------------------
void ReceiverTask1Code(void *pvParameters) {
  for (;;) {
    if (xSemaphoreTake(radioMutex, portMAX_DELAY)) {
      bool forward = btnStatus & (1 << 7);
      bool backward = btnStatus & (1 << 6);

      if (forward) {
        Serial.println("Move Forward");
        digitalWrite(motorPin1, HIGH);
        digitalWrite(motorPin2, LOW);
      } else if (backward) {
        Serial.println("Move Backward");
        digitalWrite(motorPin1, LOW);
        digitalWrite(motorPin2, HIGH);
      } else {
        digitalWrite(motorPin1, LOW);
        digitalWrite(motorPin2, LOW);
      }
      xSemaphoreGive(radioMutex);
    }
    vTaskDelay(100 / portTICK_PERIOD_MS);
  }
}

// ------------------- TASK: SERVO CONTROL -------------------
// Author: Adnan Alahdab
// Participants: N/A

// This task checks for button input related to steering and a special ability.
// It reads the btnStatus variable threadsafely.
// If the "left" button is pressed (bit 3 is 1), it turns the servo fully left.
// If the "right" button is pressed (bit 2 is 1), it turns the servo fully right.
// If the "ability" button is pressed (bit 1 is 1), it prints "Ability activated".
// If none of these are pressed, the servo is centered at 90 degrees.
// ------------------------------------------------------------
void ReceiverTask2Code(void *pvParameters) {
  for (;;) {
    if (xSemaphoreTake(radioMutex, portMAX_DELAY)) {
      bool left = btnStatus & (1 << 3);
      bool right = btnStatus & (1 << 2);
      bool ability = btnStatus & (1 << 1);

      if (left) {
        servo.write(180);
      } else if (right) {
        servo.write(0);
      } else if (ability) {
        Serial.println("Ability activated");
      } else {
        servo.write(90);
      }
      xSemaphoreGive(radioMutex);
    }
    vTaskDelay(100 / portTICK_PERIOD_MS);
  }
}
// ------------------- TASK: RADIO RECEIVER -------------------
// Author: Adnan Alahdab
// Participants: Joshua Owald

// This task continuously checks if new radio data is available.
// If data is received, it takes the mutex (radioMutex) to safely update
// the shared btnStatus variable, which holds the current button states.
// A short delay prevents overloading the radio read loop.
// ------------------------------------------------------------
void ReceiverRadioTask(void *pvParameters) {
  for (;;) {
    if (radio.available()) {
      if (xSemaphoreTake(radioMutex, portMAX_DELAY)) {
        radio.read(&btnStatus, sizeof(btnStatus)); // Read button states from radio
        xSemaphoreGive(radioMutex);
      }
    }
    vTaskDelay(20 / portTICK_PERIOD_MS); // Delay 
  }
}

// ------------------- TASK: COLLISION DETECTOR -------------------
// Author: Adnan Alahdab
// Participants: Rachid, Omar, Joshua

// This task reads acceleration values from the accelerometer (ADXL345).
// It calculates the magnitude of acceleration and compares it to the previous reading.
// If the change (delta) exceeds a threshold, a collision is assumed and logged.
// A message is also sent to a connected client over WiFi
// ----------------------------------------------------------------
void CollisionTask(void *pvParameters) {
  for (;;) {
    int16_t x, y, z;
    readXYZ(&x, &y, &z);

    float ax = x * 0.0039;
    float ay = y * 0.0039;
    float az = z * 0.0039;

    float magnitude = sqrt(ax * ax + ay * ay + az * az);
    float delta = abs(magnitude - previousMagnitude);

    if (delta > threshold) {
      Serial.println("  <-- COLLISION DETECTED");
      client.println("Collision");
    }

    previousMagnitude = magnitude;
    vTaskDelay(50 / portTICK_PERIOD_MS);
  }
}

// ------------------- FUNCTION: READ ACCELEROMETER DATA -------------------
// Author: Adnan Alahdab
// Participants: N/A

// Reads raw X, Y, and Z axis data from the ADXL345 accelerometer via I2C.
// The values are returned via pointer arguments.
// The accelerometer outputs 10-bit values in two's complement format.
// -------------------------------------------------------------------------
void readXYZ(int16_t *x, int16_t *y, int16_t *z) {
  Wire.beginTransmission(ADXL345_ADDR);
  Wire.write(DATAX0);
  Wire.endTransmission(false);
  Wire.requestFrom(ADXL345_ADDR, 6);

  if (Wire.available() == 6) {
    *x = Wire.read() | (Wire.read() << 8);
    *y = Wire.read() | (Wire.read() << 8);
    *z = Wire.read() | (Wire.read() << 8);
  }
}
