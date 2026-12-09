# Circuit board

The schematic and board layout for the CarWars car, made in EasyEDA. The board carries all of the car's electronics in one place, so that connections do not come loose when the cars crash into each other.

![Schematic](schematic/schematic.png)

## What it connects

The schematic is built around an ESP32 development board from AZ-Delivery with the ESP32-WROOM-32 module. The NRF24L01 radio is connected over SPI and the ADXL345 accelerometer over I2C, and both take 3.3 V from the ESP32. Two ESP32 pins drive the IN1 and IN2 inputs of an L298N motor driver, whose outputs run the drive motor, and an SG90 servo for the steering gets its signal from the ESP32 and its power from the board's 5 V line. All parts share one ground.

![Board layout](board/board.png)

The board is a two-layer layout with footprints for the ESP32, the L298N module, the radio, the accelerometer and a three-pin header for the servo, and terminals for the battery and ground. It carries the group's gorilla logo and is marked v1. How the board was powered in the end, with the battery on the L298N's 12 V input and its regulated 5 V fed back to the board, is described in the [car firmware README](../car-firmware/README.md).

## Files

| Folder | Files |
|---|---|
| `schematic` | `schematic.pdf` and `schematic.png` exported from EasyEDA, and `schematic-easyeda.json`, the EasyEDA source |
| `board` | `board.pdf` and `board.png` exported from EasyEDA, and `board-easyeda.json`, the EasyEDA source |

The JSON files can be imported into EasyEDA to open the schematic and the board for editing.
