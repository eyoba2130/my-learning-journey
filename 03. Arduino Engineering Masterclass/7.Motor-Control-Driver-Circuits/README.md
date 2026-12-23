# Chapter 7: Motor Control and Driver Circuits 
> Driving motors safely with transistors, MOSFETs and driver boards.
> Part of the **Arduino Engineering Masterclass**.

Motors are the "muscles" of every robot, RC airplane and drone. They need far more current than an Arduino pin can give, they generate voltage spikes when switched off, and they create electrical noise. This chapter explains how to control them correctly: from a single transistor to H-bridges, motor driver boards, servos, ESCs and brushless motors.

> Assumes a 5V Arduino Nano/Uno (ATmega328P).

## Learning Objectives
- Explain how a DC motor works and why it needs a driver
- Use transistors, MOSFETs and H-bridges as switches
- Control speed and direction with PWM using L298N and TB6612FNG
- Control servos, ESCs and BLDC motors; diagnose motor faults

---

## 7.1 DC Motor Working Principle

A brushed DC motor has a rotating **armature** (coils), a fixed **magnetic field** (permanent magnets), and a **commutator with brushes** that reverses the current in the coils as it turns, keeping the torque in one direction.

Key relationships:
- **Speed** is roughly proportional to the applied voltage.
- **Torque** is roughly proportional to the current.
- **Reversing polarity reverses direction.**
- **Back-EMF:** a spinning motor also acts as a generator, producing a voltage that opposes the supply. This is why current is lowest at full speed with no load.
- **Starting/stall current:** when the shaft is stopped or blocked there is no back-EMF, so current is at its **maximum**, often many times the normal running current. Size your driver, wires and supply for stall current, or add current limiting.

Always read the motor's rated voltage, no-load current and stall current (from its datasheet or by measuring with a multimeter in series).

## 7.2 Transistor as a Switch

A bipolar transistor (NPN) lets a small base current switch a larger collector current.

- **Cutoff:** no base current → switch OFF.
- **Saturation:** enough base current → switch fully ON (Vce about 0.2 V for small signal transistors).

**Base resistor:** for saturation, use a "forced gain" of about 10 (much lower than the transistor's hFE):

`Ib = Ic / 10`, then `Rb = (Vpin − 0.7 V) / Ib`

Example: motor current 100 mA → Ib = 10 mA → Rb = (5 − 0.7) / 0.01 = 430 Ω → use 470 Ω.

| Transistor | Approx. max current | Notes |
|---|---|---|
| BC547 | 100 mA | Small signals only |
| 2N2222 | 600 mA | Small motors, relays |
| TIP120 (Darlington) | about 5 A | Needs very little base current, but drops about 1.2–2 V and gets hot |

Wiring (low-side switch):

```
Arduino pin ──[Rb]── Base
Motor + ── supply +
Motor − ── Collector ;  Emitter ── GND (common with Arduino)
Flyback diode across the motor (cathode to supply +)
```

Transistors are fine for small loads; for bigger loads use a MOSFET.

## 7.3 MOSFET Motor Control

A MOSFET is controlled by **voltage at the gate**, not by current, so it draws almost no current from the Arduino pin and wastes little power when ON.

- Choose a **logic-level N-channel MOSFET** that is fully ON at Vgs = 5 V (e.g. IRLZ44N, IRLB8721, or similar). Parts such as IRF540 or IRFZ44N usually need about 10 V on the gate to turn on fully and will overheat on a 5 V pin.
- **Rds(on)** is the ON resistance: heat = `I² × Rds(on)`. A low value means little heat.
- Add a **gate resistor** (about 100–220 Ω) and a **pull-down resistor** (about 10 kΩ gate to source) so the gate never floats (e.g. during Arduino reset).
- Use a **flyback diode** across the motor.
- N-channel switches the **low side** (between the motor and GND). Switching the high side needs a P-channel MOSFET or a gate driver.

```cpp
const int MOTOR = 9;           // PWM pin → gate (through 100–220 Ω)
void setup() { pinMode(MOTOR, OUTPUT); }
void loop() {
  analogWrite(MOTOR, 128);     // about 50% speed
}
```

## 7.4 H-Bridge Circuits

A single switch only lets a motor spin one way. An **H-bridge** uses four switches around the motor to allow **both directions**.

```
 Supply +
 Q1    Q3
  ──M──
 Q2    Q4
 GND
```

| Q1 | Q4 | Q3 | Q2 | Result |
|---|---|---|---|---|
| ON | ON | OFF | OFF | Forward |
| OFF | OFF | ON | ON | Reverse |
| OFF | OFF | OFF | OFF | Coast (free spin) |
| low-side both ON | | | | Brake (motor terminals shorted) |

**Never turn on both switches on the same side (e.g. Q1 and Q2) at the same time.** This is **shoot-through**, a direct short between supply and ground that destroys the bridge. Driver ICs include protection and logic to prevent this; build your own only with care and dead-time.

## 7.5 L298N Motor Driver

The L298N is a dual H-bridge (two motors, or one stepper) built from older bipolar transistors.

- Motor supply: about 5–35 V; logic 5 V.
- Current: about 2 A continuous per channel (peak about 3 A) — with a heatsink.
- **Voltage drop about 2 V** per bridge, so a 6 V supply gives a motor only about 4 V; it is also inefficient and gets hot.
- Pins: `IN1`, `IN2` (direction, motor A), `ENA` (enable/PWM), `IN3`, `IN4`, `ENB`.
- **Jumpers:** the on-board 5 V regulator jumper is intended for motor supplies up to about 12 V. Above that, remove it and provide 5 V separately.
- Connect **GND of the driver, supply and Arduino together**.

| IN1 | IN2 | ENA | Result |
|---|---|---|---|
| HIGH | LOW | PWM/HIGH | Forward |
| LOW | HIGH | PWM/HIGH | Reverse |
| same | same | HIGH | Brake |
| any | any | LOW | Coast |

```cpp
const int ENA = 9, IN1 = 7, IN2 = 8;

void setup() {
  pinMode(ENA, OUTPUT); pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
}

void drive(int speed) {                 // −255 … +255
  if (speed >= 0) { digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW); }
  else            { digitalWrite(IN1, LOW);  digitalWrite(IN2, HIGH); speed = -speed; }
  analogWrite(ENA, speed);
}

void loop() {
  drive(200);  delay(2000);
  drive(0);    delay(500);
  drive(-200); delay(2000);
  drive(0);    delay(500);
}
```

## 7.6 TB6612FNG Motor Driver

A modern dual driver using **MOSFETs**, so it is much more efficient than the L298N.

- Motor supply (VM): about 4.5–13.5 V; logic (VCC): 2.7–5.5 V.
- Current: about 1.2 A continuous (3.2 A peak) per channel.
- Very small voltage drop, little heat, small size.
- Pins per motor: `AIN1`, `AIN2`, `PWMA` (and `BIN1`, `BIN2`, `PWMB`), plus **`STBY` which must be HIGH** or the outputs stay disabled.
- Best choice for small robots and low-voltage projects; use L298N or bigger drivers/MOSFET bridges for higher voltage/current.

## 7.7 PWM Motor Speed Control

PWM switches the motor fully ON and OFF very quickly. The **duty cycle** (percentage ON time) sets the average voltage and so the speed.

- `analogWrite(pin, 0–255)`: 255 = 100%, 128 = about 50%.
- Default frequencies (Uno/Nano): about 490 Hz (pins 3, 9, 10, 11) and about 980 Hz (pins 5, 6). The motor may **whine**: change the timer prescaler (e.g. Timer1 on pins 9/10 for about 31 kHz) to move it above hearing, if the driver supports that frequency.
- **Dead zone:** below a certain duty (often 20–40%) the motor won't start turning because of friction. Set a minimum start value.
- **Ramp speed** gradually instead of jumping, to reduce current spikes and mechanical stress:

```cpp
for (int s = 0; s <= 255; s += 5) { analogWrite(MOTOR, s); delay(20); }
```

Do not use PWM on a mechanical relay.

## 7.8 Servo Motor Control

(Basics in Chapter 5.6.)

- Position servo: `write(0–180)` or `writeMicroseconds(~500–2500)`.
- **Continuous-rotation servo:** the same signal sets **speed and direction** (about 1.5 ms = stop; shorter/longer = rotate each way). Trim the stop point.
- **Smooth movement:** change the angle a few degrees per loop with `millis()` timing instead of jumping.
- **Jitter fixes:** separate 5–6 V supply, common ground, 470–1000 µF capacitor across servo power, shorter signal wires, and avoid using `delay()`-heavy code that disturbs timing.
- Don't keep pushing a servo against a mechanical end stop (it draws stall current and overheats).

## 7.9 ESC (Electronic Speed Controller)

An ESC turns a servo-style throttle signal into the correct power for a motor.

- **Brushed ESC:** controls brushed motors (often with forward/reverse).
- **Brushless ESC:** produces three-phase output for BLDC motors.
- Input signal: about **1000 µs = off, 2000 µs = full throttle**, repeated at about 50 Hz.
- Specs: **current rating** (choose 20–30% above the motor's max), **battery cells** supported (2S = 7.4 V, 3S = 11.1 V, 4S = 14.8 V), **BEC** (5 V output for receiver; check amps), **low-voltage cutoff**.
- **Arming:** send minimum throttle after power-up, until the ESC beeps to confirm.
- **Throttle calibration** (when needed): the exact sequence differs between models; typically send full throttle at power-up, wait for the beeps, send minimum throttle, wait for the confirmation beeps. Always follow your ESC's manual.
- Connect ESC signal and ground to the Arduino (and ground common), and **do not power the Arduino from the BEC and USB at the same time** unless you know how it's protected.

```cpp
#include <Servo.h>
Servo esc;

void setup() {
  esc.attach(9);
  esc.writeMicroseconds(1000);   // arm
  delay(3000);
}

void loop() {
  esc.writeMicroseconds(1150);   // low throttle
}
```

> **Safety:** remove the propeller during all tests.

## 7.10 BLDC Motor Control

A brushless motor has no brushes; **electronics** do the commutation by energizing three phase windings in sequence (**6-step / trapezoidal commutation**, or smoother field-oriented control).

- **Sensored:** Hall sensors tell the controller the rotor position.
- **Sensorless:** the controller reads the back-EMF on the unpowered phase (typical for ESCs on drones and RC planes).
- **KV rating:** RPM per volt with no load. A high KV motor spins fast and suits small propellers; a low KV motor gives more torque with larger propellers.
- **Outrunner** (outer shell rotates) = high torque; **inrunner** = high speed.
- Wire order: swapping any two of the three phase wires reverses direction.
- In practice, drive BLDC motors with an **ESC**, not directly from Arduino pins.
- Choose motor, propeller, battery and ESC **together** (thrust, current draw, and temperature).

## 7.11 Motor Troubleshooting

| Symptom | Likely causes and checks |
|---|---|
| Motor doesn't move | No motor supply; ENABLE/STBY pin low; wrong pins; grounds not joined; duty cycle below dead zone; dead driver |
| Moves in only one direction | One input stuck; wrong wiring; damaged half of the bridge |
| Arduino resets when motor starts | Supply voltage dips or noise: separate supply for motors, add 100–470 µF + 100 nF capacitors, heavier wires, flyback diodes |
| Driver is very hot | Current too high, stalled motor, no heatsink, L298N inefficiency, shoot-through |
| Motor runs slower than expected | Driver voltage drop (L298N about 2 V), weak battery, wrong supply, long thin wires |
| Erratic behavior / electrical noise | Add 100 nF across motor terminals, twist motor wires, keep sensor wires away |
| Servo jitters or buzzes | Weak supply, no common ground, signal noise, mechanical stall |
| ESC beeps repeatedly / won't arm | Wrong throttle signal, not armed, low battery, needs calibration, no common ground |
| Smoke / burning smell | Disconnect power at once; check polarity, short circuits, undersized parts |

**Good habits:** measure the motor's stall current, add a fuse on the supply, power up with the motor disconnected first, and test at low PWM.

---

## Practical Work
1. Switch a small DC motor with a transistor, then with a logic-level MOSFET.
2. Reverse a motor with an H-bridge board.
3. Speed ramp (0→100→0%) using PWM with L298N and TB6612FNG; compare voltage drop and heat.
4. Smooth servo sweep with `millis()` timing.
5. Arm an ESC and run a BLDC motor at low throttle (no propeller).

## Safety Notes
- Use a flyback diode across every inductive load.
- Power motors from a separate supply with a common ground to the Arduino.
- Remove propellers and keep fingers clear when testing any motor.
- Fuse the battery supply; never leave charging batteries unattended.

## Review Questions
1. Why is a motor's stall current important when choosing a driver?
2. Calculate a base resistor for a transistor switching 100 mA from a 5 V pin.
3. What does "logic-level MOSFET" mean?
4. What is shoot-through, and how do drivers prevent it?
5. Why does an L298N waste more power than a TB6612FNG?
6. What is the purpose of arming an ESC?
7. Why does the Arduino sometimes reset when a motor starts, and how do you fix it?

Previous: Chapter 6 | Next: Chapter 8