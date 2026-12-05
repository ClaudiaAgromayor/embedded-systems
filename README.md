# electronic-systems

Embedded C on a dsPIC33FJ32MC202 microcontroller, from the *Electronic Systems* course (M.Sc., ICAI, Universidad Pontificia Comillas). The repository has two parts:

- [`reflex-game/`](reflex-game): the final project, a reaction-time game with force sensors, a buzzer, LEDs and a display.
- [`labs/`](labs): the course laboratories (digital inputs and outputs, timers, PWM and interrupts).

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
- `config.c` and `config.h` (clock setup) were provided by the course and are not copied into `reflex-game/`; use the ones in `labs/lab2-digital-io/` (same course library).
- Sources only: no compiled output or MPLAB X project files. Create a dsPIC33FJ32MC202 project with the XC16 compiler and add these files plus `config.c` and `config.h`.
- Written for the course board; it has not been tested on other hardware.

## Course laboratories (`labs/`)

The labs of the Electronic Systems course on the dsPIC33FJ32MC202 board. Only the source files are kept here (lab 2 and lab 4; lab 4 builds on the timer and PWM modules of lab 3).

- `labs/lab2-digital-io/`: digital inputs and outputs. Read a pushbutton and drive LEDs; configure ports and manage digital signals.
- `labs/lab4-interrupts/`: timers, PWM and interrupts. Reusable timer and PWM modules, and hardware interrupts to generate PWM signals and move LEDs and servomotors without blocking the main program.

To build any of them: create an MPLAB X project for the dsPIC33FJ32MC202 with the MPLAB XC16 compiler, add the files of the folder, then compile, debug or simulate in MPLAB X and program the board.
