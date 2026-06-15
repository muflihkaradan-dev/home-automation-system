# Home Automation System

## Project Overview

This project is a Home Automation System developed using the LPC2129 microcontroller. The objective of the project is to control household appliances through a smartphone using Bluetooth communication. The system also provides a manual control mode, allowing appliances to be operated directly through hardware switches when required.

The project demonstrates the use of UART communication, external interrupts, GPIO control, and relay-based appliance switching in an embedded environment.

## Features

* Smartphone-based appliance control using Bluetooth
* Manual control mode using physical switches
* Mode selection between Bluetooth and Manual operation
* Light control
* Fan control
* UART interrupt-based Bluetooth communication
* External interrupt-based switch handling
* Single active mode operation

## Hardware Components

* LPC2129 Microcontroller
* HC-05 Bluetooth Module
* Relay Module
* Fan
* Light/Bulb
* Push Buttons/Switches
* Power Supply

## Software Tools

* Embedded C
* Keil uVision
* Proteus Design Suite

## Working Principle

### Bluetooth Mode

Bluetooth mode is the default operating mode. Commands are transmitted from a smartphone to the HC-05 Bluetooth module. The microcontroller receives the commands through UART and controls the connected appliances accordingly.

### Manual Mode

In manual mode, Bluetooth control is disabled. The user can operate appliances directly using hardware switches connected to external interrupt pins.

Only one mode can be active at a time.

## Demonstration

### Proteus Circuit Diagram

The complete system was designed and verified using Proteus simulation.

### Hardware Implementation

The project was also implemented and tested on actual hardware using the LPC2129 development board and HC-05 Bluetooth module.

### Simulation Video

A demonstration video of the Proteus simulation is included in this repository.


