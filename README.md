# Low-Cost Arduino Uno Oscilloscope & Function Generator

![Arduino](https://img.shields.io/badge/Platform-Arduino_Uno-00979D?logo=arduino&logoColor=white)
![C++](https://img.shields.io/badge/Language-C%2B%2B-00599C?logo=cplusplus&logoColor=white)
![Hardware](https://img.shields.io/badge/Analog-RC_Filter_%2B_LM358P-orange)

A low-cost educational instrumentation system built around an **Arduino Uno** (ATmega328P) that integrates a **real-time digital oscilloscope** and a **multi-mode function generator** (sine, square, and variable DC output). The hardware combines PWM waveform synthesis, passive RC low-pass filtering, and an **LM358P** operational amplifier configured as a voltage follower (buffer) for impedance isolation, validated against commercial benchtop laboratory equipment.

---

## Hardware & Experimental Results

### Prototype Circuit (Breadboard Implementation)
![Prototype Circuit](figures/Foto_proyecto1.jpg)

### Waveform Synthesis & Benchtop Validation
| Commercial Oscilloscope Verification | Arduino Serial Plotter Output |
| :---: | :---: |
| ![Benchtop Oscilloscope](figures/foto_cuadrado_osciloscopio.jpg) | ![Filtered Sine Wave](figures/generador_sinusoidal.png) |

---

## Key Features

* **Dual-Function Instrumentation:** Simultaneous analog signal acquisition (10-bit ADC, $0\text{–}5\text{ V}$) and waveform generation (8-bit PWM + analog filtering) controlled via a 3-way DIP switch.
* **Analog Signal Conditioning:** Passive RC low-pass filters smooth high-frequency PWM pulses into continuous analog waveforms, followed by an **LM358P unity-gain buffer** to isolate the filter stage from load impedance.
* **Four Operating Modes:**
  * **Sine Wave Generator:** Real-time synthesis via `micros()` and $\sin(2\pi f t)$, streaming ideal reference vs. filtered analog feedback.
  * **Square Wave Generator:** Phase-locked square wave output ($0\text{–}5\text{ V}$) with live feedback monitoring.
  * **External Oscilloscope:** Samples external circuits (tested on an RLC node and a $1.6\text{ V}$ DC reference) at `115200` baud for real-time visualization in the Arduino IDE *Serial Plotter*.
  * **Variable DC Source:** Filtered PWM reference voltage configurable in software ($0\text{–}5\text{ V}$).

---

## Theoretical Background & Sampling Limits

### 1. Nyquist–Shannon Sampling Criterion
Faithful reconstruction of a band-limited signal requires a sampling rate $f_s$ at least twice the highest frequency component $f_{\max}$:

$$f_s \ge 2 f_{\max}$$

* **Hardware ADC ceiling:** A standard Arduino Uno `analogRead()` conversion takes approximately $100\ \mu\text{s}$, placing the theoretical single-channel limit near $f_s \approx 10\text{ kHz}$ ($f_{\max} \approx 5\text{ kHz}$ before aliasing).
* **Implemented streaming rate:** In the current sketch, four analog channels are sampled per loop with a $10\text{ ms}$ stability delay (`delay(10)`) for clean rendering in the *Serial Plotter*, giving an effective sampling rate of $\sim 100\text{ Hz}$—well suited for low-frequency educational signals such as the default $10\text{ Hz}$ generated waveforms. Removing the delay and restricting reads to a single channel approaches the higher ADC hardware ceiling.

### 2. PWM-to-Analog Conversion
Because the Arduino Uno lacks a true DAC, continuous voltages are synthesized by varying the duty cycle of a PWM output and averaging it through an RC low-pass filter with cutoff frequency $f_c = \dfrac{1}{2\pi RC}$, chosen below the PWM carrier frequency and above the target signal frequency.

---

## Hardware Architecture & Pinout

### Bill of Materials
* Arduino Uno (ATmega328P) + USB A–B cable
* LM358P dual operational amplifier (configured as voltage follower)
* Passive components: resistors ($1\text{ k}\Omega$, $10\text{ k}\Omega$), $100\text{ k}\Omega$ potentiometers, ceramic/electrolytic capacitors ($0.47\ \mu\text{F}$ to $10\text{ }\mu\text{F}$), optional inductor for LC filtering
* 3-channel DIP switch, breadboards, and jumper wires

### Pin Mapping

| Signal / Label | Arduino Pin | Direction | Function |
| :--- | :---: | :---: | :--- |
| `SEL0_PIN` | `D2` | Input (`INPUT_PULLUP`) | Toggles Sine (`HIGH`) vs. Square (`LOW`) generator |
| `SEL1_PIN` | `D3` | Input (`INPUT_PULLUP`) | Active `LOW` — External oscilloscope mode |
| `SEL2_PIN` | `A3` | Input (`INPUT_PULLUP`) | Active `LOW` — DC voltage source mode |
| `PWM_SENO` | `D9` | Output (PWM) | Sine wave PWM signal to RC filter + LM358P |
| `PWM_CUAD` | `D10` | Output (PWM) | Square wave PWM output |
| `PWM_DC` | `D6` | Output (PWM) | DC voltage PWM output |
| `EXT2_PIN` | `A0` | Analog Input | Main external oscilloscope probe ($0\text{–}5\text{ V}$ max) |
| `SENO_PIN` | `A5` | Analog Input | Filtered sine wave feedback channel |
| `CUAD_PIN` | `A2` | Analog Input | Filtered square wave feedback channel |
| `EXT_PIN` | `A4` | Analog Input | Auxiliary analog channel |

> **Hardware Safety Note:** The Arduino Uno ADC only tolerates voltages in the **$0\text{ V}$ to $5\text{ V}$** range. External AC or higher-voltage signals must be level-shifted and attenuated before connecting to `A0` or `A4`.

---

## Getting Started

1. Clone this repository and open `oscilloscope_generator.ino` in the **Arduino IDE**.
2. Connect your Arduino Uno, select **Board: Arduino Uno** and the corresponding COM/USB port, and click **Upload**.
3. Open **Tools → Serial Plotter** and set the baud rate to **`115200`**.
4. Use the DIP switches (`SEL0`, `SEL1`, `SEL2`) to switch live between Sine, Square, DC, and External Oscilloscope modes.

---

## Repository Structure

```text
arduino-oscilloscope/
├── oscilloscope_generator.ino        # Arduino firmware (waveform synthesis + ADC acquisition)
├── docs/
│   └── informe_osciloscopio.pdf      # Full laboratory report (Spanish)
├── figures/
│   ├── Foto_proyecto1.jpg            # Breadboard hardware setup
│   ├── foto_cuadrado_osciloscopio.jpg# Benchtop oscilloscope validation
│   └── generador_sinusoidal.png      # Filtered waveform in Serial Plotter
└── README.md
```

---

## Author

**Martin Ezequiel Guerrero Guamán**  
B.S. in Physics & Mathematics — Universidad San Francisco de Quito (USFQ)  
Course: *FIS 3001 Scientific Instrumentation*
