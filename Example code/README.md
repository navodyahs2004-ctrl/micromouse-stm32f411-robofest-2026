# MicroMouse Component Test Codes

This repository contains Arduino IDE test codes for checking each main component of the STM32F411 MicroMouse robot one by one.

These codes are not the final complete maze-solving robot program. They are used to test, calibrate, and verify individual parts such as motors, IR sensors, encoders, and MPU6050 gyro before combining everything into the final MicroMouse firmware.

## Project Purpose

The purpose of this repository is to test each MicroMouse hardware component separately and confirm that every module works correctly before implementing full maze navigation.

Main testing areas:

* Motor driver and DC motors
* MPU6050 gyro-based turning
* IR wall sensor raw data
* IR wall distance measurement
* Four-sensor wall detection
* Encoder pulse counting
* Forward movement tests
* Basic movement patterns such as forward, turn, and zig-zag motion

## Hardware Used

* STM32F411CEU6 Black Pill
* TB6612FNG motor driver
* N20 encoder motors
* MPU6050 IMU
* 4 IR wall sensors
* 2S battery power system
* Arduino IDE with STM32 board support

## File Descriptions

| File Name                                   | Description                                                                                                       |
| ------------------------------------------- | ----------------------------------------------------------------------------------------------------------------- |
| `GO_forward.ino`                            | Basic motor test code. Used to check whether both motors move forward correctly using the TB6612FNG motor driver. |
| `Turn_code.ino`                             | Gyro-based turning test code using the MPU6050. Used to test accurate left and right 90-degree turns.             |
| `micromouse_turn_then_forward_added(1).ino` | Combined turn and forward movement test. Used to check whether the robot can turn and then move forward.          |
| `zig_zag.ino`                               | Basic zig-zag path test. Used to check repeated forward movement with left and right turns.                       |
| `IR_raw_data.ino`                           | IR sensor raw ADC value test. Used to collect real raw sensor values for calibration.                             |
| `frount_sensor.ino`                         | Front sensor distance conversion test. Uses calibrated raw values to show distance in centimeters.                |
| `4_IR_sensor_data.ino`                      | Displays distance readings from all four IR sensors clearly in the Serial Monitor.                                |
| `only_frount_detect.ino`                    | Front wall detection test. The robot moves forward until a front wall is detected, then performs a turn.          |
| `Encorder_count.ino`                        | Encoder pulse counting test. Used to measure motor encoder counts for accurate distance calibration.              |

## Current Status

This repository is still under development. More test codes, calibration data, wiring diagrams, and final movement logic will be added step by step.

## Notes

These codes are written mainly for testing and debugging individual MicroMouse components. Some values such as PWM speed, turn angle, IR thresholds, and encoder counts must be adjusted according to the real robot hardware.

## Author

MicroMouse robot project for SLIIT ROBOFEST 2026 University Category.
