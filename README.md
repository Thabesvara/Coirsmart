# CoirSmart
### An IoT-Based Intelligent Control System for Coir Spinning Machines

CoirSmart is a one-year industry-based project focused on modernizing conventional coir spinning machines through real-time sensing, embedded processing, IoT connectivity, automation, and energy recovery.

The system integrates multiple sensors, microcontrollers, and a cloud-connected web dashboard to monitor important production parameters such as yarn thickness, length, weight, runage, and machine speed. It also incorporates a power generation system to recover energy from the spinning machine's mechanical rotation.

The ultimate goal is to develop a smart, connected, partially self-powered, and intelligent coir spinning system that improves production monitoring, yarn quality, and operational efficiency.

---

## Project Objectives

- Monitor yarn thickness and length in real time.
- Measure the weight of produced coir.
- Calculate yarn runage using measured length and weight.
- Monitor the rotational speed of the spinning machine.
- Enable real-time data monitoring through an IoT-based web dashboard.
- Provide a provision for motor-speed control.
- Generate and store electrical energy from the mechanical rotation of the spinning machine.
- Reduce manual intervention, production wastage, and monitoring effort.

---

## System Architecture

CoirSmart consists of two major subsystems:

**1. Monitoring, Processing and IoT System**

```text
Coir Spinning Machine
        |
        v
      Sensors
        |
        v
 STM32 Nucleo-F446RE
        |
       UART
        |
        v
      ESP32
        |
       APIs
        |
        v
  Cloud / Server
        |
        v
   Web Dashboard
```

**2. Energy Harvesting System**

```text
Spinning Machine Rotation
        |
        v
    GT2 Pulley
     and Belt
        |
        v
   RS-775 DC Motor
    (Generator)
        |
        v
     Rectifier
        |
        v
 Filtering Capacitor
        |
        v
 LM2596 Buck Converter
        |
        v
  18650 Li-ion Battery
```

---

## Project Development Phases

### Phase 1 – Yarn Thickness and Length Measurement

Phase 1 focused on developing and validating two important production measurement modules.

**Yarn Thickness Measurement**

- Uses two VL53L0X Time-of-Flight (ToF) sensors.
- Measures yarn thickness without physical contact.
- Provides sensor-based thickness monitoring.

**Yarn Length Measurement**

- Uses a rotary encoder coupled to a measuring roller.
- Measures the length of produced yarn based on roller rotation.
- Enables continuous length measurement during production.

### Phase 2 – Production Monitoring, IoT Integration and Energy Harvesting

Phase 2 expands the system by integrating additional production parameters, embedded processing, IoT communication, and energy recovery.

**1. Weight Measurement**

- Uses four 50-kg load cells.
- HX711 load-cell amplifier module is used for signal acquisition.
- Measures the weight of the produced coir.

**2. Runage Calculation**

- Uses the measured yarn length and weight.
- Calculates runage, representing the amount of yarn produced per unit weight.
- Helps evaluate yarn quality.

**3. Machine Speed Monitoring**

- Uses an L393 IR sensor for rotational speed monitoring.
- Monitors the spinning machine's rotational speed.
- Provides information required to maintain the desired spinning speed.

**4. Embedded Processing and IoT Communication**

- STM32 Nucleo-F446RE handles sensor data acquisition, filtering, calculations, and control operations.
- Processed data is transmitted to the ESP32 through UART communication.
- ESP32 acts as the IoT gateway.
- APIs are used to communicate with the cloud/server and web dashboard.

**5. Web Dashboard**

The web dashboard provides real-time monitoring of:

- Yarn thickness
- Yarn length
- Produced weight
- Runage
- Machine rotational speed

It also provides a provision for motor-speed control.

**6. Energy Harvesting System**

- Uses an RS-775 DC motor as a generator.
- Mechanically couples the generator to the spinning mechanism using a GT2 timing pulley and belt.
- Generated electrical energy passes through a rectifier and filtering capacitor.
- An LM2596 buck converter regulates the output voltage.
- Energy is stored in an 18650 lithium-ion battery.
- Stored energy is intended for low-power applications such as sensors, microcontrollers, and emergency lighting.

---

## Hardware Components

| Component | Application |
|---|---|
| STM32 Nucleo-F446RE | Main embedded processing and control |
| ESP32 | IoT gateway and wireless communication |
| VL53L0X ToF Sensors × 2 | Non-contact yarn thickness measurement |
| Rotary Encoder | Yarn length measurement |
| 50-kg Load Cells × 4 | Weight measurement |
| HX711 Module | Load-cell signal acquisition |
| L393 IR Sensor | Machine speed monitoring |
| RS-775 DC Motor | Energy generation |
| GT2 Pulley and Belt | Mechanical coupling for generator |
| Rectifier | AC-to-DC conversion |
| Filtering Capacitor | Output voltage filtering |
| LM2596 Buck Converter | Voltage regulation |
| 18650 Li-ion Battery | Energy storage |

---

## Technologies and Tools

- **Embedded Systems:** STM32, ESP32
- **Communication:** UART
- **Sensing:** Time-of-Flight Sensors, Rotary Encoder, Load Cells, IR Sensor
- **IoT Integration:** APIs, Cloud/Server Communication
- **Monitoring:** Web Dashboard
- **Energy Harvesting:** DC Generator, Rectification, Voltage Regulation, Battery Storage

---

## Expected Outcomes

- Real-time monitoring of important coir yarn production parameters.
- Improved visibility into yarn thickness, length, weight, runage, and machine speed.
- Reduced dependency on manual production monitoring.
- A foundation for automated motor-speed control.
- Recovery and storage of electrical energy from machine rotation.
- A scalable platform for future automation and predictive analysis.

---

## Future Scope

- Closed-loop automatic motor-speed control.
- Advanced yarn quality analysis.
- Predictive maintenance using production and machine data.
- Improved energy harvesting and power management.
- Expanded cloud-based production analytics.

---

## Project Vision

CoirSmart aims to transform conventional coir spinning machines into smart, connected, partially self-powered systems by combining embedded electronics, intelligent sensing, IoT technologies, automation, and energy harvesting.

The project provides a foundation for improving yarn quality, reducing production wastage, enabling real-time monitoring, and supporting the modernization of the coir manufacturing industry.

---

## Project Recognition

CoirSmart received the following recognitions:

- **Sri Murugesa Gounder Ramathal Memorial Award – CIT Institute Day 2025–2026:** Awarded **Best Project Team** for *CoirSmart – An IoT-Based Intelligent Control System for Coir Spinning Machines*.
- **Best Industry Impact Award – Hack To Impact '26:** Recognized for the project's industry relevance and practical impact.

---


## Project Team

Developed as an industry-based project by Electronics and Communication Engineering students of Coimbatore Institute of Technology (CIT), in collaboration with CICT Bengaluru.

**Project Supervisor:** Ms. S. Bala Dhanalakshmi, M.E.


## Team and Contributions

| Team Member | Role and Responsibilities |
|---|---|
| **Thabesvara A** | Embedded System Development, STM32 Firmware, ESP32 Communication and IoT Integration |
| **Kumaravel M J** | Sensor Interfacing, Data Acquisition and Production Parameter Measurement |
| **Mukunth Kumar** | Hardware Design, Component Assembly, Sensor Integration and System Testing |
| **Santha Kumar** | System Architecture, Hardware Integration, Motor Control and Technical Support |

**Project Supervisor:** Ms. S. Bala Dhanalakshmi, M.E.


---

*CoirSmart – Making Traditional Coir Spinning Smarter, Connected and Sustainable.*
