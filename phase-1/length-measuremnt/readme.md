# Yarn Length Measurement

## Overview

The CoirSmart system measures the length of yarn produced using a rotary encoder mechanically coupled to a measuring roller.

As the yarn passes through the measuring roller, the roller rotates. The rotary encoder generates pulses corresponding to the rotation of the roller.

The STM32 Nucleo-F446RE counts and processes these pulses to determine the produced yarn length.

## Objective

* Measure yarn length continuously.
* Convert encoder pulses into physical length.
* Provide real-time production-length information.
* Provide length data for runage calculation.

## Hardware

* Rotary encoder
* Measuring roller
* STM32 Nucleo-F446RE
* Mechanical coupling
* Coir yarn

## Working Principle

```text
Yarn
 ↓
Measuring Roller
 ↓
Rotary Encoder
 ↓
Encoder Pulses
 ↓
STM32
 ↓
Pulse Counting
 ↓
Length Calculation
 ↓
Yarn Length
```

## Length Calculation

For a roller with circumference `C` and an encoder producing `PPR` pulses per revolution:

```text
Distance per pulse = C / PPR
```

Therefore:

```text
Length = Number of Pulses × C / PPR
```

For a roller diameter `D`:

```text
C = πD
```

Hence:

```text
Length = Number of Pulses × πD / PPR
```

The actual encoder resolution and roller diameter must be taken from the CoirSmart hardware.

## Calibration

The encoder-based length measurement must be calibrated against a known physical length.

## Testing

Testing should compare calculated length with a known reference length.

## Future Improvements

* Improved roller design
* Compensation for mechanical slip
* Higher-resolution encoder
* Automatic length calibration
* Production-rate calculation

