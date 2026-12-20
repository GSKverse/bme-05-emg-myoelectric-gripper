# EMG Muscle Monitor & Myoelectric Gripper

**Surface-EMG envelope normalised to %MVC by a two-step calibration, driving an LED bar and a servo gripper with hysteresis.**

[![Compile firmware](https://github.com/GSKverse/bme-05-emg-myoelectric-gripper/actions/workflows/compile.yml/badge.svg)](https://github.com/GSKverse/bme-05-emg-myoelectric-gripper/actions/workflows/compile.yml) ![Biomedical](https://img.shields.io/badge/Biomedical-project-b91c1c) ![Arduino](https://img.shields.io/badge/-Arduino-00979D) ![C++](https://img.shields.io/badge/-C%2B%2B-00599C) ![EMG](https://img.shields.io/badge/-EMG-b91c1c) ![Servo](https://img.shields.io/badge/-Servo-6b7280) ![License: MIT](https://img.shields.io/badge/license-MIT-green)

![System architecture](docs/architecture.svg)

## Overview

Surface electromyography (sEMG) picks up the electrical activity of contracting muscle. Here a
MyoWare sensor provides the rectified, integrated **envelope**; the Arduino normalises it to
**percent of maximum voluntary contraction (%MVC)** using a rest/max calibration, so the controller
works across different users and electrode placements. The output drives a 5-LED bar and a servo
gripper with **hysteresis**: the basic proportional/threshold control used in myoelectric
prosthetic hands.

### Key features

- 500 Hz sampling of the MyoWare envelope
- Two-step calibration: 3 s rest + 3 s MVC (button to redo)
- Normalised activation 0–100 %MVC
- Close > 40 %, open < 25 % (no chatter)
- 5-LED activation bar graph
- CSV log for biofeedback studies

## Signals

![Animated signal view](docs/signals.svg)

## How it works

$$\%MVC = 100 \cdot \frac{e - e_{rest}}{e_{MVC} - e_{rest}}$$

where *e* is the smoothed envelope. Normalisation matters because raw EMG amplitude varies
widely with skin impedance, fat thickness and electrode placement. **Hysteresis** (two thresholds)
stops the gripper flickering when activation hovers near one threshold, the same reason a
thermostat has a dead band.

## Hardware

### Bill of materials

| Qty | Component | Purpose |
|---|---|---|
| 1 | Arduino Uno | Controller |
| 1 | MyoWare muscle sensor + electrodes | sEMG front-end |
| 1 | SG90/MG90S servo + 3D-printed gripper | Actuator |
| 5 | LEDs + 220 Ω | Activation bar |
| 1 | Push button | Recalibrate |

### Wiring

![Wiring diagram](docs/wiring.svg)

<details><summary>Pin map</summary>

| Arduino pin | Module | Module pin |
|---|---|---|
| `5V` | MyoWare | + |
| `GND` | MyoWare | - |
| `A0` | MyoWare | SIG |
| `D9` | Servo | SIG |
| `5V` | Servo | V+ |
| `GND` | Servo | GND |
| `D3` | LED bar | L1 |
| `D4` | LED bar | L2 |
| `D5` | LED bar | L3 |
| `D6` | LED bar | L4 |
| `D7` | LED bar | L5 |
| `D2` | Cal button | Pin A |
| `GND` | Cal button | Pin B |

</details>

## Firmware


| Sketch | Target | Build size (avr-gcc -Os) |
|---|---|---|
| [`firmware/emg_gripper/emg_gripper.ino`](firmware/emg_gripper/emg_gripper.ino) | Arduino Uno (ATmega328P) | flash 7350 B (23%), RAM 265 B (13%) |

**Build**

```bash
arduino-cli core install arduino:avr
arduino-cli lib install "Servo"
arduino-cli compile --fqbn arduino:avr:uno firmware/emg_gripper
```

Every push is compiled automatically by GitHub Actions ([`compile.yml`](.github/workflows/compile.yml)).

### Serial output (115200 baud)

```text
# rest=84.20 mvc=690.35
time_ms,raw,activation_pct,gripper
9050,402,52.4,1
```

## Verification plan

| Test | Method | Pass criterion |
|---|---|---|
| Calibration | Three users, same firmware | All reach > 80 %MVC on hard squeeze |
| Hysteresis | Hold activation near 35 % | Gripper does not chatter |
| Fatigue | Repeated squeezes for 2 min | Document envelope drop (muscle fatigue) |

## Safety & limitations

**Not a medical device.** This is an educational prototype. It has not been validated against clinical standards (e.g., IEC 60601, ISO 80601) and must not be used for diagnosis, monitoring or treatment decisions. Power the circuit from a battery or an isolated USB supply (laptop on battery) whenever electrodes or sensors touch a person; never connect body electrodes to mains-powered equipment.

## Roadmap

- [ ] Two-channel (flexor/extensor) open/close control
- [ ] Proportional grip speed

## Repository layout

```text
.github/workflows/compile.yml
.gitignore
LICENSE
README.md
docs/architecture.svg
docs/signals.svg
docs/wiring.svg
firmware/emg_gripper/emg_gripper.ino
```

---

**BME-05 · Biomedical Electronics** — ⬅️ Previous: [Wearable Fall-Detection System](https://github.com/GSKverse/bme-04-mpu6050-fall-detection) · 🏠 [All projects](https://github.com/GSKverse) · Next: [Galvanic Skin Response Stress Monitor](https://github.com/GSKverse/bme-06-gsr-stress-monitor) ➡️


<sub>© 2026 Gudipudi Sravan Kumar · MIT License</sub>
