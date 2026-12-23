# 📟 OLED 128×32 Display, ADC Telemetry & Keypad — STM8SVALUE-Discovery

**Author:** AVKROBOTICS  
**Location:** Kyiv, Ukraine (2026)  
**Platform:** STMicroelectronics **STM8SVALUE-Discovery** (Board **MB1008A**, MCU **STM8S003K3T6**, 8-bit CPU @ 16 MHz, 8 KB Flash, 1 KB RAM, 128 B EEPROM)

---

> *"Tempestas in mundo digitali novum mundum creabit"* — **AVKrobotics**

## 📸 Hardware & OLED Display Preview

| OLED 128×32 Text & ADC Output | STM8SVALUE-Discovery (MB1008A) Setup |
| :---: | :---: |
| ![OLED 128x32 Output](docs/STM8S003K3OLED128X32.png) | ![STM8SVALUE-Discovery Board](docs/STM8S003K3OLED128X32ph.png) |

|  ADC Readout  1  |  ADC Readout  2 |
| :---: | :---: |
| ![Display Screen 1](docs/screen1.jpg) | ![Display Screen 2](docs/screen2.jpg) |

---

## 📖 Project Overview

This ultra-compact embedded project drives a **128×32 monochrome I2C OLED display (SSD1306)** from an **STM8S003K3T6** microcontroller with only **1 KB of RAM** and **8 KB of Flash**.

The firmware is designed for **cost-effective power supplies and battery-powered units** that require readable text messages, bordered UI frames, live voltage/ADC telemetry, and matrix keypad input without using an expensive MCU.

### 🎯 Display Sequence & Features
1. **Framed Splash Banner:** Clears the OLED buffer, renders `"LEVIN SASHA 2026"` at `(15, 1)`, and draws a double-line rectangular border (`Draw_Fast_Line` & `Draw_Line`) around the screen perimeter.
2. **Clean Live ADC Telemetry Screen:** Clears the screen (`OLED_fill(0x00)`) and renders `"ADC"` at `(15, 1)` followed by a formatted decimal value (`adc_str` via `itoa_simple()`) at `(45, 1)` updated every `200 ms`.
3. **Matrix Keypad Scanner (`Check_Keypad`):** Includes a ready-to-use `4×3` matrix keypad driver (`keymap[4][4]`) mapped to `GPIOC` and `GPIOD`.

---

## 🛠️ Hardware Specifications & Pinout

| Component | Pinout / Peripheral | Technical Details |
| :--- | :--- | :--- |
| **Evaluation Board** | **STM8SVALUE-Discovery** (**MB1008A**) | Integrated ST-LINK (SWIM) |
| **Microcontroller** | **STM8S003K3T6** | 8-bit STM8S core @ **16 MHz** internal HSI (`HSIDIV1`, `CPUDIV1`) |
| **Memory** | **8 KB** Flash, **1 KB** RAM, **128 B** EEPROM | Optimized for Page Addressing Mode (`128-byte` buffer) |
| **Display** | **0.91" OLED 128×32** (SSD1306) | Hardware **I2C** (`CLK_PERIPHERAL_I2C` enabled) |
| **ADC** | Internal **10-bit ADC1** | `CLK_PERIPHERAL_ADC` enabled (`ADC_Config()`, `Read_ADC()`) |
| **Keypad Columns (Out)** | `PC4`, `PC5`, `PC6`, `PC7` | Fast Push-Pull outputs (`GPIO_MODE_OUT_PP_HIGH_FAST`) |
| **Keypad Rows (In)** | `PC2`, `PC3`, `PD2` | Pull-up inputs (`GPIO_MODE_IN_PU_NO_IT`); `PC0`/`PC1` skipped to avoid board conflicts |

---

## 🔍 Firmware Code Analysis (`main.c`)

### 1. System Clock & Power Gating (`setup_clock`)
* Configures the internal **16 MHz HSI** oscillator with zero prescaling (`CLK_PRESCALER_HSIDIV1`, `CLK_PRESCALER_CPUDIV1`) so I2C display transfers execute at full bus speed without needing an external crystal (`HSE`).
* Selectively enables clocks **only** for `I2C` and `ADC`, while explicitly disabling unused peripherals (`SPI`, `UART2`, `TIMER1`) to minimize power consumption and electrical noise.

### 2. Boot Screen & Double-Border Rendering (`main`)
* Initializes `ADC_Config()`, `OLED_init()`, and `setup_GPIOs()`.
* Clears the 128-byte page buffer (`OLED_clear_buffer()`, `OLED_fill(0x00)`), prints `"LEVIN SASHA 2026"`, and draws an outer (`X: 0..126`, `Y: 1..28`) and inner (`X: 2..123`, `Y: 2..27`) frame before transitioning into the telemetry loop.

### 3. Real-Time ADC Telemetry Loop
* Inside `while (1)`, `Read_ADC()` samples the analog input, clears the OLED (`OLED_fill(0x00)`), prints the `"ADC"` label, converts `adc_val` into an ASCII string using `itoa_simple(adc_val, adc_str)`, and prints it at `(45, 1)` with a `delay_ms(200)` refresh interval to prevent flicker.

### 4. Matrix Keypad Driver (`Check_Keypad`)
* Scans columns `PC4`–`PC7` sequentially by pulling one column `LOW` while holding the others `HIGH`, then reads pull-up row inputs `PC2`, `PC3`, and `PD2` (deliberately bypassing `PC0` and `PC1` due to hardware shorting on the discovery board).

---

## 🧠 Memory Optimization & Linker Engineering (`1 KB RAM` Challenge)

Fitting an OLED graphics driver, custom font table, ADC decimal formatter, and keypad scanner into **1024 bytes of SRAM** on the `STM8S003K3` required solving a critical linker overflow (`error stm8s segment .ubsct size overflow (778)`):

| Optimization Area | Before | After | Technical Solution |
| :--- | :---: | :---: | :--- |
| **OLED Framebuffer** | `1024 bytes` (`128×64` full RAM buffer) | **`128 bytes`** (`buffer[buffer_size]`) | Switched to **SSD1306 Page Addressing Mode**, streaming 128-byte horizontal strips over hardware I2C and freeing ~900 bytes of RAM for the stack. |
| **Bitmap Font Table** | Stored in RAM (`.ubsct` / `.data`) | **`180 bytes` in Flash** (`@far const`) | Trimmed unused ASCII glyphs and forced the font lookup table into program Flash using Cosmic C `@far const` qualifiers. |
| **C89 Strict Compliance** | Mixed declarations & implicit calls | **0 errors, 0 warnings** | Placed all global/local variable declarations at the top of blocks and declared explicit prototypes required by the Cosmic STM8 C89 compiler. |

---

## 🔧 Build & Usage Notes

1. **Compiler / IDE:** ST Visual Develop (**STVD**) with **Cosmic STM8 C Compiler** (strict ANSI C89 mode).
2. **Startup Order:** Always call `OLED_init()` before `OLED_fill()` or `OLED_print_string()` to initialize the SSD1306 charge pump and contrast registers.
3. **Keypad Integration:** Call `Check_Keypad()` inside `while (1)` alongside `Add_Key_To_Buffer()` to interactively enter target voltage thresholds or menu commands on the OLED screen.

---

## 📜 License & Credits

Developed by **AVKROBOTICS** — Kyiv, Ukraine, 2026.
