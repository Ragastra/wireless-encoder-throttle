# Snootlab Encoder Remote Controller

**Date:** February 21, 2026  
**Author:** Team Antipodes, Terra Nova High School FIRST Tech Challenge team #4529 (Jishnu Bagchi: Reviewer and Editing Engineer)

## Overview
Arduino-based wireless remote controller using a Snootlab rotary encoder for maglev vehicle throttle control.

## File
**snootlabEncoder_20260221.ino** - Remote transmitter for maglev motor controller.

## Hardware Components
- Arduino Uno R3
- Official Arduino Wireless Proto Shield
- Digi International XBee Series 1
- Snootlab Encoder Board

## Wiring Configuration

**Encoder Connections:**
- GND → GND (ground, 2 connections)
- CHA → Digital Pin 9
- CHB → Digital Pin 8
- SWI → Digital Pin 7
- Vcc → 5V (logic power)

**Onboard LED:**
- Pin 13 (built-in LED for throttle indication)

## Features

### Rotary Encoder Input
- Clockwise rotation: Increase speed
- Counter-clockwise rotation: Decrease speed
- Speed increment: ±15 per click
- Throttle range: -5 to +5 (11 positions)

### Push Button
- Emergency brake function
- Sends brake command (value: 100)
- Resets throttle to 0

### Visual Feedback
- Onboard LED blinks to indicate current throttle setting
- Number of blinks = absolute throttle value
- Blink interval: 200ms
- Pause between sets: 1000ms

## Operation

**Encoder States:**
The encoder provides quadrature output on channels A and B:
- Rest position: A=1, B=1
- Left turn sequence: A=1,B=0 → A=0,B=0 → A=0,B=1 → A=1,B=1
- Right turn sequence: A=0,B=1 → A=0,B=0 → A=1,B=0 → A=1,B=1

**Debouncing:**
- Reads 8 consecutive values to confirm click completion
- Prevents multiple increments from single click
- Filters errant readings during rotation

## Wireless Communication
- Protocol: XBee Series 1
- Baud rate: 9600
- Data format: Single byte (signed integer)
- Throttle values: -5 to +5
- Brake command: 100

## Usage
1. Power on remote controller
2. Rotate encoder clockwise to increase forward speed
3. Rotate encoder counter-clockwise to decrease speed (or increase reverse)
4. Press encoder button for emergency brake
5. LED blinks indicate current throttle setting

## Technical Details
- Maximum throttle: ±5 (configurable via throttleMax constant)
- Speed change per click: 15 (adjustable)
- Brake number: 100 (special command value)
- Serial transmission on throttle change only (reduces wireless traffic)

## Notes
- Designed to work with maglevDrive_20260221.ino controller
- Demonstrated at 2013 Bay Area Maker Faire
- Reliable encoder reading algorithm handles mechanical bounce
- LED feedback useful for troubleshooting wireless transmission
