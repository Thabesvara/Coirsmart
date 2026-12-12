# Yarn Thickness Measurement

## Overview

The CoirSmart system incorporates a non-contact yarn thickness measurement module based on two VL53L0X Time-of-Flight (ToF) sensors.

The objective of this module is to continuously monitor the thickness of the coir yarn during spinning without physically contacting the yarn.

The two sensors are positioned around the yarn and provide distance measurements to the yarn surface. These measurements are acquired and processed by the STM32 Nucleo-F446RE.

## Objective

The main objectives of the thickness measurement module are:

* Perform non-contact yarn thickness measurement.
* Obtain real-time thickness information.
* Minimize mechanical interference with the yarn.
* Provide thickness data for production monitoring.
* Provide a parameter that can be used for future yarn-quality analysis and automatic control.

## Hardware

* 2 × VL53L0X Time-of-Flight sensors
* STM32 Nucleo-F446RE
* Coir yarn
* Yarn positioning/measuring arrangement
* Suitable regulated power supply

## Measurement Principle

The VL53L0X is a Time-of-Flight ranging sensor. It determines distance by measuring the time taken by emitted infrared light to travel to a target and return to the sensor.

Two sensors are positioned on opposite sides of the yarn.

```text
        VL53L0X-1
             │
             │ d1
             ▼
          ┌─────┐
          │ YARN│
          └─────┘
             ▲
             │ d2
             │
        VL53L0X-2
```

The sensor distances are processed by the STM32 to determine the yarn thickness based on the actual mechanical geometry of the measurement arrangement.

## System Flow

```text
VL53L0X Sensor 1
       │
       ├──────────────┐
       │              │
       ▼              ▼
Distance 1        Distance 2
       │              │
       └──────┬───────┘
              ▼
           STM32
              │
              ▼
       Data Processing
              │
              ▼
     Thickness Calculation
              │
              ▼
       Thickness Output
```

## Communication

The VL53L0X sensors communicate with the STM32 through the I²C interface.

Typical I²C communication uses:

* SDA – Serial Data
* SCL – Serial Clock
* GND – Common ground
* VCC – Sensor supply

The actual electrical configuration must match the hardware implementation.

## Typical Sensor Information

The VL53L0X is a compact ToF ranging sensor from STMicroelectronics.

Typical/reference characteristics include:

* Measurement technology: Time-of-Flight
* Optical source: Infrared VCSEL
* Interface: I²C
* Default I²C address: 0x29
* Maximum ranging capability: approximately 2 m under suitable conditions
* Supply: approximately 2.6–3.5 V for the sensor device

The practical measurement range and accuracy depend on target properties, ambient conditions, configuration and mechanical arrangement.

## Calibration

The thickness measurement system must be calibrated against known reference measurements.

The calibration procedure is documented in:

`Calibration/Calibration-Procedure.md`

## Testing

Testing should compare the sensor-based thickness measurement with an independent reference measurement.

Actual experimental results will be added after testing.

## Current Status

The thickness measurement module was developed as part of Phase 1 of CoirSmart.

## Future Improvements

* Improved sensor alignment
* Automated calibration
* Advanced filtering
* Statistical yarn-quality analysis
* Continuous thickness monitoring
* Integration with automatic machine-speed control

