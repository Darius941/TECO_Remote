# TECO — Portable Arduino Universal IR Remote & Multi-Tool

**Date Finished:** March 2023

<p align="center">
  <img src="docs/images/build/08_device_home_screen.jpg" alt="TECO assembled device showing the OLED home screen" width="420">
</p>

**TECO** is a handheld, battery-powered universal infrared (IR) remote and pocket multi-tool built around an **Arduino Mega 2560 Pro Mini** and a custom 3D-printed enclosure. It captures, organizes, and replays IR remote commands from a microSD card while doubling as a desk clock, ambient temperature/humidity monitor, dimmable LED flashlight, and Li-ion battery checker.

---

## Features

- **Universal IR Capture & Replay** — Reads and transmits IR commands across **NEC**, **NEC Standard**, **Sony**, **Panasonic**, **JVC**, **RC5**, **RC6** (with toggle-bit handling), and **Raw 38 kHz** (RAM-only).
- **Structured microSD Storage** — Organizes saved remotes into per-device and per-command folders directly on a microSD card, with on-device naming via an analog joystick character picker.
- **Home Screen (Clock & Environment)** — Displays live time and date from a **DS1307 RTC** (with time-of-day greeting in Romanian), plus ambient temperature and relative humidity from a **DHT** sensor.
- **Dimmable 6-LED Flashlight** — PWM-controlled high-brightness white LED array (`0–255` in steps of `15`) driven through a dedicated MOSFET constant-current regulator.
- **Battery Monitor** — Reads the 18650 Li-ion cell voltage via a calibrated analog input and displays estimated charge percentage and voltage.
- **Compact 3D-Printed Enclosure** — Custom two-piece case (`Carcasa.stl` and `Capac.stl`) housing the microcontroller, 18650 cell, boost/charger boards, RTC, microSD reader, OLED, joystick, and top-mounted LEDs.

---

## Hardware Architecture

### Pinout & Connections

All pin assignments below match [`firmware/TECO/TECO.ino`](firmware/TECO/TECO.ino), [`firmware/TECO/TECO_F.h`](firmware/TECO/TECO_F.h), and the hand-drawn schematic.

| Component | Arduino Mega 2560 Pin(s) | Bus / Mode | Notes |
| --- | --- | --- | --- |
| **SSD1306 0.96" OLED (128×64)** | `SDA`, `SCL` (`D20`, `D21`) | I2C (`0x3C`) | `5 V` supply |
| **DS1307 RTC Module** | `SDA`, `SCL` (`D20`, `D21`) | I2C | Coin-cell backup battery |
| **DHT Temp/Humidity Sensor** | `D5` | Digital | Initialized via `dht.setup(5)` |
| **MicroSD Card Module** | `D53` (CS), `D52` (SCK), `D51` (MOSI), `D50` (MISO) | SPI | `5 V` supply |
| **IR Receiver** | `D2` | Digital In | RC-filtered `5 V` supply |
| **IR Emitter LEDs (×2 in series)** | `D9` | PWM Out (`IRremote` default) | Driven via `GFP840` MOSFET regulator (`10 Ω` shunt, `100 Ω` gate resistor) |
| **6-LED White Flashlight** | `D4` | PWM Out (`analogWrite`) | 3×2 LEDs driven via `GFP840` MOSFET regulator (`7 Ω` shunt, `100 Ω` gate resistor) |
| **Back Button** | `D6` | Digital In (`INPUT_PULLUP`) | Active `LOW` (maps to joystick code `5`) |
| **Red Status LED** | `D7` | Digital Out | Error / boot failure indicator |
| **Green Status LED** | `D8` | Digital Out | Ready / activity indicator |
| **Joystick Y-Axis (Up / Down)** | `A0` | Analog In | `> 920` = Up (`1`), `< 100` = Down (`2`) |
| **Joystick X-Axis (Right / Left)** | `A1` | Analog In | `> 920` = Right (`3`), `< 100` = Left (`4`) |
| **Battery Voltage Sense** | `A3` | Analog In | Calibrated trimmer wiper from `3.7 V` rail (`610–870` → `0–100%`) |
| **Power Subsystem** | `5 V` / `GND` | Power | 18650 `3.7 V` Li-ion cell → charge/protection board → P-MOSFET high-side touch power switch → `3.7 V → 5 V` boost converter + filtering capacitors |

### Circuit Schematic

<p align="center">
  <img src="hardware/schematics/circuit_schematic.jpg" alt="TECO circuit schematic" width="760">
</p>

---

## Controls & UI Flow

| Input | Code | Home (`screen_1`) | Flashlight (`screen_0`) | IR Menu (`screen_2`) | Signal View (`screen_3`/`4`) | Devices / Commands (`screen_4`/`5`) |
| --- | --- | --- | --- | --- | --- | --- |
| **Joystick Up** | `1` | Open Flashlight | Brightness `+15` (max `255`) | Select `Read` | — | Move cursor up |
| **Joystick Down** | `2` | Open IR Menu | Brightness `-15` (min `0`) | Select `Transmit` | Return Home | Move cursor down |
| **Joystick Right** | `3` | Open Battery Life | — | Confirm selection | Play (re-send) | Open device / load command (or `+Add command`) |
| **Joystick Left** | `4` | Re-send last IR code | — | — | Save to SD | Transmit loaded command |
| **Back Button** | `5` | — | Turn off LEDs & Home | Return Home | Cancel / Return | Return Home (hold `1 s`, then press Left to delete) |

### UI Navigation Flowchart

<p align="center">
  <img src="assets/oled/ui_flowchart.png" alt="TECO OLED UI navigation flowchart" width="760">
</p>

---

## Software Requirements & Setup

The firmware sketch lives in [`firmware/TECO/`](firmware/TECO/) (`TECO.ino`, `TECO_F.h`, `TECO_I.h`) to match the Arduino IDE folder convention (the `.ino` file must sit inside a directory of the same name).

### Tested Libraries

Versions listed below are the exact ones documented in [`firmware/TECO/TECO_F.h`](firmware/TECO/TECO_F.h):

| Library | Tested Version | Purpose |
| --- | --- | --- |
| `Adafruit_SSD1306` | `2.5.7` | 128×64 OLED display driver |
| `RTClib` | `1.12.5` | DS1307 real-time clock |
| `SD` | `1.2.4` | MicroSD FAT filesystem |
| `IRremote` | `2.8.0` | IR receive & transmit |
| `DHT` | — | Temperature & humidity sensor (`dht.setup(5)`) |
| `Wire` | built-in | I2C bus (OLED & RTC) |
| `SPI` | built-in | SPI bus (microSD) |

> **Note:** `IRremote` v3.x introduced breaking API changes compared to v2.8.0. Use `IRremote` **2.8.0** to compile this sketch without modifying the source.

### Flashing

1. Open [`firmware/TECO/TECO.ino`](firmware/TECO/TECO.ino) in the Arduino IDE.
2. Install the libraries listed above (with the exact tested versions).
3. Select **Board:** `Arduino Mega or Mega 2560` and the appropriate serial port.
4. *(First boot only)* If your DS1307 RTC is unset, uncomment line 24 in `TECO.ino` (`rtc.adjust(DateTime(...));`), upload once to set the time, then comment it back out and re-upload.
5. Insert a FAT-formatted microSD card before powering on (or reset if initialization fails and the red LED blinks 5 times).

### Serial Debug

Serial output runs at **115200 baud**, printing decoded IR signals, saved SD paths, and transmitted command logs.

---

## SD Card Storage Hierarchy

Saved commands are stored in nested directories on the root of the microSD card. Each command folder contains four plain-text files holding the integer fields required by `IRremote`:

```text
/
└── <Device>/
    └── <Command>/
        ├── <Command>V.txt   # codeValue (uint32_t)
        ├── <Command>L.txt   # codeLen   (uint8_t)
        ├── <Command>T.txt   # codeType  (int)
        └── <Command>A.txt   # address   (uint16_t)
```

- Creating a **new device** is done from **IR Menu → Read → Save**.
- Adding additional commands to an **existing device** is done from **IR Menu → Transmit → `<Device>` → `+Add command`**.
- The device list (`dev[32]`) supports up to 32 entries, and the command list (`com[12]`) supports up to 12 entries per device.

---

## 3D-Printed Enclosure

STL files for the two-part enclosure are available under [`hardware/case/`](hardware/case/):

- [`hardware/case/Carcasa.stl`](hardware/case/Carcasa.stl) — Main body shell (houses the Mega 2560 Pro Mini, 18650 cell, electronics, joystick, and top-mounted LEDs).
- [`hardware/case/Capac.stl`](hardware/case/Capac.stl) — Front lid (mounts the OLED display, status LEDs, back button, and capacitive touch power sensor).

---

## Project Structure

```text
TECO/
├── firmware/TECO/        # Arduino sketch (TECO.ino), functions (TECO_F.h), bitmaps (TECO_I.h)
├── hardware/
│   ├── case/             # 3D-printed enclosure STLs (Carcasa.stl, Capac.stl)
│   └── schematics/       # Circuit schematic
├── assets/oled/          # OLED bitmap headers, icons, source PSD/font, and UI flowchart
├── docs/images/
│   ├── build/            # Prototype, wiring, and finished hardware photos
│   └── ui/               # OLED screen captures (01–08)
├── LICENSE
└── README.md
```

---

## Photo Gallery

### Build Process & Hardware

| Breadboard v1 | Mega Breadboard Test | 3D-Printed Enclosure | Internal Wiring (Open) |
| :---: | :---: | :---: | :---: |
| ![Breadboard v1](docs/images/build/01_breadboard_v1.jpg) | ![Mega Breadboard Test](docs/images/build/02_breadboard_mega_test.jpg) | ![3D-Printed Enclosure](docs/images/build/04_enclosure_3d_printed.jpg) | ![Internal Wiring Open](docs/images/build/05_internal_wiring_open.jpg) |

| Internal Wiring (Assembled) | Device Front | Home Screen | Side & Top IR/Flashlight LEDs |
| :---: | :---: | :---: | :---: |
| ![Internal Wiring Assembled](docs/images/build/06_internal_wiring_assembled.jpg) | ![Device Front](docs/images/build/07_device_front.jpg) | ![Device Home Screen](docs/images/build/08_device_home_screen.jpg) | ![Side and IR LEDs](docs/images/build/09_device_side_ir_leds.jpg) |

### OLED User Interface

| Home Screen | Flashlight | Battery Life | IR Menu |
| :---: | :---: | :---: | :---: |
| ![Home Screen](docs/images/ui/01_home_screen.jpg) | ![Flashlight](docs/images/ui/02_flashlight.jpg) | ![Battery Life](docs/images/ui/03_battery_life.jpg) | ![IR Menu](docs/images/ui/04_ir_menu.jpg) |

| IR Signal Read | Device Name Input | Command Name Input | Saved Commands |
| :---: | :---: | :---: | :---: |
| ![IR Signal Read](docs/images/ui/05_ir_signal_read.jpg) | ![Device Name Input](docs/images/ui/06_device_name_input.jpg) | ![Command Name Input](docs/images/ui/07_command_name_input.jpg) | ![Saved Commands](docs/images/ui/08_saved_commands.jpg) |

---

## License

This project is released under the [MIT License](LICENSE).
