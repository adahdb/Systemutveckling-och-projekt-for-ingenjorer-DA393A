# Car firmware

Firmware for the CarWars car, written in C++ for an ESP32 in the Arduino environment. The car is driven by radio from a hand controller, detects when it is hit, and reports hits to the server over WiFi.

## What the assignment required

The car is the embedded system of the project. In the group's requirements it had to be controlled from the hand controller, detect crashes and tell the server about them so the server can keep the score, and only start when the server starts the match.

## What was built

At start the car connects to WiFi, opens a TCP connection to the server and sends a greeting. It then sets up the accelerometer, the motor driver, the steering servo and the radio, and waits until the server sends `start` before the match begins.

The rest of the work is split into FreeRTOS tasks pinned to the ESP32's two cores. One task reads the radio every 20 ms and stores the latest button state, protected by a mutex since other tasks read it at the same time. One task drives the motor forward or backward from that state, another turns the servo left, right or back to centre, and the last one reads the accelerometer every 50 ms. The radio runs at 250 kbps and receives one byte per packet, where each bit is a button.

Crash detection uses an ADXL345 accelerometer over I2C, set to full resolution and a range of ±16 g. The task calculates the total acceleration from the three axes and compares it with the previous reading. When the change is larger than 2 g it counts as a crash and the car sends `Collision` to the server over the TCP connection.

## Circuit board

The car's electronics sit on a circuit board the group designed for the car. A circuit diagram was drawn first and used as the basis for the board, which connects the ESP32, the NRF24L01 radio, the ADXL345 accelerometer, the L298N motor driver board, the steering servo and the power supply in one place, so that connections do not come loose when the cars crash. The ESP32 is mounted on the board, and the radio is soldered on through an adapter with its own voltage regulator and capacitor that gives it a stable 3.3 V. The board was replaced by a new version during the project. The schematic and board layout are in the [pcb](../pcb) folder.

Getting the power right took several attempts, which are recorded in the test protocols. Power over USB from a computer was not enough for the motor, which only twitched. A 9 V battery connected straight to the board's 5 V line made the motor work but also put the battery directly on the ESP32's 5 V input, which risks damaging it. The final solution connects the 9 V battery to the motor driver's 12 V input, which has its own voltage regulator, and feeds the regulated 5 V from the driver back to the board's 5 V line with a shared ground. A later fault where the motor only ran forwards was traced with a multimeter to a weak solder joint between an ESP32 pin and the board, and was fixed by soldering it again.

## How it works

Everything is in `newSketch_reciever/newSketch_reciever.ino`. `setup()` handles the WiFi and server connection, the hardware setup and the wait for `start`, and then creates the four tasks. `loop()` is empty because all the work happens in the tasks. The WiFi name, password and server address are set at the top of the file, and the name and password are placeholders here. The car talks to its server on port 8080 with the messages above, which is not the same protocol as the leaderboard server in this repository uses.

## Hardware, language and tools

ESP32 on a custom circuit board, NRF24L01 radio module on a 3.3 V adapter, an L298N motor driver board with one DC motor, a steering servo, an ADXL345 accelerometer and a 9 V battery. Written in C++ with the Arduino libraries RF24, ESP32Servo, WiFi and Wire, and FreeRTOS, in the Arduino IDE.
