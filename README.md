\# ESP32 OLED Music Visualizer



\*\*When Code Meets Music\*\*



A cinematic music visualization project built using an ESP32 and a 1.3-inch SH1106 OLED display. This project combines kinetic typography, procedural 3D graphics, particle physics and time-synchronized lyric animations to create an immersive visual experience on a tiny monochrome screen.



Developed and customized by \*\*Sayan Hazra | Ganak.io\*\*



\## Features



\- 15 procedural background animation engines

\- Cinematic kinetic typography

\- Rotating 3D wireframe cube

\- 4D tesseract visualization

\- Gravitational black hole animation

\- 3D vortex tunnel

\- Matrix digital rain

\- Hyperspace star warp

\- Tesla lightning effects

\- Particle explosions and shockwaves

\- Dynamic lyric boxes with clear text

\- Directional text entrances and zoom effects

\- Customizable animation timeline

\- Optional external LED synchronization



\## Hardware Required



| Component | Quantity |

|---|---:|

| ESP32 Dev Module | 1 |

| SH1106 1.3-inch I2C OLED (128×64) | 1 |

| Breadboard | 1 |

| Jumper wires | 4 |

| USB cable | 1 |



\## Circuit Connections



| OLED Pin | ESP32 Pin |

|---|---|

| VCC | 3.3V |

| GND | GND |

| SDA | GPIO 21 |

| SCL | GPIO 22 |



\## Required Libraries



Install the following libraries using Arduino IDE Library Manager:



\- Adafruit GFX Library

\- Adafruit SH110X

\- Adafruit BusIO



Install the ESP32 board package through Arduino IDE Boards Manager.



\## Installation



1\. Download or clone this repository.

2\. Open the DraculaCinemaV9 folder.

3\. Open DraculaCinemaV9.ino in Arduino IDE.

4\. Install the required libraries.

5\. Select ESP32 Dev Module as the board.

6\. Connect the ESP32 using a USB cable.

7\. Select the appropriate COM port.

8\. Compile and upload the firmware.

9\. Play the corresponding music externally and synchronize it with the OLED animation.



\## How It Works



The ESP32 renders procedural graphics and animated typography directly on a 128×64 OLED display.



A predefined timeline controls the lyric changes, background animations, particle effects and cinematic transitions.



The visualizer does not require an internet connection or external image storage.



The music is played externally. This project uses predefined animation timing rather than real-time audio analysis.



\## Customization



The firmware can be modified to support different songs, lyric sequences, visual effects and animation durations.



Explore the lyric timeline and background animation functions inside the Arduino sketch to create your own music visualization.



\## Project Demo



Watch the project on Instagram:



https://www.instagram.com/ganak.io/



\## Credits



Project customization and hardware implementation: Sayan Hazra — Ganak.io.



Reference visualizer concepts and code: TechTadka360 / Afxlabz.



Additional firmware development assisted by AI tools.



Music reference: Dracula — Tame Impala.



Music recordings are not distributed with this repository. All music rights belong to their respective copyright holders.



Third-party code remains subject to its applicable original license and attribution requirements.



\## Support



If you enjoyed this project, consider giving the repository a star.



Follow Ganak.io for more electronics, embedded systems, robotics and creative engineering projects.



\*\*Explore. Learn. Build.\*\*

