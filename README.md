# 2-DOF Vision-Assisted Detection & Tracking Platform

![Arduino](https://img.shields.io/badge/MCU-Arduino%20Uno-00979D) ![Language](https://img.shields.io/badge/Code-C%2B%2B%20%7C%20Python-blue) ![Vision](https://img.shields.io/badge/Vision-OpenCV-green) ![CAD](https://img.shields.io/badge/CAD-SolidWorks-red)

> A modular 2-axis pan-tilt mechatronic tracking platform built with **SolidWorks**, **Arduino Uno**, **L298N motor driver**, and **Python OpenCV**, combining real-time multi-target detection and operator target-locking with high-torque DC gear motor actuation.

![2-DOF Gimbal Hardware](media/gimbal_chassis.png)

## Overview
Designed as a modular, remotely operated pan-tilt mount for heavy payloads (up to 8 kg), this platform integrates a custom-fabricated steel/aluminum 2-DOF gimbal with an embedded Arduino motor/servo controller and a real-time OpenCV vision pipeline. The mechanical frame was designed in **SolidWorks** to be fully assembled or disassembled in under 15 minutes.

## Key Features
* **2-DOF Heavy-Duty Gimbal:** Custom steel/aluminum pan-tilt frame driven by dual 12 V DC gear motors with wide pan/tilt coverage and an 8 kg payload rating.
* **Embedded Motion & Actuation Control (`firmware/`):** Arduino Uno C++ loop reading dual-axis analog PS2 joystick inputs to drive the L298N H-bridge (pan/tilt axes) and an MG995 metal-gear servo actuator.
* **Real-Time Vision & Target Locking (`vision/`):** Python OpenCV Haar Cascade detector that counts all targets in frame, draws bounding boxes, and allows the operator to lock onto a specific target by pressing keys `1–9`.

---

## Mechanical & Electrical Architecture

![Assembled 2-DOF Platform with Test Payload](media/assembled_prototype.png)

| Component | Role |
| :--- | :--- |
| **Arduino Uno (ATmega328P)** | Reads analog joystick inputs and drives the L298N and MG995 servo |
| **L298N Dual H-Bridge (2A)** | Bidirectional control of the pan (X-axis) and tilt (Y-axis) DC gear motors |
| **2× 12 V DC Gear Motors** | High-torque geared actuation for the rotating base and elevation cradle |
| **MG995 Metal-Gear Servo** | Auxiliary mechanical actuation triggered via joystick push-button |
| **USB Webcam + Host PC** | Real-time video acquisition and OpenCV target detection |
| **12 V SMPS** | Regulated power supply for motors and control electronics |

### SolidWorks CAD & Circuit Wiring
![SolidWorks CAD Design](media/cad_design.png)
![Circuit Diagram](media/circuit_diagram.png)

### Vision Processing Pipeline
![Vision Flowchart](media/vision_flowchart.png)

---

## Repository Structure

```text
├── firmware/
│   └── gimbal_controller/
│       └── gimbal_controller.ino   # Arduino Uno pan-tilt & servo control loop
├── vision/
│   └── target_detection.py         # Python OpenCV real-time detection & target lock
├── media/                          # Hardware photos, CAD render, circuit & flowchart
├── .gitignore
├── LICENSE
└── README.md
```

---

## Getting Started

### 1. Upload Arduino Firmware
1. Open `firmware/gimbal_controller/gimbal_controller.ino` in **Arduino IDE**.
2. Select **Board: Arduino Uno** and your COM port.
3. Click **Upload**.

### 2. Run OpenCV Target Detection
```bash
git clone [https://github.com/](https://github.com/)<your-username>/arduino-2dof-tracking-platform.git
cd arduino-2dof-tracking-platform

pip install opencv-python
python vision/target_detection.py
```
*(Press `1`–`9` to lock onto a detected target, `0` to clear the lock, or `q` to quit.)*

---

## Team Credits
Built as a B.E. Mechatronics Engineering capstone project at **New Horizon Institute of Technology and Management (2022–2023)** under the guidance of **Prof. Chandraprakash Zode**, by Aniket Anil Sherigar, Athang Deshbhratar, Chinmay Yeole, and Suyash Satam.
