## Stacker Arcade Game

# Overview
Developed a two-microcontroller arcade game inspired by the Stacker arcade machine. Players stack moving blocks on an 8x32 LED matrix by timing button presses to align each block with the previously completed row. The game features increasing difficulty through progressively faster block movement, win/loss detection, and LCD status updates.


# Components 
- Microcontrollers: PIC16F1829, ATmega
- Programming: Embedded C, C++
- Programming Tools: MPLAB X IDE, Arduino IDE
- Display: 8x32 LED Matrix, I2C LCD (2004)
- Input: Push Button


# Functionality
- PIC16F1829: Handles push-button input, LCD updates, level tracking, and UART communication.
- ATmega: Handles block movement, overlap detection, game progression, win/loss conditions, and LED matrix control.
- UART: Enables communication between microcontrollers to synchronize gameplay and exchange commands and status updates.
- LED Matrix: Displays moving blocks in red and successfully stacked blocks in blue.
- LCD: Displays game instructions, current level, and final game status.


# Features
- Developed block alignment and stacking mechanics such as block reduction when overlap is incomplete.
- Increased block movement speed after each successful level.
- Added game reset following a win or loss.
- Synchronized level progression between microcontrollers through UART communication.


# Results
Developed a working arcade game that incorporates microcontroller communication, LED matrix interfacing, and player input. The project placed 2nd in the class.







