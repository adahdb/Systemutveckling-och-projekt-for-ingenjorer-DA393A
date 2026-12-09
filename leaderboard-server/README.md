# Leaderboard server

The CarWars server, written in Java with Swing. It is used to set up a match, receives crash reports from the cars over TCP, keeps the score and shows a leaderboard.

## What the assignment required

The server is the part of the system that the cars and the arena connect to over sockets with a text-based protocol. It had to keep track of the cars in a match, lower a car's health when it is hit and show who is winning.

## What was built

The program starts with a setup window where the match type, two cars or four, and the names of the players and cars are chosen. When the match starts, the server listens on TCP port 6000 and handles each connected device in its own thread. The protocol is plain text lines. A car reports a hit with a line such as `BIL1:KROCK`, which lowers that car's score by one from a starting value of ten. The arena controller asks for a command and gets `open` or `close` back, and `PING` is answered with `PONG`.

The leaderboard window shows a row per car with a picture, its place and its score, and re-sorts the rows when the score changes. When only one car has points left, a dialog announces the winner. A control panel shows the server status and the number of connected devices, and has buttons that send `START`, `STOP`, `RESET` and similar commands to the cars and `open` or `close` to the arena gates. Changes from the network threads are passed to the windows with `SwingUtilities.invokeLater`, and errors and match starts are logged to `leaderboard.log` with `java.util.logging`.

## How it works

The code is in `src`. `Control/AppLauncher` starts the setup window and then the server and the other windows. `Control/MyServer` holds the socket loop, the message handling, the scores and the commands, and `Control/HandleClient` reads lines from one client. `GUI` has the setup window, the leaderboard and the control panel, and `Model/CarStats` holds the data for one car.

## Language and tools

Java with Swing, sockets and threads, written in IntelliJ IDEA.
