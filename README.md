## Stacker Arcade Game

# Overview
Developed a two-microcontroller arcade game inspired by the Stacker arcade machine. Players stack moving blocks on an 8x32 LED matrix by timing button presses to align each block with the previously completed row. The game features increasing difficulty through progressively faster block movement, win/loss detection, and LCD status updates.

<img width="466" height="622" alt="image" src="https://github.com/user-attachments/assets/f15443ad-96f1-43d9-ad94-ab99e8ceb48e" />

# Components 
- Microcontrollers: PIC16F1829, ATmega328P
- Programming: Embedded C, C++
- Programming Tools: MPLAB X IDE, Arduino IDE
- Display: 8x32 LED Matrix, I2C LCD (2004)
- Input: Push Button


# Functionality
- PIC16F1829: Handles push-button input, LCD updates, level tracking, and UART communication.
- ATmega328P: Handles block movement, overlap detection, game progression, win/loss conditions, and LED matrix control.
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


# Images


<img width="449" height="612" alt="Screenshot 2026-12-30 at 2 11 16 AM" src="https://github.com/user-attachments/assets/da50b4c5-5b6d-4498-8776-032e898cba96" />

<img width="465" height="615" alt="Screenshot 2026-12-30 at 2 11 44 AM" src="https://github.com/user-attachments/assets/9b3c70e2-33b7-4226-92ca-74202cb1672f" />

<img width="541" height="406" alt="Screenshot 2026-12-30 at 2 13 41 AM" src="https://github.com/user-attachments/assets/c7f471ad-cb57-498c-9b2a-ffc9946571f9" />

<img width="360" height="477" alt="Screenshot 2026-12-30 at 2 14 27 AM" src="https://github.com/user-attachments/assets/1be7a612-4255-4a04-b4de-b08cea4bfbdf" />

<img width="931" height="719" alt="Screenshot 2026-12-30 at 2 23 19 AM" src="https://github.com/user-attachments/assets/0925192a-72d4-44be-8767-2935e780c174" />








