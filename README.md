# dspic33-reflex-game

A reaction-time game on a dsPIC33FJ32MC202 microcontroller, written in embedded C (MPLAB X, XC16), plus the laboratories of the *Electronic Systems* course (M.Sc., ICAI, Universidad Pontificia Comillas).

## The reflex game (`reflex-game/`)

One of three external LEDs lights up at random. The player has to hit the matching force-sensitive resistor (FSR) as fast as possible. Each hit scores a point, the buzzer beeps, and a new, different LED lights up. A game lasts 20 seconds and the last score stays on the display.

| Part | Pin | Role |
|---|---|---|
| 3 force sensors (FSR) | AN0, AN1, AN4 | The targets; a hit is a force above a threshold after sensor linearisation |
| Potentiometer | AN5 | Sets the buzzer period |
| Buzzer | RB6 | Driven by PWM, 100 ms beep per hit |
| 4-digit display (TM1637) | RB8, RB9 | Shows the score |
| Push button | RB10 | Starts a new game |
| External LEDs | RB13, RB14, RB15 | Show the random target |

How the code is organised (about 500 lines in 5 modules):

- `main.c`: a two-state machine (idle and playing), random target selection, hit detection, and the Timer 1 interrupt (0.1 ms tick) that counts the 20 seconds and the beep length.
- `adc.c`: configures the analogue pins and reads them with the ADC and its interrupt; `interpolarSensor` linearises the FSR reading.
- `pwm.c`: PWM for the buzzer (period and duty cycle in tenths of a millisecond).
- `timer.c`: Timer 1 setup.
- `display.c`: a bit-banged driver for the TM1637 display.

Notes:

- It is a team project of three students (authors as in the header of `main.c`).
- `config.c` and `config.h` (clock setup) were provided by the course and are not copied here; the ones in `P2.X/` are the same course library.
- Not included: the compiled output and the MPLAB X project folders.
- Written for the course board; it has not been tested on other hardware.

## Course laboratories (dsPIC33, embedded C)
This course provided hands-on experience designing and coding in C embedded control systems, bridging hardware–software integration with concepts applicable to data acquisition, real-time processing, and automation. 

## Laboratories: 
### Lab 2 - Digital Inputs and Outputs: 
Learn to program the microcontroller to read digital inputs from a pushbutton and control LEDs as digital outputs. Gain experience creating projects, configuring ports, and managing digital signals.

### Lab 3 - Timers and PWM: 
Configure and use timers to generate precise timing signals and PWM outputs. Develop reusable timer functions and control LEDs and servomotors with varying frequencies and duty cycles.

### Lab 4 - Interruptions: 
Understand and implement hardware interrupts to handle simultaneous synchronous and asynchronous tasks efficiently. Use interrupts to generate PWM signals and control LEDs and servos without blocking the main program.

### Lab 5 - Light Intensity Control: 
Design a complete system with a light-dependent resistor and an incandescent bulb. Measure light intensity via ADC, linearize sensor output, and generate PWM signals to modulate bulb brightness according to ambient light levels.

## Set up for laboratory:
To set up each laboratory in general:

1. Hardware Preparation:
* Start by soldering the provided electronic components onto the PCB development board, including surface-mount and through-hole components. This board features a microcontroller (dsPIC33FJ32MC202) as the core.
* Verify correct assembly by checking component placement and polarity.

2. Software Setup:
* Install the MPLAB® X IDE development environment (compatible with Windows, macOS, Linux).
* Install the MPLAB XC16 compiler for 16-bit microcontrollers (specifically supports dsPIC33 family).

3. Project Creation:
* In MPLAB X IDE, create a new project selecting the dsPIC33FJ32MC202 microcontroller.
* Configure the project with the XC16 compiler and licensed debugger programmer.

4. Development Process:
* Compile and link the programs into machine code.
* Debug or simulate the program within MPLAB IDE before running on hardware.

This workflow remains consistent across all labs, allowing you to progressively develop, test, and deploy embedded C applications on the development board.
