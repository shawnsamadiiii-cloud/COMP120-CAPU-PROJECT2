# COMP120-CAPU-PROJECT2

# Shawn Samadi - COMP120 Project 2 – Simon Says Arduino Memory Game

## Overview

For this project, we created Simon Says memory game using an Arduino Uno. The objective of the game is to memorize and repeat a random sequence of lights displayed by two LEDs.

The game uses two LEDs (left and right), two corresponding push buttons, and a piezo speaker to provide audio feedback. Each round introduces one additional random light to the sequence, making the game progressively more challenging.

## Components Used

- Arduino Uno
- 2 LEDs (red and green)
- 2 push buttons
- 1 piezo speaker
- 4 resistors (2x 320Ω for the LEDs and 2x 10kΩ for the button circuits)
- Breadboard
- Jumper wires

## Circuit Diagram

The following image shows our complete circuit design created in Tinkercad.

<img width="452" height="282" alt="Screenshot 2026-12-01 at 11 00 30 PM" src="https://github.com/user-attachments/assets/7e501196-05e4-435a-8ed5-fe487057b6a3" />

### Pin Connections

| Component | Arduino Pin | Purpose |
|---|---|---|
| Left LED (Red) | Digital Pin 9 | Displays the left light |
| Right LED (Green) | Digital Pin 8 | Displays the right light |
| Left Button | Digital Pin 3 | Registers left button presses |
| Right Button | Digital Pin 2 | Registers right button presses |
| Piezo Speaker (+) | Digital Pin 10 | Produces game sounds |
| Piezo Speaker (-) | GND | Ground connection |
| LEDs | GND | Ground connection |
| Buttons | 5V / GND | Button input circuit connections |

The LEDs use resistors to limit current, while the button circuits use resistors to provide stable input signals.

## How to Play

1. Start the game by powering on the Arduino.
2. Press either button to begin the game
3. The piezo speaker plays a short tune to indicate the game is starting.
4. The Arduino randomly selects and flashes one of the two LEDs.
5. Memorize the displayed sequence.
6. Repeat the sequence by pressing the corresponding left and right buttons in the correct order.
7. If the sequence is repeated correctly, a success sound plays and the game advances to the next level.
8. Each new level adds another random light to the existing sequence.
9. The player has 3 seconds to respond to each light. If the wrong button is pressed or the player does not respond in time, the game ends and a game-over tune plays.

## Program Structure

The program is divided into several functions to keep the code organized and easier to understand.

| Function | Description |
|---|---|
| `playSound()` | Plays a sound at a specified frequency and duration. |
| `startTune()` | Plays the introductory tune when the game starts. |
| `correctSound()` | Plays when the player successfully completes a level. |
| `wrongSound()` | Plays when the player makes an incorrect move or times out. |
| `gameOverSound()` | Plays the ending tune when the game finishes. |
| `flashLight()` | Turns on the selected LED for 250 milliseconds. |
| `showSequence()` | Displays the complete sequence of lights using a for loop. |
| `readButton()` | Detects button presses and checks the 3-second response time. |
| `playGame()` | Controls the main game logic, sequence generation, and level progression. |

An integer array is used to store the sequence of lights. A value of `0` represents the left LED, while a value of `1` represents the right LED.

The program uses functions, arrays, loops, conditional statements, and constants to organize the game logic.

## How to Run the Game

1. Open the Arduino source file (`.ino`) in the Arduino IDE.
2. Connect the Arduino Uno to your computer using a USB cable.
3. Select Arduino Uno as the board under Tools.
4. set to 9600 baud under Tools > Serial Monitor 
5. Upload the program to the Arduino.
6. Once the upload is complete, the game will start.

Good luck!

## Group Members

- Shawn Samadi
- Brett Smit
