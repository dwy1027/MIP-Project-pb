# MIP-Project-pb

University course (classroom) project: HC-SR04 ultrasonic distance measurement on an NXP FRDM-MCXA153 board.

## English summary

This is a university course (classroom) project. The repository contains an MCUXpresso project for the FRDM-MCXA153. The firmware triggers an HC-SR04 sensor on P2_5, measures the echo pulse on P2_4 with GPIO2 interrupts and CTIMER1, converts the pulse width to centimetres, and prints the result on the debug UART. The firmware was flashed and tested on the board and works. The lid open/close routine sketched in the original comments is unfinished because no actuator pin is configured.

## What it does

The application:

1. Sends a 10 µs trigger pulse to the HC-SR04.
2. Times the echo pulse with CTIMER1, using rising and falling edges on GPIO2.
3. Converts the pulse width to centimetres with `distance_cm = (pulse_s * 34300) / 2`.
4. Prints the distance, or `timeout` if no echo completes within about 38 ms.
5. Repeats about every 60 ms.

A 15 cm threshold is present in the source. The original comments describe opening a bin lid below that threshold and closing it after the object leaves. That actuator routine is unfinished.

## Hardware and pins

| Signal | MCU pin | Role |
| --- | --- | --- |
| HC-SR04 Trigger | P2_5 / GPIO2 pin 5 | Output |
| HC-SR04 Echo | P2_4 / GPIO2 pin 4 | Input, GPIO2 interrupt |
| Debug UART | LPUART0, P0_2 RX / P0_3 TX | 115200 baud |

Target board: FRDM-MCXA153 (`MCXA153VLH`).

## Software

- C firmware using the MCUXpresso SDK drivers for GPIO, CTIMER, clock, and the debug console
- MCUXpresso IDE project files under `MCXA153_Project/`
- NXP SDK / CMSIS sources shipped with the project (BSD-3-Clause)

## Build and run

1. Install MCUXpresso IDE and the FRDM-MCXA153 SDK.
2. Import `MCXA153_Project` as an existing Eclipse/MCUXpresso project.
3. Build the Debug configuration. MCUXpresso generates the `Debug/` makefile and linker scripts.
4. Connect the HC-SR04 trigger and echo pins as in the table above, then flash and run on the board.
5. Open a serial terminal at 115200 baud to read the distance log.

This tree no longer includes a prebuilt `Debug/` directory. A command-line build needs the MCUXpresso-generated makefile from a local IDE build.

## Status

- This is a university course (classroom) project.
- Distance measurement: implemented in `MCXA153_Project/source/MCXA153_Project.c`. The firmware was flashed and tested on the FRDM-MCXA153 board and works.
- Bin/lid open-close routine: unfinished. No servo or motor pin is configured.
- Generated `BOARD_InitBootClocks()` is empty; `main` applies `BOARD_BootClockFRO12M()` and attaches FRO12M to CTIMER1.

## Repository layout

```
MCXA153_Project/     MCUXpresso project and firmware sources
README.md            This file
.gitignore           IDE metadata and build outputs
```
