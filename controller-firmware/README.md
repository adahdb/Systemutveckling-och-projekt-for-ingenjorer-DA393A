# Controller firmware

Firmware for the CarWars hand controller, written in C++ for an ESP32 in the Arduino environment. It reads the buttons and sends them to the car over radio.

## What the assignment required

Each player steers a car with a hand controller. The controller had to send the player's commands to the car without a cable and fast enough to drive it, and the group used an NRF24L01 radio link for this.

## What was built

Four buttons for forward, backward, left and right are read with the ESP32's internal pull-up resistors. Two FreeRTOS tasks on different cores read the buttons, one for driving and one for steering, and set bits in a shared button byte. A third task sends that byte to the car over the NRF24L01 every 100 ms, also when no button is pressed, so the car always gets the current state. The radio is set to 250 kbps and the same address as the car.

## How it works

Everything is in `sketch_apr28bnewTransmitter/sketch_apr28bnewTransmitter.ino`. `setup()` configures the pins and the radio and creates the three tasks. Bit 7 means forward, bit 6 backward, bit 3 left and bit 2 right.

## Hardware, language and tools

ESP32, NRF24L01 radio module with an adapter, four push buttons and batteries in a 3D-printed case. Written in C++ with the RF24 library and FreeRTOS in the Arduino IDE.
