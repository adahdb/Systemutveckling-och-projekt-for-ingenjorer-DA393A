# Systemutveckling och projekt för ingenjörer (DA393A)

A group project course at Malmö University where a team plans and builds a complete system over about ten weeks, working in sprints. The project here was CarWars, a game where remote-controlled cars drive into each other in an arena and a server keeps the score.

## What the course required

The system had to have three parts, an embedded system, a server and a client, connected over IP. The connection between client and server had to use sockets over TCP or UDP with a text-based protocol, and the embedded system could talk to the server or the client over WiFi, Bluetooth or a cable. The embedded system was meant to be based on an Arduino or something similar. The technical problems had to be large enough for a group of five to seven students to spend two to three hundred hours each, with no appointed project leader.

The work was split into a planning phase and sprints. Each sprint ended with a presentation and a working system, together with design documentation such as class and sequence diagrams and test documentation with test cases and results. Weekly supervision meetings were recorded in reports, and time was logged every week. At the end the group handed in a report, a requirements document, test documentation and the code, and each member handed in a reflection report and an argument for their grade. The project was shown on a demo day.

## The CarWars project

The idea was a game inspired by Robot Wars. Each player drives a car with a hand controller, and every time a car is hit it loses health. When a car reaches zero it is out, and the last car left wins. The plan was for two to four cars in a small arena with game modes such as one against one and two against two, special abilities and arena gates.

Each car has an ESP32 that receives the controller's buttons over an NRF24L01 radio, drives a DC motor and a steering servo, and detects crashes with an ADXL345 accelerometer. The electronics are mounted on a circuit board the group designed for the car. When a crash is detected the car reports it to the server over WiFi and TCP. The hand controller is another ESP32 with buttons and an NRF24L01 radio in a 3D-printed case. The server is a Java program with windows for setting up a match, showing the leaderboard and controlling the cars and the arena.

The requirements were prioritised with MoSCoW, and the tests were written as numbered test cases linked to the requirements, 47 of them in the test log. In the end one car was finished and a second was close to finished, with radio control and crash reporting to the server working. Special abilities, more cars and several other planned features were not done.

## Folders

| Folder | What it contains |
|---|---|
| [car-firmware](car-firmware) | ESP32 firmware for the car, with radio control, motor and steering, crash detection and the server connection |
| [car-firmware-bluetooth](car-firmware-bluetooth) | A later version of the car firmware, made after the course, driven by a Bluetooth game controller |
| [controller-firmware](controller-firmware) | ESP32 firmware for the hand controller, reading the buttons and sending them over radio |
| [leaderboard-server](leaderboard-server) | Java server with match setup, leaderboard and a control panel for the cars and arena |
| [pcb](pcb) | Schematic and board layout for the car's circuit board, made in EasyEDA |
| [match-setup-prototype](match-setup-prototype) | An early Java prototype of the match setup windows from before the first sprint |

The car firmware and the leaderboard server in this repository do not use the same port or the same messages. The car connects on port 8080, reports hits with `Collision` and waits for `start`, while the server listens on port 6000, expects lines such as `BIL1:KROCK` and sends `START`. The code for the arena gates is not included.

The reports, requirements document, test protocols, sprint presentations and the 3D model of the controller are not part of this repository.
