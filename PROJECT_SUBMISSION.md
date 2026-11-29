# Project Submission

## 1. Team details

- **Team name: Gopaal**
- **Team leader: Amal Narayan**
- **Team members: Roshan Thankachan, Pranav G Nair**
- **College / institution: Mar Athanasius College of Engineering, Kothamangalam**
- **Contact email or phone (team leader): amalnarayan064@gmail.com / 9048372356**

## 2. Project overview

- **Project title: Last Bite**
- **Problem statement: Build a useless bot with a food based theme**
- **Proposed solution: A bot with wheels that runs away from you as you try to keep eating their food (candies)**
- **Who benefits from this project? The food**

## 3. Technical details

- **Hardware / components used: DFPlayer Mini, L293D Motor Driver, 4 geared motors & wheels, 4 Ohm speaker, ESP32 CAM MB Perogrammer**
- **Software / programming languages / frameworks used: Arduino IDE, C programming**
- **Sensors, boards, or modules used: ESP32 Dev Module, ESP32 CAM, Ultrasonic Sensor**
- **Communication protocols / connectivity (if any): WiFi - To stream the live camera footage and take stills using local ip website**

## 4. Implementation

The basic idea for the bot is to count the number of candies in a tray, if it is decreasing the bot becomes angry and shouts at the user, once it goes below a threshold the bot prioritizes his candies and starts running away from the user who keeps trying to eat them. This idea is implemented by the following components:-

- ESP32 CAM Module : Using the camera of ESP32 CAM module, the code converts the image into a processed version which highlights the colored pixels of the candy in contrast to the white background which allows to count them easily. The module is also used to control the DFPlayer Mini and sent a signal to the second ESP32 to alert it of the low candy count.
- ESP32 Dev Module: Waits for signal from the Cam module to activate, receives distance input from the ultrasonic sensor and by comparing with a threshold, steers the car away from any obstacles.
- DFPlayer Mini: Stores audio files that it plays once the instruction is received from the Cam module for each of the remaining count of candies.
- L293D Motor Driver module: Drives the motors and protects microcontroller boards.

## 5. Setup and usage

Setup requires - ESP32 CAM Programmer, Separate power supplies for motor interfacing, CAM module & Speaker setup, Drivers compatible with CAM and ESP32 communication.

Usage - Test ESP32 CAM module by uploading the WebCamServer example code (Remember to change WiFi ssid and password, select the correct camera model in code), Test Ultrasonic sensor, DFPlayer & Speaker and Motors and drivers using ESP32. Next program the ESP32 CAM with the main code for candy detection, DFPlayer Communication and signal to ESP32. Program ESP32 for signal detection, ultrasonic sensor input and motor driver output. Connect all the circuits together and power using a stable high current 5V source (Higher volt for motor driving) or using 7.4V Li-ion batteries with buck converter to 5V power.

## 6. Demo

- **Demo video link (if available):**
- **Photos / screenshots:** Add them to the `media/` folder.
- **Circuit diagram / CAD / block diagram:** Add files to the `hardware/` folder.

## 7. Challenges and future improvements

- **Challenges faced: Programming the ESP32 Cam Module, Power Supply Management**
- **How you addressed them: Used an approved programmer module instead of relying on ESP32 RX/TX alone. Power management was solved with two 7.4V battery systems.**
- **What would you improve next? Decide on proper power supply and complete circuit diagram beforehand.**

## 8. Credits and references

List tutorials, libraries, datasets, open-source projects, and other resources used.
- Online websites for ESP32 CAM Usage and Programming
- esp32camera, dfplayermini, hardwareserial (libraries used)

## 9. Declaration

Confirm that the submitted work is your team's work and that all third-party material is appropriately credited.

- **Team leader name: Amal Narayan**
- **Date:29-11-2026**
