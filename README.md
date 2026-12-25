# 🛠️ Embedded Systems Lab

**English** · [Türkçe](README.tr.md)

A hands-on embedded systems lab and project portfolio that goes from beginner to advanced level across **8-bit AVR**, **16-bit RISC (MSP430)**, **32-bit ARM Cortex-M (M0+/M4F/M33/M7)**, **Xtensa LX6**, **RISC-V (Hazard3)**, **Embedded Linux** and **FPGA (Verilog)** architectures.

The goal is a total of **132 original hardware/software projects**: **4 Beginner**, **4 Intermediate** and **4 Advanced** projects for each of the **11 development boards** in the lab inventory.

> 📖 Technical descriptions and hardware notes for all 132 projects: **[132 Project Guide and Folder Layout](00_docs/proje_semasi_ve_132_proje_rehberi.md)**
>
> 🧠 Theory behind the projects: **[embedded-systems-101](https://github.com/yigitardakidiman/embedded-systems-101)**. Each project in the guide links to the related 101 notes. Study loop: *review the 101 note → build the project → write what you learned back into 101.*

> 🤖 Why does the student write the code instead of an agent? → **[Writing Embedded Code Yourself in the Age of AI](00_docs/yapay_zeka_devrinde_gomulu_kod.md)**

> ℹ️ The guides under `00_docs/` and the embedded-systems-101 notes are written in Turkish.

---

## 📊 Project Progress Matrix

> 💡 **Shared Progression Ladder (P1..P8):**
> - **P1:** GPIO (blink & button input)
> - **P2:** External interrupt, `volatile` flag and debounce
> - **P3:** Hardware timer and PWM
> - **P4:** UART console + ADC
> - **P5:** I2C (OLED + sensor) · **P6:** SPI (8x8 matrix / IPS) · **P7:** SG90 servo · **P8:** HC-SR04 pulse measurement
> - **P9..P12:** Board-specific advanced topics and Rover 4x4 robot projects

The lab follows a **vertical (board-by-board) progression model**. Projects `P1..P12` are completed in order on the **ESP-WROOM-32** with ESP-IDF first, then work moves to the next board. Click the ✅ on a completed project to open its folder:

| # | Development Board | Architecture / Core | P1 | P2 | P3 | P4 | P5 | P6 | P7 | P8 | P9 | P10 | P11 | P12 |
| :-: | :--- | :--- | :-: | :-: | :-: | :-: | :-: | :-: | :-: | :-: | :-: | :-: | :-: | :-: |
| **01** | **ESP-WROOM-32** | Dual Xtensa LX6 (240 MHz, Wi-Fi/BLE) | [✅](01_ESP_WROOM_32/01_beginner/01_gpio_blink_and_button/) | [✅](01_ESP_WROOM_32/01_beginner/02_gpio_interrupt_debounce/) | [✅](01_ESP_WROOM_32/01_beginner/03_gptimer_ledc_breathe/) | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ |
| **02** | **Raspberry Pi Pico 2 W** | RP2350 (Dual Cortex-M33 / RISC-V + PIO) | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ |
| **03** | **CRIUS ALL IN ONE PRO** | 8-Bit AVR ATmega2560 (Flight Controller) | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ |
| **04** | **TI MSP-EXP430G2** | 16-Bit Ultra-Low-Power RISC (512B RAM) | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ |
| **05** | **TI MSP430F5529 LP** | 16-Bit RISC (25 MHz, DMA, USB, 12-Bit ADC) | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ |
| **06** | **TI EK-TM4C123GXL** | 32-Bit ARM Cortex-M4F (80 MHz, FPU, NVIC) | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ |
| **07** | **ST NUCLEO-U575ZI-Q** | 32-Bit ARM Cortex-M33 (ULP, SMPS, TrustZone) | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ |
| **08** | **ST P-NUCLEO-WB55** | Dual ARM Cortex-M4 + Cortex-M0+ (BLE 5.0) | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ |
| **09** | **ST NUCLEO-H723ZG** | 32-Bit ARM Cortex-M7 (550 MHz, Double FPU, DSP) | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ |
| **10** | **Raspberry Pi Zero W** | ARM11 BCM2835 (1 GHz, Embedded Linux) | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ |
| **11** | **Tang Nano 9K FPGA** | Gowin GW1NR-9 FPGA (8640 LUT, Verilog) | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ |

---

## 🧰 Lab Inventory

| Category | Hardware and Modules |
| :--- | :--- |
| **Displays** | `0.96" 80x160 RGB IPS Display` (SPI), `0.91" 128x32 OLED Display` (I2C), `8x8 Dot Matrix` (SPI – MAX7219) |
| **Motion & Distance** | `Pololu AltIMU-10 v5` (10-DOF IMU), `MPU6050` (6-DOF IMU), `HC-SR04` (Ultrasonic Distance) |
| **Environmental Sensors** | `MLX90614 V1.0` (IR Thermometer), `GY-BMP280` (Pressure/Temperature), `BMP180` (Pressure/Temperature) |
| **Audio & Video** | `MAX4466` (Microphone Amplifier with Adjustable Gain), `RPi Camera Multiplexer` |
| **Power & Actuators** | `SG90 Servo Motor`, `Motor Driver`, `HW-070` (PWM Controller), `HW-131` (3.3V/5V Breadboard Power), `LiPo Charger IC` |
| **Robot Platform** | `Rover 4x4 Off-Road Chassis Kit` (4x 6V 250 RPM geared DC motors, 60 mm wheels, ultrasonic bracket, 6xAA battery holder) |
| **Passive & Input** | `2x Breadboard`, `4x Button`, `40x LED` (Red, Blue, Yellow, Green), `60x Resistor` (`220Ω`, `330Ω`, `1kΩ`, `10kΩ`, `100kΩ`, `1MΩ`) |

---

## 📂 Folder Structure

Only the folder for the board currently being worked on is created (`AGENTS.md` rule 6); the others are added when their turn comes.

```text
embedded-systems-lab/
├── 00_docs/                           # Inventory list and the 132 project guide
├── 01_ESP_WROOM_32/                   # ESP32 projects (01_beginner, 02_intermediate, 03_advanced)
├── 02_RPi_Pico_2_W/                   # Raspberry Pi Pico 2 W (RP2350) projects
├── 03_CRIUS_ATmega2560/               # CRIUS All In One Pro (AVR) projects
├── 04_TI_MSP430G2553/                 # TI MSP-EXP430G2 projects
├── 05_TI_MSP430F5529_LP/              # TI MSP430F5529 LaunchPad projects
├── 06_TI_TM4C123GXL_TivaC/            # TI Tiva C LaunchPad projects
├── 07_ST_NUCLEO_U575ZI_Q/             # STM32U575ZI-Q projects
├── 08_ST_P_NUCLEO_WB55/               # STM32WB55 BLE projects
├── 09_ST_NUCLEO_H723ZG/               # STM32H723ZG (Cortex-M7) projects
├── 10_RPi_Zero_W_Linux/               # Raspberry Pi Zero W Embedded Linux projects
└── 11_Tang_Nano_9K_FPGA/              # Tang Nano 9K FPGA (Verilog) projects
```

Each project folder contains `CMakeLists.txt`, `main/` (source code), `media/` (photos/video) and a `README.md` that is filled in once the project is done. Details are in `AGENTS.md` section 4.
