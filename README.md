# 🚦 Smart Traffic Light Control System (STM32F103)

![Language](https://img.shields.io/badge/Language-C-blue.svg)
![MCU](https://img.shields.io/badge/MCU-STM32F103C6-blue.svg)
![Architecture](https://img.shields.io/badge/Architecture-Bare--metal%20Super--loop-1f6feb.svg)
![Scheduler](https://img.shields.io/badge/Scheduler-Cooperative-orange.svg)
![Toolchain](https://img.shields.io/badge/IDE-STM32CubeIDE-green.svg)

## 📖 Project Overview
This project implements a **two-road traffic light controller** on **STM32F103** with a deterministic bare-metal design.

The firmware combines:
- **Cooperative scheduler + timer interrupt** for predictable task timing
- **Finite State Machines (FSMs)** for automatic, configuration, and manual modes
- **4-digit 7-segment multiplexing** to display active mode and countdown time
- **3-button user interface** with software debouncing for robust mode switching and parameter tuning

The system is suitable for embedded control coursework and real-time firmware practice with clear module separation.

---

## 🏗️ System Architecture

The application is organized into independent modules executed by a cooperative scheduler:

### 1. Core Runtime (Scheduler + Tick)
- `TIM2` generates periodic interrupts.
- In interrupt context, the system only calls `SCH_Update()` to keep ISR short and deterministic.
- In main super-loop, `SCH_Dispatch_Tasks()` executes ready tasks one by one.

### 2. Traffic Control FSMs
- **Automatic Mode (`MODE_NORMAL`)**:
  - Runs a 4-state light sequence for two roads:
    - `R1G2` → `R1Y2` → `G1R2` → `Y1R2`
  - Countdown values are shown on the 7-segment display.
- **Configuration Modes (`MODE_MODIFY_RED/YELLOW/GREEN`)**:
  - Entered by Button 1 (mode cycling).
  - Button 2 increases selected duration (1..9).
  - Button 3 confirms new timing value.
  - Selected color LEDs blink for visual feedback.
- **Manual Mode (`MODE_MANUAL`)**:
  - Button 2 toggles between two manual traffic phases.

### 3. Human Interface Layer
- **Buttons**: 3 GPIO inputs with debouncing and edge-detection press flags.
- **Display**: 4-digit multiplexed 7-segment (`scan7SEG`) with shared segment lines and per-digit enable pins.
- **Traffic Outputs**: GPIO control for 12 LEDs (Red/Yellow/Green × 4 directions).

---

## ⚙️ Operating Modes

| Mode | Value | Description |
| :--- | :---: | :--- |
| Normal | `1` | Automatic traffic cycle with countdown display |
| Modify Red | `2` | Edit red-light duration |
| Modify Yellow | `3` | Edit yellow-light duration |
| Modify Green | `4` | Edit green-light duration |
| Manual | `5` | Manually toggle traffic phases |

Default durations:
- Red: `5`
- Yellow: `2`
- Green: `3`

---

## 🔌 Pin Mapping (STM32F103)

### Buttons
| Function | Pin |
| :--- | :--- |
| Button 1 | `PB0` |
| Button 2 | `PB1` |
| Button 3 | `PB2` |

### 7-Segment (Shared Lines)
| Signal | Pin |
| :--- | :--- |
| `a b c d e f g` | `PA0 PA1 PA2 PA3 PA4 PA5 PA6` |
| `EN0 EN1 EN2 EN3` | `PA7 PA8 PA9 PA10` |

### Traffic LEDs
| Group | Pins |
| :--- | :--- |
| Road 1 (`red1 yellow1 green1`) | `PB3 PB4 PB5` |
| Road 2 (`red2 yellow2 green2`) | `PB6 PB7 PB8` |
| Road 3 (`red3 yellow3 green3`) | `PB9 PB10 PB11` |
| Road 4 (`red4 yellow4 green4`) | `PB12 PB13 PB14` |

---

## 🧩 Software Modules

- `Core/Src/main.c`: System init, task registration, `TIM2` callback hook
- `Core/Src/scheduler.c`: Cooperative scheduler implementation
- `Core/Src/fsm_automatic.c`: Automatic traffic sequence FSM
- `Core/Src/fsm_config.c`: Mode switching and timing configuration logic
- `Core/Src/fsm_manual.c`: Manual phase control FSM
- `Core/Src/button.c`: Debounce + press event detection
- `Core/Src/7_segment.c`: 4-digit multiplex scanning
- `Core/Src/traffic_light.c`: GPIO-level traffic light driver
- `Core/Src/global.c`: Shared state and default parameters

---

## 🚀 Build & Run

### Requirements
- STM32CubeIDE
- Target board/chip: **STM32F103C6**

### Steps
1. Open project from `code/` in STM32CubeIDE.
2. Build the project.
3. Flash to STM32F103 target.
4. Connect LEDs, 7-segment display, and buttons according to pin mapping.
5. Reset MCU and verify mode switching/countdown behavior.

---

## 📁 Project Structure

```text
VDK_Project
├─ code/
│  ├─ Core/
│  │  ├─ Inc/
│  │  │  ├─ 7_segment.h
│  │  │  ├─ button.h
│  │  │  ├─ fsm_automatic.h
│  │  │  ├─ fsm_config.h
│  │  │  ├─ fsm_manual.h
│  │  │  ├─ global.h
│  │  │  ├─ scheduler.h
│  │  │  └─ traffic_light.h
│  │  ├─ Src/
│  │  │  ├─ 7_segment.c
│  │  │  ├─ button.c
│  │  │  ├─ fsm_automatic.c
│  │  │  ├─ fsm_config.c
│  │  │  ├─ fsm_manual.c
│  │  │  ├─ global.c
│  │  │  ├─ main.c
│  │  │  ├─ scheduler.c
│  │  │  └─ traffic_light.c
│  │  └─ Startup/
│  ├─ Drivers/
│  └─ Debug/
├─ schematic.pdsprj
├─ Backup Of schematic.pdsbak
└─ Last Loaded schematic.pdsbak
```

---

## ✅ Highlights
- Deterministic behavior with timer-driven cooperative scheduling
- Clean separation of control logic by FSM type
- On-device configurable timing without recompilation
- Manual override mode for testing and demonstration
- Ready for Proteus simulation and real-board deployment

---

## 📌 Author
If you want, I can also generate:
- a **Vietnamese-only README** version,
- a **short recruiter-friendly README**,
- and a **demo GIF section template** for GitHub.
