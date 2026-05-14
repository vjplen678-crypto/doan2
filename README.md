# Shape Classification Conveyor System using YOLOv5 and STM32

Automated object sorting system using YOLOv5 computer vision model and STM32-based conveyor control.

## Description
This project detects and classifies geometric objects (circle, square, triangle) using a custom-trained YOLOv5 model. After recognition, classification results are sent to an STM32 microcontroller to control the conveyor system and sort objects automatically.

## Features
- Custom YOLOv5 model trained on circle, square, and triangle datasets
- Real-time object detection using camera input
- UART serial communication between PC vision system and STM32
- Conveyor motor control using STM32
- Automatic object sorting based on detected shape
- Sensor-based object position detection
- Real-time system operation monitoring

## Technologies
- Python
- YOLOv5
- OpenCV
- STM32
- Embedded C
- UART
- Motor Driver
- Conveyor System

## Workflow
Camera captures object -> YOLOv5 detects shape -> Send result to STM32 -> Conveyor moves object -> Sorting actuator places object into correct category

## Learning Outcomes
- Dataset collection and AI model training
- Real-time computer vision deployment
- PC-to-microcontroller communication
- Industrial automation and sorting systems
- Embedded motor control integration
