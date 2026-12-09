# Match setup prototype

An early Java prototype of the CarWars match setup, made before the first sprint. It shows how the windows for choosing a game mode and entering players were first planned.

## What was built

A window offers three game modes, free for all, two against two and one against one. Choosing one opens a form where each player enters a name and picks one of four cars, and the choices are printed to the console. The code also contains a first version of a TCP server and a crash message handler, but they are not started from `main` and were later replaced by the leaderboard server.

## How it works

The code is in `src` and split into `controller`, `model` and `view`. `view/GameModeGui` and `view/PlayerInputGUI` are the two windows, and `controller/Main` and `controller/Controller` open them.

## Language and tools

Java with Swing, written in IntelliJ IDEA.
