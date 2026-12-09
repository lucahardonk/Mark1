# Mark1

My first attempt at building a humanoid robot, starting from the arm: a 3D-printed robotic arm moved by very low-cost motors and drivers, inspired by James Bruton's *Performance Robot*.

![Type: Personal experiment](https://img.shields.io/badge/Type-Personal%20experiment-blue)
![Status: Discontinued](https://img.shields.io/badge/Status-Discontinued-lightgrey)
![Category: Robotics](https://img.shields.io/badge/Category-Robotics-red)
![ESP32](https://img.shields.io/badge/ESP32-E7352C?logo=espressif&logoColor=white)
![SolidWorks](https://img.shields.io/badge/CAD-SolidWorks-DA291C)

![Mark1 humanoid poster: red 3D-printed arm on the desk with the CAD model on screen](project_poster.png)

## 📚 Contents

- [Project Description](#project-description)
- [How it works](#operation)
- [Technology and engineering decisions](#technology)
- [Project structure](#structure)
- [File guide](#files)
- [Installation and setup](#setup)
- [Project photos](#photos)
- [Hardware and components](#hardware)
- [Authors and contributions](#authors)
- [Future work](#future)

<a id="project-description"></a>
## 🎯 Project Description

My long-term goal is humanoid robotics, and Mark1 was my first real step towards it. I chose to start with a single arm because it holds most of the hard problems on a smaller scale:
- driving joints with motors
- closing the loop with encoders
- building a structure that is light but stiff

I wanted to learn the basics of controlling motors and drivers while keeping costs as low as possible.

<a id="operation"></a>
## ⚙️ How It Works

- **Joints:** the arm hangs from a shoulder and has a forearm and wrist. Each joint is driven by a motor through 3D-printed herringbone gears, and shafts turn on bearings.
- **Position sensing:** each joint has an encoder, so the controller knows where the joint is.
  - In the test firmware, the ESP32 reads a quadrature encoder.
  - An AS5600 magnetic sensor gives an absolute 360° angle.
- **Control:** I send simple serial commands to the ESP32 and it moves the joint to match:

  | Command | Action |
  | --- | --- |
  | `a` | Return to zero |
  | `b` / `c` | Move ±2000 encoder steps |
  | `d` / `e` | Move ±6000 encoder steps |
  | `f` | Print the current position |

  A number after the letter sets the speed (PWM). The motor stops when the encoder count is reached.

<a id="technology"></a>
## 🛠️ Technology and Engineering Decisions

| Technology or component | Role in this build | What I personally did |
| --- | --- | --- |
| Low-cost brushless motors + FOC drivers | Joint actuation at minimum cost | Selected the motors and drivers and learned to control them |
| DC gear motors + BTS7960 H-bridge | Forearm joints | Wrote the ESP32 PWM driver and encoder-based moves ([`esp32_motor_pin_piu_encoder_wireless.ino`](software/esp32_motor_pin_piu_encoder_wireless/esp32_motor_pin_piu_encoder_wireless.ino)) |
| ESP32 | Joint controller | Programmed LEDC PWM channels, encoder reading and the serial command set |
| Quadrature encoder / AS5600 magnetic encoder | Joint position feedback | Integrated both and wrote the angle-averaging test ([`encoder_magnetico_360_base.ino`](software/encoder_magnetico_360_base/encoder_magnetico_360_base.ino)) |
| SolidWorks | Full arm, shoulder and torso design | Modelled every part and assembly in [`My_3D_complete_model/`](My_3D_complete_model) |
| 3D printing + 20×20 aluminium extrusions | Structure, gears and housings | Printed and assembled the arm |

### 🔍 Engineering Spotlight: Encoder-closed joint moves on an ESP32

**Why I used it:** a geared joint without feedback has no idea where it is. To get repeatable positions from cheap motors, I needed to close the loop myself.

**Implementation:**
- The ESP32 drives the H-bridge with two hardware PWM channels, one per direction.
- It reads the encoder with the `Encoder` library.
- On a move command, it records the starting count and drives the motor until the target number of steps has passed, then brakes.
- This simple "bang-bang to target" approach was enough to learn what really matters for precise movement: backlash in the printed gears, flex in the structure and motor inertia.

<a id="structure"></a>
## 🔧 Project Structure

```
PC (serial commands) ──▶ ESP32 ──PWM L/R──▶ motor driver ──▶ joint motor ──▶ printed gears ──▶ joint
                           ▲                                                            │
                           └────────────── encoder (quadrature / AS5600) ◀──────────────┘
```

The mechanical design covers much more than what was built. The CAD includes the shoulder, the clavicle bar, the spine and a linear axis for the torso, as a base for the full humanoid.

<a id="files"></a>
## 📁 File Guide

| File or folder | Why open it? |
| --- | --- |
| [`My_3D_complete_model/`](My_3D_complete_model) | All SolidWorks parts and assemblies. Start from `My_assieme_completo.SLDASM`; 2D drawings are in `disegni/` |
| [`software/`](software) | ESP32/Arduino test sketches: motor + encoder control, the BTS7960 PWM test, the AS5600 magnetic encoder |
| `pcb/ethrnet_exdender/` | Fritzing project and Gerber files for an Ethernet extender board |
| `essential_reference_model.SLDPRT`, `essential_manifacturing_components.SLDPRT` | Reference geometry used for the design |
| `PerformanceRobots-master/` | James Bruton's original Performance Robot code and CAD, kept as reference (see its `LICENSE`) |

<a id="setup"></a>
## 🚀 Installation and Setup

**Requirements:**
- **Software:** Arduino IDE with ESP32 support, plus the `Encoder` and `AS5600` libraries.
- **CAD:** SolidWorks to open the models.

1. **Prepare:** connect the motor driver's two PWM inputs to GPIO 17 and GPIO 5, and the encoder to GPIO 32/33.
2. **Configure:** adjust the step counts in `moveBraccio()` to your joint's gear ratio.
3. **Run:** flash `esp32_motor_pin_piu_encoder_wireless.ino` and open the serial monitor at 9600 baud.
4. **Verify:** send `f` to read the position, then `b150` to move the joint 2000 steps at PWM 150.

<a id="photos"></a>
## 🖼️ Project Photos

![Mark1 arm hanging from its test mount next to the 3D printer](5819073343804608882.jpg)

*The arm hanging from its test mount, which shows the printed herringbone gears and the motors at each joint.*

![Mark1 arm on the desk in front of its SolidWorks model](5819073343804608883.jpg)

*The arm on the desk, with its SolidWorks model on the screen behind it.*

<a id="hardware"></a>
## 🧩 Hardware and Components

| Component | Quantity | Function |
| --- | ---: | --- |
| ESP32 dev board | 1 | Joint controller |
| Low-cost brushless motor + FOC driver | — | Joint actuation |
| DC gear motor + BTS7960 H-bridge | — | Forearm joint actuation |
| Quadrature encoder / AS5600 magnetic encoder | — | Joint position feedback |
| 3D-printed parts (gears, housings, links) | — | Arm structure and transmission |
| 20×20 aluminium extrusions, threaded rods, bearings | — | Frame and joint axes |

<a id="authors"></a>
## 👤 Authors and Contributions

- **Luca Hardonk** did the mechanical design in SolidWorks, 3D printing and assembly, the electronics, and the ESP32 control firmware.
- Inspired by **James Bruton**'s [Performance Robot](https://www.youtube.com/watch?v=BWW-6_NYBBA&list=PLpwJoq86vov-vjlb1OEefk8BDxUmujIxM). His original code and CAD are included in `PerformanceRobots-master/` for reference only.

<a id="future"></a>
## 🔭 Future Work

The arm was **discontinued**: it ended up too weak and too heavy for real applications. These are the lessons I took from it.

- **What I learned:**
  - **Hardware design gets complex fast.** Every new part you connect adds load, play and wiring to the parts that were already there.
  - **Plastic deformation is very bad for precision.** Printed parts flex and creep under load, which is the opposite of the sturdy, precise movement a robot needs.
- **What I'd do differently:**
  - Use stiffer materials or metal reinforcement where loads concentrate.
  - Put the motors as close to the body as possible to keep the arm's moving mass low.
  - Size the motors for the real payload before building.
