\# DRACULA — When Code Meets Music



<div align="center">



\# 🦇 ESP32 OLED MUSIC VISUALIZER



\### 128 × 64 Pixels. Endless Creativity.



!\[ESP32](https://img.shields.io/badge/Hardware-ESP32-00979D?style=for-the-badge\&logo=espressif\&logoColor=white)

!\[Arduino](https://img.shields.io/badge/Arduino-IDE-00878F?style=for-the-badge\&logo=arduino\&logoColor=white)

!\[CPP](https://img.shields.io/badge/Language-C++-00599C?style=for-the-badge\&logo=cplusplus\&logoColor=white)

!\[OLED](https://img.shields.io/badge/Display-SH1106-0078D4?style=for-the-badge)

!\[Version](https://img.shields.io/badge/Version-9.0-8B5CF6?style=for-the-badge)



!\[Stars](https://img.shields.io/github/stars/MeSayan-0/esp32-oled-music-visualizer?style=flat-square)

!\[Forks](https://img.shields.io/github/forks/MeSayan-0/esp32-oled-music-visualizer?style=flat-square)

!\[Repo Size](https://img.shields.io/github/repo-size/MeSayan-0/esp32-oled-music-visualizer?style=flat-square)

!\[Last Commit](https://img.shields.io/github/last-commit/MeSayan-0/esp32-oled-music-visualizer?style=flat-square)



\*\*Music. Mathematics. Microcontrollers.\*\*



A cinematic OLED visual experience inspired by  

\*\*Dracula — Tame Impala\*\*



\[Explore the Code](#-quick-start) •

\[Hardware Setup](#-hardware-requirements) •

\[Instagram](https://www.instagram.com/ganak.io/) •

\[Download](https://github.com/MeSayan-0/esp32-oled-music-visualizer/archive/refs/heads/main.zip)



</div>



\---



\## ⚡ About the Project



What happens when embedded systems meet music and visual art?



This project transforms a simple ESP32 and a tiny 1.3-inch OLED display into a cinematic music visualization system featuring procedural graphics, kinetic typography, mathematical animations and synchronized visual storytelling.



Every visual is rendered directly by the microcontroller.



No prerecorded animation frames.

No external graphics processor.

No internet connection required for playback.



Just code, mathematics and creativity.



> Normal people listen to music. Engineers build it.



\---



\## 🎬 Project Highlights



| Specification | Details |

| :--- | :--- |

| Microcontroller | ESP32 Dev Module |

| Display | SH1106 OLED |

| Resolution | 128 × 64 pixels |

| Communication | I2C |

| Programming Language | C++ / Arduino |

| Visual Engines | 15 |

| Lyric Cues | 55 |

| Animation Duration | Approximately 28.5 seconds |

| Frame Rate | Target 30 FPS |

| Internet Required | No |

| Firmware Version | Dracula Cinema V9 |



\---



\## ✨ Features



\- Cinematic kinetic typography

\- Procedural 3D graphics

\- Four-dimensional tesseract projection

\- Real-time particle physics

\- Mathematical background animations

\- Directional text entrances

\- Pixel-level text transformations

\- Dynamic opaque lyric boxes

\- Shockwaves and lightning effects

\- Customizable lyric timing

\- Optional external LED effects

\- Lightweight embedded implementation

\- Offline animation playback



\---



\## 🌀 Visual Animation Engines



| No. | Animation Engine |

| :---: | :--- |

| 01 | Plasma Tunnel |

| 02 | Rotating 3D Cube |

| 03 | 3D DNA Helix |

| 04 | Matrix Digital Rain |

| 05 | Synthwave Perspective Grid |

| 06 | Hyperspace Star Warp |

| 07 | Lissajous Harmonic Wave |

| 08 | Hypnotic Spiral |

| 09 | Tesla Lightning |

| 10 | Radar Sonar |

| 11 | Gravity Particle Burst |

| 12 | CRT Glitch |

| 13 | 3D Vortex Tunnel |

| 14 | Gravitational Black Hole |

| 15 | 4D Tesseract |



Each visual engine is designed to create dynamic graphics within the constraints of a monochrome OLED display.



\---



\## 🧠 System Architecture



```mermaid

flowchart TD

&#x20;   A\[ESP32 Microcontroller] --> B\[Animation Timeline]

&#x20;   B --> C\[Background Visual Engine]

&#x20;   B --> D\[Kinetic Typography Engine]

&#x20;   B --> E\[Particle and Impact Engine]

&#x20;   C --> F\[Frame Composition]

&#x20;   E --> F

&#x20;   D --> G\[Opaque Lyric Box]

&#x20;   G --> F

&#x20;   F --> H\[I2C Communication]

&#x20;   H --> I\[SH1106 OLED Display]

&#x20;   B -. Optional .-> J\[External LED Effects]

```



The firmware combines multiple rendering layers into a single display frame.



\### Rendering Pipeline



1\. Update animation timing.

2\. Render the procedural background.

3\. Render particles and cinematic effects.

4\. Calculate animated typography boundaries.

5\. Draw the opaque lyric box.

6\. Render lyric text above the background.

7\. Transfer the completed frame to the OLED.



The opaque lyric box prevents background graphics from interfering with text readability.



\---



\## 🔧 Hardware Requirements



| Component | Quantity |

| :--- | :---: |

| ESP32 Development Board | 1 |

| SH1106 1.3-inch I2C OLED | 1 |

| Breadboard | 1 |

| Jumper Wires | 4 |

| USB Data Cable | 1 |



External LEDs and current-limiting resistors are optional.



\---



\## 🔌 Wiring Connections



| SH1106 OLED | ESP32 |

| :--- | :--- |

| VCC | 3.3V |

| GND | GND |

| SDA | GPIO 21 |

| SCL | GPIO 22 |



```text

&#x20;      ESP32                 SH1106 OLED

&#x20;   ┌──────────┐            ┌──────────┐

&#x20;   │          │            │          │

&#x20;   │     3.3V ├────────────┤ VCC      │

&#x20;   │      GND ├────────────┤ GND      │

&#x20;   │   GPIO21 ├────────────┤ SDA      │

&#x20;   │   GPIO22 ├────────────┤ SCL      │

&#x20;   │          │            │          │

&#x20;   └──────────┘            └──────────┘

```



Default OLED I2C address: `0x3C`



Check the pin labels on your particular display module before connecting it.



\---



\## 📚 Software Requirements



\- Arduino IDE

\- ESP32 Arduino board package

\- Adafruit GFX Library

\- Adafruit SH110X

\- Adafruit BusIO



\### Library Installation



Open Arduino IDE and navigate to:



\*\*Sketch → Include Library → Manage Libraries\*\*



Search for and install:



```text

Adafruit GFX Library

Adafruit SH110X

Adafruit BusIO

```



\---



\## 🚀 Quick Start



\### Step 1 — Download the Project



```bash

git clone https://github.com/MeSayan-0/esp32-oled-music-visualizer.git

```



Alternatively, download the repository using:



\*\*Code → Download ZIP\*\*



\### Step 2 — Open the Firmware



Open:



```text

DraculaCinemaV9.ino

```



If Arduino IDE requests a matching sketch folder, allow it to create the `DraculaCinemaV9` folder.



\### Step 3 — Configure Arduino IDE



```text

Board: ESP32 Dev Module

Port: Your ESP32 COM port

```



\### Step 4 — Connect the Hardware



Connect the OLED to the ESP32 according to the wiring table.



\### Step 5 — Upload



Connect the ESP32 using a USB data cable.



Click Upload in Arduino IDE.



\### Step 6 — Enjoy



Start the animation and synchronize the corresponding music externally.



\---



\## ⚙️ Customization



The firmware is designed to be customizable.



You can experiment with:



\- Different songs and text sequences

\- Lyric timing and animation duration

\- Background visual engines

\- Text entrance effects

\- Particle behavior

\- Rotation speed

\- Lyric box padding

\- Display frame rate

\- Optional LED effects



\### Example Configuration



```cpp

static constexpr bool ENABLE\_LEDS = false;

static constexpr bool AUTO\_START = true;

static constexpr bool LOOP\_PLAYBACK = false;

static constexpr bool INCLUDE\_REFRAIN = true;

```



\### Lyric Box Configuration



```cpp

static constexpr int LYRIC\_PADDING\_X = 4;

static constexpr int LYRIC\_PADDING\_Y = 3;

```



Modify these values according to your preferred visual style.



\---



\## 🎵 Music Synchronization



This project uses a predefined, time-based animation sequence.



The ESP32 does not stream or play the original music recording.



The music is played separately and synchronized with the display animation.



This version is not a microphone-based or real-time audio frequency visualizer.



\---



\## 📁 Repository Structure



```text

esp32-oled-music-visualizer/

│

├── DraculaCinemaV9.ino

└── README.md

```



\---



\## 🔬 Engineering Concepts



This project demonstrates practical applications of:



\- Embedded C++ programming

\- I2C communication

\- Framebuffer rendering

\- Computer graphics

\- Coordinate transformations

\- 3D perspective projection

\- Higher-dimensional geometry

\- Trigonometric functions

\- Particle simulation

\- Time-based animation scheduling

\- Resource-constrained embedded systems



\---



\## 🛠️ Troubleshooting



\### OLED remains blank



\- Check VCC and GND connections.

\- Verify SDA and SCL pins.

\- Confirm the I2C address.

\- Ensure the correct SH1106 library is installed.



\### Firmware upload fails



\- Select the correct COM port.

\- Use a USB data cable.

\- Check the ESP32 board selection.

\- Hold the BOOT button during connection if necessary.



\### Animation timing is incorrect



\- Verify the starting point of the external audio.

\- Adjust the lyric timing values.

\- Keep the external music playback speed unchanged.



\---



\## 🔮 Future Development



\- \[ ] Additional music animation sequences

\- \[ ] Real-time audio-reactive mode

\- \[ ] Microphone-based beat detection

\- \[ ] Bluetooth animation control

\- \[ ] Wi-Fi configuration interface

\- \[ ] Custom animation editor

\- \[ ] Larger OLED and TFT display support

\- \[ ] User-defined visual presets



These are proposed future features, not currently implemented functionality.



\---



\## 🤝 Contributing



Contributions, ideas and improvements are welcome.



If you create your own animation sequence or improve the rendering engine, consider opening an issue or pull request.



Any contributions must respect the applicable permissions and licenses of the original code.



\---



\## 📜 Credits \& Copyright



\*\*Hardware implementation and project customization\*\*



Sayan Hazra — Ganak.io



Reference visualizer concepts and code:

TechTadka360 / Afxlabz.



Additional firmware development assisted by AI tools.



\*\*Music inspiration:\*\* Dracula — Tame Impala.



The original music recording is not distributed with this repository.



All rights to the original music and lyrics belong to their respective copyright holders.



Third-party code remains subject to its original licensing and attribution requirements. Public visibility does not itself grant permission to redistribute or reuse copyrighted material.



\---



\## 👨‍💻 About the Creator



<div align="center">



\### SAYAN HAZRA



Electronics \& Communication Engineering



Embedded Systems • Robotics • IoT • Creative Engineering



\[!\[GitHub](https://img.shields.io/badge/GitHub-MeSayan--0-181717?style=for-the-badge\&logo=github)](https://github.com/MeSayan-0)



\[!\[Instagram](https://img.shields.io/badge/Instagram-Ganak.io-E4405F?style=for-the-badge\&logo=instagram\&logoColor=white)](https://www.instagram.com/ganak.io/)



</div>



\---



\## ⭐ Support This Project



If this project inspired you:



\- Star this repository.

\- Share it with your engineering friends.

\- Build your own version.

\- Suggest the next song.

\- Follow Ganak.io for more creative technology projects.



<div align="center">



\### GANAK.IO



\*\*Explore. Learn. Build.\*\*



\*Turning engineering into experiences.\*



Made with curiosity, code and creativity.



</div>



