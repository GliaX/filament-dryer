# DIY Repurposed Heat-Bed Dual-Spool ABS Filament Dryer

A custom, budget-friendly **dual-spool 1.75mm filament dryer** engineered specifically for **ABS** (and other high-temperature filaments). Built by repurposing a 3D printer **12V Heat Bed** as the heating base, paired with a PID temperature controller, a **1mm galvanized sheet-metal funnel**, a **3D-printed plastic air-duct adapter** (with files in `CAD&STL/` and `Print-Files/`) housing an upward-pushing fan, and a **dual-spool plastic enclosure** formed by joining two repurposed plastic tubs.

## Project Status

> **Current Status: Build Completed — Practical Testing Pending**
>
> The hardware assembly, 1mm galvanized funnel fabrication, 3D-printed plastic ducting, dual-spool enclosure, and PID electronics wiring are fully completed. Practical drying trials on ABS filament spools will be conducted shortly, and the test results and performance observations will be shared once completed.

## Table of Contents

* [Project Status](#project-status)
* [Project Overview & Design Concept](#project-overview--design-concept)
* [How It Works (Thermal & Airflow Path)](#how-it-works-thermal--airflow-path)
* [Bill of Materials (BOM)](#bill-of-materials-bom)
* [Schematic Pinout & Firmware Mapping](#schematic-pinout--firmware-mapping)
* [Firmware & Safety Features](#firmware--safety-features)
* [Repository Structure](#repository-structure)

## Project Overview & Design Concept

Hygroscopic and high-temperature 3D printer filaments—especially **ABS**—absorb moisture from the air, leading to popping, oozing, poor layer adhesion, and warping. This build repurposes accessible hardware and workshop materials into a dual-spool PID-controlled convection dryer:

* **Tailored for ABS:** Controlled via a PID loop (`30°C` to `110°C` setpoint range) capable of reaching and maintaining higher drying temperatures needed for **ABS**.
* **Heated Base (`Heat Bed`):** Uses a 3D printer heat bed as the base heater with an onboard thermistor for closed-loop temperature control.
* **1mm Galvanized Sheet-Metal Funnel:** Sits over the heated base to collect and channel warm air upward toward the fan duct.
* **3D-Printed Plastic Air-Duct Adapter:** Connects the metal funnel to the spool chamber while holding a fan that pushes warm air upward (`CAD&STL/` and `Print-Files/`).
* **Dual-Spool Plastic Enclosure (2x Joined Containers):** Formed by joining two repurposed plastic tubs together so **two filament spools** can be placed and dried together.

## How It Works (Thermal & Airflow Path)

1. **PID Heating:** The Arduino reads the thermistor (`THERM_PIN` on `A0`) and drives the `IRF3205` MOSFET (`Q1`) via PWM (`HEATER_PIN` on `D3`) to hold the target temperature set on the potentiometer (`POT_PIN` on `A1`).
2. **Heat Collection (`1mm Galvanized Funnel`):** Rising heat from the heat bed is collected inside the 1mm galvanized sheet-metal funnel.
3. **Forced Upward Airflow (`Plastic Duct + Fan`):** The fan mounted in the 3D-printed plastic air-duct adapter pushes warm air upward from the funnel into the spool chamber.
4. **Dual-Spool Drying:** Warm air circulates around both spools inside the joined plastic containers to dry the **ABS** filament.
5. **Safety Cutoff:** If the thermistor reading is invalid (`open`/`short`) or exceeds `CUTOFF` (`120°C`), the firmware sets PWM to `0` and displays a fault alert on the `20x4` LCD.

## Bill of Materials (BOM)

### Electronic Components

| Component | Designators | Value / Model | Quantity | Notes / Function |
| :--- | :--- | :--- | :---: | :--- |
| **Microcontroller** | — | Arduino (Nano / Uno / Pro Mini) | 1 | Main PID controller & LCD driver |
| **Thermistor** | `SENSOR` | `100kΩ` NTC (`Beta 3950`) | 1 | Temperature sensor (`A0`) |
| **N-Channel MOSFET** | `Q1` | IRF3205 | 1 | PWM heater switching driver (`D3`) |
| **LCD Display** | `LCD1` | `20x4` Character LCD (`LM044L`) | 1 | Displays current temp, target temp, and power % |
| **Potentiometer (Temp Set)** | `RV2` | `1kΩ` | 1 | Target temperature control (`A1`) |
| **Potentiometer (Contrast)** | `RV1` | `1kΩ` | 1 | LCD contrast adjustment (`VEE`) |
| **Resistor (Thermistor Pull-up)** | `R2` | `10kΩ` | 1 | Fixed voltage-divider resistor (`SERIES_R`) |
| **Resistor (Gate)** | `R1` | `10kΩ` | 1 | Gate resistor on `Q1` (`IRF3205`) |
| **Fan** | — | 12V DC Fan | 1 | Pushes warm air upward through the plastic duct |

### Mechanical & Enclosure Parts (`CAD&STL/` & `Print-Files/`)

| Part | Quantity | Description |
| :---: | :--- | :--- |
| **Heat Bed** | 1 | 3D printer heat bed used as the heating base |
| **Galvanized Funnel** | 1 | `1mm` galvanized sheet-metal funnel collecting and directing heat |
| **Plastic Air-Duct Adapter** | 1 | 3D-printed plastic adapter (`CAD&STL/` & `Print-Files/`) directing airflow & housing the fan |
| **Dual-Spool Plastic Enclosure** | 2 (joined) | Two plastic containers joined together for **2 spools** of **ABS** filament |

## Schematic Pinout & Firmware Mapping

| Arduino Pin | Signal / Variable | Connected Component | Description |
| :---: | :--- | :--- | :--- |
| **A0** | `THERM_PIN` (`T-sens`) | `100kΩ` NTC Thermistor + `R2` (`10kΩ`) | Analog temperature input (`SERIES_R = 10kΩ`, `BETA = 3950`) |
| **A1** | `POT_PIN` (`T-cont`) | `RV2` (`1kΩ` Potentiometer) | Target temperature setpoint (`30°C` – `110°C`) |
| **D3** | `HEATER_PIN` (`H`) | `Q1` (`IRF3205`) via `R1` (`10kΩ`) | PWM output driving the heater |
| **D4** | `lcd-D7` | `LCD1` Pin 14 (`D7`) | LCD data pin `D7` |
| **D5** | `lcd-D6` | `LCD1` Pin 13 (`D6`) | LCD data pin `D6` |
| **D7** | `lcd-D5` | `LCD1` Pin 12 (`D5`) | LCD data pin `D5` |
| **D8** | `lcd-D4` | `LCD1` Pin 11 (`D4`) | LCD data pin `D4` |
| **D9** | `RS` | `LCD1` Pin 4 (`RS`) | LCD Register Select |
| **D10** | `E` | `LCD1` Pin 6 (`E`) | LCD Enable |

## Firmware & Safety Features

* **PID Control Loop (`250ms` cycle):** Uses `Kp = 30.0`, `Ki = 0.3`, and `Kd = 100.0`, with integral clamping near the target temperature and derivative-on-measurement to prevent setpoint overshoot spikes.
* **Averaged Sensor Reading:** Averages **16 ADC samples** per reading for smoother temperature measurement.
* **Fault Protection:** Immediately turns off the heater (`PWM = 0`) and shows a fault status on the `20x4` LCD if the thermistor is disconnected/shorted (`adc <= 1` or `adc >= 1022`) or exceeds `120°C`.

## Repository Structure

```text
├── README.md                  # Project overview, status, airflow design, BOM, pinout, and firmware notes
├── CAD&STL/                   # CAD and STL files for the 3D-printed plastic air-duct adapter
├── Firmware/                  # Arduino PID controller sketch (filament_dryer_controller.ino)
├── Media/                     # Build and assembly photos
├── Print-Files/               # Slicer / print files for the 3D-printed plastic air-duct adapter
└── Wiring/                    # Schematic and wiring diagram files
```