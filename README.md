<p align="center"><img src="images/banner.svg" alt="Arduino Object Counter" width="100%"></p>

<p align="center">
<img src="https://img.shields.io/badge/Board-Arduino%20Uno-00979D?logo=arduino&logoColor=white" alt="Arduino Uno">
<img src="https://img.shields.io/badge/Language-C%2B%2B-00599C?logo=cplusplus&logoColor=white" alt="C++">
<img src="https://img.shields.io/badge/Sensors-2%20%C3%97%20IR-ef4444" alt="2 IR sensors">
<img src="https://img.shields.io/badge/Display-16x2%20I2C%20LCD-2563eb" alt="LCD">
</p>

A **bidirectional object counter** that knows not only *that* something passed, but *which way* it went. Two infrared sensors watch the path, the Arduino reads the order in which they trigger, and the LCD shows the live result.

## 📸 The build

<p align="center"><img src="images/build.jpg" alt="Finished build in a cardboard enclosure" width="420"><br><em>Night view: sensor LEDs glowing and the count on the LCD</em></p>

## ✨ Features
- ↔️ **Direction detection** for IN and OUT
- 🔢 **Live totals**: IN, OUT and objects currently inside
- ⏱️ **2-second timeout** to ignore incomplete passes
- 🛡️ **Clear-path check** to avoid double counting
- 🖥️ **Serial Monitor log** at 9600 baud

## ⚙️ How it works

```mermaid
flowchart LR
    A([Waiting]) -->|Sensor 1 first| B[Check sensor 2]
    A -->|Sensor 2 first| C[Check sensor 1]
    B -->|triggered| D[IN + 1]
    C -->|triggered| E[OUT + 1]
    D --> F([Wait until clear])
    E --> F
    F --> A
    B -->|timeout| F
    C -->|timeout| F
```

`Inside` goes up with each IN and down with each OUT, never below zero.

## 🧰 Components

| Part | Qty |
|---|---|
| Arduino Uno | 1 |
| IR obstacle sensor module | 2 |
| 16x2 LCD with I2C backpack | 1 |
| Breadboard and jumper wires | 1 set |
| 9V battery, snap connector, rocker switch | 1 each (optional) |

## 🔌 Wiring

![Wiring diagram](images/wiring.png)

| Part | Arduino pin |
|---|---|
| IR sensor 1 OUT | D2 |
| IR sensor 2 OUT | D3 |
| LCD SDA / SCL | A4 / A5 |
| IR and LCD VCC / GND | 5V / GND |
| Battery + (through switch) | VIN |
| Battery − | GND |

## 🚀 Getting started
1. Clone or download this repository.
2. In the Arduino IDE, install **LiquidCrystal I2C** by Frank de Brabander.
3. Open `object_counter/object_counter.ino`.
4. Select **Arduino Uno** and your port, then upload.
5. Adjust the blue screw on each IR sensor to set the detection range.

## 🩺 Troubleshooting

| Problem | Try this |
|---|---|
| LCD lit but no text | Turn the contrast screw, or change `0x27` to `0x3F` |
| Counts without any object | Reduce sensor range, avoid strong sunlight |
| Never counts | Move from one sensor to the other within 2 seconds |
| IN and OUT reversed | Swap the D2 and D3 wires |

## 🔮 Future ideas
- Buzzer on each count
- Capacity limit with a "FULL" warning
- Save the count in EEPROM

## 👤 Author
**Vishu**, BCA student · [@vivaank21](https://github.com/vivaank21)

⭐ If you like this project, give it a star!
