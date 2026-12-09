# Car firmware, Bluetooth version

A later version of the CarWars car firmware, made after the course, where the car is driven with a Bluetooth game controller instead of the project's radio hand controller. It is written in C++ for an ESP32 in the Arduino environment.

## What changed from the course version

The NRF24L01 radio and the servo steering are gone. The ESP32 connects directly to a Bluetooth gamepad through the Bluepad32 library, which handles controllers connecting and disconnecting through callbacks, and the car drives two motors through four pins, one pair from the left stick's up and down movement and one pair from the right stick's sideways movement. Stick movements smaller than a dead zone are ignored, so the car does not creep when the sticks rest.

Crash detection works as in the course version, with an ADXL345 accelerometer read every 50 ms and a change of more than 2 g counted as a crash. The car now talks to the server with the same port and message format as the leaderboard server in this repository, port 6000 and lines such as `BIL2:KROCK`, and it reports to the server when its controller disconnects.

## How it works

Everything is in `carSrc/carSrc.ino`. `setup()` connects to WiFi and the server, sets up the motor pins, the accelerometer and Bluepad32, and starts two FreeRTOS tasks on separate cores when the server sends `start`. One task reads the controller at 20 Hz and drives the motors, with a mutex around the shared controller list, and the other checks for crashes. The WiFi name, password and server address at the top of the file are placeholders.

## Hardware, language and tools

ESP32, a Bluetooth game controller, a motor driver with two DC motors and an ADXL345 accelerometer. Written in C++ with the Bluepad32, WiFi and Wire libraries and FreeRTOS, in the Arduino IDE.
