# 2-DoF Robotic Drawing Arm

A two-degree-of-freedom robotic drawing system that uses inverse kinematics and coordinated servo motor movements to draw predefined geometric patterns on a flat surface.

## Overview

The **2-DoF Robotic Drawing Robot** is a robotics project designed to demonstrate the practical application of inverse kinematics in robotic arm movement.

The system consists of two servo motors connected through a two-link mechanical structure. By calculating the required joint angles from Cartesian coordinates, the robot positions its drawing mechanism to trace predefined shapes.

The project includes two implementations: one that draws patterns selected through push buttons, and another that follows predefined coordinate paths to draw shapes such as stars and hexagons.

## Key Features

- **2-DoF Robotic Arm:** Two servo motors control the movement of the drawing mechanism.
- **Inverse Kinematics:** Converts Cartesian coordinates (X, Y) into joint angles.
- **Automated Drawing:** Draws predefined geometric patterns.
- **Button-Based Selection:** Selects drawing patterns using three push buttons.
- **Coordinate-Based Movement:** Follows a sequence of predefined points to generate shapes.
- **Serial Monitoring:** Displays calculated joint angles and movement information.
- **Workspace-Based Positioning:** Uses link-length constraints to determine reachable positions.

## Hardware Components

| Component | Purpose |
|---|---|
| Arduino-compatible microcontroller | Main control unit |
| Servo Motors (2) | Control the two robotic joints |
| Mechanical Links (2) | Form the robotic arm structure |
| Push Buttons (3) | Select drawing patterns |
| Drawing Mechanism | Performs drawing on a flat surface |
| External Power Supply | Supplies power to the servo motors |

## Software & Technologies

- **Programming Language:** C/C++
- **Development Environment:** Arduino IDE
- **Microcontroller Platform:** Arduino-compatible board
- **Motor Control:** Servo motor control
- **Robotics Concept:** Inverse Kinematics
- **Mathematics:** Trigonometry and Cartesian coordinate geometry
- **Libraries:**
  - Servo.h
  - math.h

## System Architecture

The system consists of three main modules:

### 1. Input Module
Three push buttons allow the user to select predefined drawing patterns in the button-controlled implementation.

### 2. Inverse Kinematics Module
The controller receives a target Cartesian coordinate and calculates the corresponding joint angles using the geometric relationship between the two links.

### 3. Motion Control Module
The calculated joint angles are converted into servo commands. The two motors move together to position the drawing mechanism at the desired coordinates.

## Working Principle

### Inverse Kinematics

The robotic arm uses two links of equal length to reach a target point in a two-dimensional workspace.

For a target coordinate \((x,y)\), the distance from the origin is:

\[
r^2=x^2+y^2
\]

Using the cosine rule:

\[
\cos(\theta_2)=
\frac{x^2+y^2-L_1^2-L_2^2}
{2L_1L_2}
\]

The second joint angle is calculated as:

\[
\theta_2=\cos^{-1}(\cos(\theta_2))
\]

The first joint angle is:

\[
\theta_1=
\tan^{-1}\left(\frac{y}{x}\right)
-
\tan^{-1}\left(
\frac{L_2\sin(\theta_2)}
{L_1+L_2\cos(\theta_2)}
\right)
\]

The calculated angles are converted from radians to degrees before being sent to the servo motors.

The implementation uses geometric constraints to check whether the requested coordinate is within the arm's reachable workspace.

### Implementation 1: Button-Controlled Drawing

The first implementation uses three push buttons connected to the microcontroller.

| Button | Drawing Pattern |
|---|---|
| Button 1 | Triangle |
| Button 2 | Arrow |
| Button 3 | Boat |

When a button is pressed:
1. The microcontroller detects the button press.
2. The corresponding drawing function is executed.
3. The target coordinates are processed using inverse kinematics.
4. Both servo motors move to the calculated positions.
5. The drawing mechanism traces the selected pattern.

### Implementation 2: Coordinate-Based Drawing

The second implementation follows predefined arrays of X and Y coordinates.

It includes:
- Star drawing sequence.
- Hexagon drawing sequence.
- Automated coordinate-to-angle conversion.
- Sequential servo movement with configurable delays.

The robot continuously executes the predefined drawing sequences.

## Repository Structure

```text
2-DoF_ROBOT/
│
├── 01_drawing_robot.ino
│   └── Button-controlled geometric drawing
│
├── drawing robot.txt
│   └── Coordinate-based drawing implementation
│
└── README.md
```

## Getting Started

### Prerequisites

- Arduino IDE
- Arduino-compatible microcontroller
- Two servo motors
- Mechanical robotic arm structure
- Suitable power supply
- Push buttons (for the first implementation)

### Clone the Repository

```bash
git clone https://github.com/Saksham62/2-DoF_ROBOT.git
```

Navigate to the project directory:

```bash
cd 2-DoF_ROBOT
```

### Uploading the Program

**For button-controlled drawing:**

1. Open `01_drawing_robot.ino` in Arduino IDE.
2. Select the appropriate development board.
3. Connect the two servo motors to pins 10 and 11.
4. Connect the three push buttons to pins 2, 3 and 4.
5. Upload the program.

**For coordinate-based drawing:**

1. Open `drawing robot.txt`.
2. Save it as an Arduino `.ino` sketch.
3. Select the appropriate development board.
4. Connect the two servo motors to pins 11 and 10.
5. Upload the program.

**Note:** The servo motors should use a suitable external power supply. Ensure the microcontroller and servo supply share a common ground.

## Future Improvements

- Add real-time manual control using a joystick.
- Implement smooth trajectory interpolation.
- Support user-defined drawing patterns.
- Develop a PC-based interface for uploading custom shapes.
- Improve workspace visualization.
- Add pen lifting and lowering mechanisms.
- Implement collision avoidance and joint-limit protection.
- Explore forward kinematics and workspace analysis.

## Learning Outcomes

This project provided practical experience in:

- Fundamentals of robotic manipulators.
- Two-degree-of-freedom robotic arm design.
- Inverse kinematics and trigonometric calculations.
- Cartesian coordinate-based motion planning.
- Servo motor interfacing and control.
- Embedded C/C++ programming.
- Geometric workspace analysis.
- Automated drawing and trajectory generation.

## Author

**Saksham**

Electronics and Communication Engineering Student

GitHub: [@Saksham62](https://github.com/Saksham62)

---

*An exploration of robotics, mathematical modelling, inverse kinematics, and embedded system control.*
