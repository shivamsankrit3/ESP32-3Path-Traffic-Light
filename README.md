# Traffic Light Controller — 3-Path Intelligent Signal System (ESP32, Without 7-Segment Display)

**Course:** L&T EduTech — Embedded Computing Principles  
**Platform:** ESP32 DevKit (38-Pin) | Arduino IDE 2.3.10  
**Full Project Report (PDF):** [`docs/ESP32_3Path_Traffic_Light_Project_Report.pdf`](docs/ESP32_3Path_Traffic_Light_Project_Report.pdf)  
**Prototype Demo Video:** [Watch Demo Video on Google Drive](https://drive.google.com/file/d/15SKpSNR0ZQthXcrrzWQdLTI4_JEHq3Nd/view?usp=sharing)

---

## Submitted By

| Student Name | Admission Number |
| :--- | :--- |
| Jatin | 25SECE1030018 |
| Krish Kumar | 25SECE1030014 |
| Rishabh Asthana | 25SECE1030011 |
| Shivam Kumar | 25SECE1030030 |

---

## 1. Problem Statement
Urban three-way intersections often suffer from traffic congestion, driver confusion, and collision risks when signal timings are inconsistent or manually operated. An automated, microcontroller-driven 3-path traffic light controller is required to enforce strict mutual exclusion—allowing only one path to receive a Green signal at any instant—while providing a Yellow transition warning and a 1-second All-Red safety clearance buffer between opposing traffic flows.

## 2. Scope of the Solution
- Controls a **3-path traffic intersection** using 9 LEDs (3 Red, 3 Yellow, 3 Green) driven by an **ESP32 DevKit (38-pin)**.
- Implements an automated, conflict-free finite-state cycle: **10 s Green → 3 s Yellow → 1 s All-Red Clearance** per path (**42 s** full cycle).
- Omits the optional 7-segment display module per project guidelines and streams real-time phase status and per-second countdown telemetry over UART at **115200 baud**.
- Uses **left-side contiguous GPIO routing** (`G4, G16, G17, G5, G18, G19, G21, G22, G23`) with **220 Ω current-limiting resistors** for clean breadboard assembly and 2-layer PCB fabrication.

## 3. Repository Contents
```text
ESP32-3Path-Traffic-Light/
├── README.md                                        # Project overview & documentation
├── code/
│   └── traffic_light_3paths.ino                     # Verified ESP32 Arduino sketch
├── simulation/
│   ├── diagram.json                                 # Wokwi ESP32 3-path circuit simulation
│   └── wokwi.toml                                   # Wokwi project configuration
├── gerber/
│   ├── TrafficLight_ESP32-F_Cu.gtl                  # Top Copper
│   ├── TrafficLight_ESP32-B_Cu.gbl                  # Bottom Copper (GND bus)
│   ├── TrafficLight_ESP32-F_Mask.gts                # Top Solder Mask
│   ├── TrafficLight_ESP32-B_Mask.gbs                # Bottom Solder Mask
│   ├── TrafficLight_ESP32-F_SilkS.gto               # Top Silkscreen
│   ├── TrafficLight_ESP32-Edge_Cuts.gm1             # 85 mm × 60 mm Board Outline
│   ├── TrafficLight_ESP32.drl                       # Excellon NC Drill File
│   └── TrafficLight_ESP32_Gerber.zip                # Fabrication-ready Gerber archive
└── docs/
    └── ESP32_3Path_Traffic_Light_Project_Report.pdf # Complete 12-section B&W academic report
```

## 4. GPIO Pinout & Hardware Mapping

| Intersection Path | Red LED GPIO | Yellow LED GPIO | Green LED GPIO | Current-Limiting Resistor | Cathode Return |
| :--- | :---: | :---: | :---: | :---: | :---: |
| Path 1 | `GPIO 4` | `GPIO 16` | `GPIO 17` | 3 × 220 Ω (1/4 W) | Common `GND` |
| Path 2 | `GPIO 5` | `GPIO 18` | `GPIO 19` | 3 × 220 Ω (1/4 W) | Common `GND` |
| Path 3 | `GPIO 21` | `GPIO 22` | `GPIO 23` | 3 × 220 Ω (1/4 W) | Common `GND` |

## 5. Timing Sequence (42-Second Full Cycle)

| Phase | Time Window | Duration | Path 1 | Path 2 | Path 3 | Safety Purpose |
| :---: | :---: | :---: | :---: | :---: | :---: | :--- |
| 1 | `0 – 10 s` | 10 s | **GREEN** | RED | RED | Path 1 traffic flow |
| 2 | `10 – 13 s` | 3 s | **YELLOW** | RED | RED | Path 1 stop warning |
| 3 | `13 – 14 s` | 1 s | **RED** | **RED** | **RED** | All-Red clearance buffer |
| 4 | `14 – 24 s` | 10 s | RED | **GREEN** | RED | Path 2 traffic flow |
| 5 | `24 – 27 s` | 3 s | RED | **YELLOW** | RED | Path 2 stop warning |
| 6 | `27 – 28 s` | 1 s | **RED** | **RED** | **RED** | All-Red clearance buffer |
| 7 | `28 – 38 s` | 10 s | RED | RED | **GREEN** | Path 3 traffic flow |
| 8 | `38 – 41 s` | 3 s | RED | RED | **YELLOW** | Path 3 stop warning |
| 9 | `41 – 42 s` | 1 s | **RED** | **RED** | **RED** | All-Red clearance buffer |

## 6. Running the Wokwi Simulation
1. Open [Wokwi ESP32 Simulator](https://wokwi.com/projects/new/esp32).
2. Copy [`code/traffic_light_3paths.ino`](code/traffic_light_3paths.ino) into `sketch.ino`.
3. Copy [`simulation/diagram.json`](simulation/diagram.json) into `diagram.json`.
4. Click **Start Simulation** and observe all 9 LEDs alongside the 115200 baud Serial Monitor output.

## 7. PCB Layout & Gerber Files
The 2-layer FR-4 PCB layout (`85 mm × 60 mm`, 1.6 mm thickness, 1 oz copper) and full RS-274X fabrication files are included in [`gerber/`](gerber/) and packaged as [`gerber/TrafficLight_ESP32_Gerber.zip`](gerber/TrafficLight_ESP32_Gerber.zip).

## 8. Video of the Demo (Prototype)
- **Prototype Demo Video (Google Drive):** https://drive.google.com/file/d/15SKpSNR0ZQthXcrrzWQdLTI4_JEHq3Nd/view?usp=sharing

## 9. References
1. Espressif Systems, *ESP32 Technical Reference Manual* & *ESP32-WROOM-32 Datasheet*.
2. Espressif Systems, *Arduino-ESP32 Official Documentation*.
3. Arduino SA, *Arduino IDE 2.x Documentation & Language Reference*.
4. Wokwi, *ESP32 Online Hardware Simulator Documentation*.
5. Ucamco, *The Gerber Layer Format Specification (RS-274X)*.
6. L&T EduTech, *Embedded Computing Principles — Project Documentation and Submission Guidelines*.
