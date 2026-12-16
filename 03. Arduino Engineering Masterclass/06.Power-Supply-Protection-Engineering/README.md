# Chapter 6: Power Supply and Protection Engineering

*Arduino Engineering Masterclass · Detailed Study Notes*

Most Arduino problems that look like "bad code" are really **power problems**: a board that resets by itself, a sensor that gives random readings, a motor that makes the whole project restart, or a regulator that burns the fingers. This chapter explains how electrical power works, how to supply a project correctly, and how to protect it from mistakes and faults.

---

## Table of Contents

1. [6.1 Voltage, Current, Resistance and Power](#61-voltage-current-resistance-and-power)
2. [6.2 Understanding 5V and 3.3V Systems](#62-understanding-5v-and-33v-systems)
3. [6.3 USB Power Supply](#63-usb-power-supply)
4. [6.4 External Power Supply](#64-external-power-supply)
5. [6.5 Battery Types (Li-ion, LiPo, NiMH)](#65-battery-types-li-ion-lipo-nimh)
6. [6.6 Buck Converters](#66-buck-converters)
7. [6.7 Boost Converters](#67-boost-converters)
8. [6.8 Voltage Regulators](#68-voltage-regulators)
9. [6.9 Capacitors and Decoupling](#69-capacitors-and-decoupling)
10. [6.10 Reverse Polarity Protection](#610-reverse-polarity-protection)
11. [6.11 Short Circuit Protection](#611-short-circuit-protection)
12. [6.12 Overvoltage and Overcurrent Protection](#612-overvoltage-and-overcurrent-protection)
13. [6.13 Fuses and Diodes](#613-fuses-and-diodes)
14. [6.14 Common Ground and Power Distribution](#614-common-ground-and-power-distribution)
15. [6.15 Safe Power Supply Design](#615-safe-power-supply-design)
16. [Quick Reference](#quick-reference)
17. [Review Questions](#review-questions)

---

## 6.1 Voltage, Current, Resistance and Power

| Quantity | Symbol | Unit | Meaning |
|----------|--------|------|---------|
| Voltage | V | volt (V) | The "pressure" that pushes charge through a circuit |
| Current | I | ampere (A), milliampere (mA) | The flow of charge |
| Resistance | R | ohm (Ω) | How strongly a component opposes current |
| Power | P | watt (W) | The rate at which energy is used or turned into heat |

**Ohm's law:** `V = I × R`  (so `I = V / R` and `R = V / I`)

**Power:** `P = V × I = I² × R = V² / R`

### Worked example: LED resistor
An LED drops about 2 V and should carry about 15 mA from a 5 V pin.

```
R = (5 V − 2 V) / 0.015 A = 200 Ω   → use the nearest standard value, 220 Ω
I = 3 V / 220 Ω ≈ 13.6 mA
P in resistor = 3 V × 0.0136 A ≈ 0.041 W   (a 1/4 W resistor is plenty)
```

### Why this matters for power design
- Every component has a **voltage it needs** and a **current it draws**.
- The supply must provide the right voltage and at least the total current of all loads.
- The power that is not used as work becomes **heat**. This is the reason regulators and resistors get hot.

### Series and parallel
- **Series** resistors add: `R = R1 + R2`. The same current flows through both.
- **Parallel** loads share the same voltage and their currents add: `I = I1 + I2`. This is how components on a power rail are connected, so the total current is the sum of all loads.

---

## 6.2 Understanding 5V and 3.3V Systems

Digital electronics use a fixed supply voltage to represent logic levels.

| System | Logic HIGH | Typical boards and parts |
|--------|-----------|--------------------------|
| 5 V logic | about 5 V | Arduino Uno, Nano, Mega; many classic modules (HC-SR04, LCD 16x2) |
| 3.3 V logic | about 3.3 V | ESP32, ESP8266, Raspberry Pi, many sensors (BMP280, MPU6050 chips), SD cards, nRF24L01 |

### Rules to remember
- A 3.3 V input is usually **not** safe with a 5 V signal. Check the datasheet maximum, often about 3.6 V.
- A 5 V board can usually read a 3.3 V HIGH, but not always reliably. The ATmega328P at 5 V needs about 3.0 V or more to read HIGH, so 3.3 V normally works.
- The Uno's **3.3 V pin** can only supply about **50 mA**. It is for small sensors only, never for motors or radios that draw more.

### Connecting 5 V outputs to 3.3 V inputs
1. **Voltage divider** (one-way, slow signals): two resistors, for example 1 kΩ (top) and 2 kΩ (bottom). `Vout = 5 V × 2k / (1k + 2k) ≈ 3.3 V`.
2. **Level shifter module** (bidirectional, needed for I2C and fast signals).
3. Use a board or module that is **3.3 V tolerant** or has an on-board shifter.

> Never power a 3.3 V device from the 5 V pin without a regulator, and never connect two different voltage systems without checking the signal levels.

---

## 6.3 USB Power Supply

When the Uno is connected to a computer or charger by USB, the 5 V line of the cable powers the board.

| Source | Typical limit |
|--------|---------------|
| USB 2.0 computer port | 500 mA |
| USB 3.0 computer port | 900 mA |
| Phone charger or power bank | 1 A to 3 A available, but the board only draws what it needs |

### Important facts
- The Uno has a resettable fuse (about **500 mA**) on the USB line that protects the computer port.
- The board itself uses roughly 40 to 50 mA. LEDs, sensors and servos add to this.
- USB power is already regulated, so **no regulator heat** is produced on the board.
- **Long, thin or poor cables** lose voltage (`V = I × R` in the wire). If the board resets under load, try a shorter, better cable.
- A servo or motor connected to the 5 V pin of a USB-powered Uno can pull the voltage down and reset the board. Use a separate supply for them.

### Best use
Programming, debugging, and low-power projects with LEDs and a few sensors.

---

## 6.4 External Power Supply

For projects that are not connected to a computer, or that need more current, use an external supply.

### Ways to feed the Uno

| Input | Accepted voltage | Notes |
|-------|------------------|-------|
| Barrel jack (2.1 mm, **center positive**) | 7 to 12 V recommended (limits 6 to 20 V) | Goes through a reverse-polarity diode and the on-board 5 V regulator |
| **VIN** pin | 7 to 12 V recommended | Same path as the barrel jack |
| **5V** pin | Exactly 5 V, regulated | **Bypasses all protection and the regulator**. Wrong voltage here can destroy the board |
| USB | 5 V | Through the 500 mA resettable fuse |

### Choosing an adapter
- Voltage: **9 V** is a good choice for the Uno, because it leaves less heat in the regulator than 12 V.
- Current: the adapter must be rated **above** the total load, for example 1 A for a project that draws 600 mA.
- Check the **polarity symbol** on the adapter. Center-positive is the Arduino standard.
- Prefer a regulated adapter. Cheap unregulated ones can output far more voltage than the label when lightly loaded.

> Higher input voltage means more heat in the linear regulator (see 6.8). Do not use 12 V if the project draws a lot of current from the 5 V pin.

---

## 6.5 Battery Types (Li-ion, LiPo, NiMH)

| Property | Li-ion (18650) | LiPo (pouch) | NiMH (AA/AAA) |
|----------|----------------|--------------|---------------|
| Nominal voltage per cell | 3.7 V | 3.7 V | 1.2 V |
| Fully charged | 4.2 V | 4.2 V | about 1.4 V |
| Minimum safe voltage | about 3.0 V | about 3.2 to 3.3 V | about 1.0 V |
| Shape | Metal cylinder | Flat flexible pouch | Cylinder (AA/AAA) |
| Discharge ability | Medium to high | Very high (C rating) | Medium |
| Safety | Needs protection circuit | Needs protection; swells and can ignite if abused | Safest of the three |
| Typical use | Long-run projects, power banks | Drones, RC, high-current robots | Simple portable projects |

### Capacity and run time
- Capacity is in **mAh**. A 2000 mAh battery can supply 200 mA for about 10 hours.
- `Run time (h) ≈ Capacity (mAh) / Load current (mA)`. Real run time is shorter (about 70 to 80 percent), because of converter losses and cutoff voltage.
- **C rating** (LiPo): maximum continuous current = `C × capacity`. A 1000 mAh 20C pack can give up to 20 A.

### Building a battery pack
- **Series** adds voltage: 2S LiPo = 7.4 V nominal, 3S = 11.1 V.
- **Parallel** adds capacity and keeps voltage.
- 4 × AA NiMH in series = 4.8 V (about 5.6 V fresh), 6 × AA = 7.2 V, a good fit for the VIN pin.

### Safety rules for lithium cells
1. Use a charger made for lithium cells (for example a TP4056 module with protection).
2. Never short the terminals, puncture, crush or heat the cell.
3. Never discharge below the minimum voltage. Use a low-voltage cutoff or a protection board (BMS).
4. Charge on a non-flammable surface and never leave it unattended.
5. Do not connect a lithium cell directly to the Arduino 5 V pin. A single cell is 3.0 to 4.2 V, so use a boost converter, or feed 2S through VIN or a buck converter.

---

## 6.6 Buck Converters

A **buck converter** is a *step-down* switching regulator: it gives a lower output voltage than its input, with high efficiency.

### How it works
1. A fast switch (transistor) turns the input on and off, tens or hundreds of thousands of times per second.
2. An **inductor** stores energy when the switch is on and releases it when it is off.
3. A **diode** (or second switch) gives the current a path during the off time.
4. An **output capacitor** smooths the result into a steady DC voltage.

The ratio of on-time to the whole period is the **duty cycle D**:

```
Vout ≈ D × Vin        (so a 12 V input with D = 0.42 gives about 5 V)
```

### Characteristics
- Efficiency is typically **85 to 95 percent**, so very little heat compared with a linear regulator.
- Output current is often 2 A to 3 A or more.
- Output has a small high-frequency ripple, so add capacitors for sensitive analog work.

### Common modules
| Module | Input | Output | Max current |
|--------|-------|--------|-------------|
| LM2596 | 4 to 40 V | adjustable 1.25 to 35 V | 3 A |
| MP1584 | 4.5 to 28 V | adjustable 0.8 to 20 V | 3 A |
| Fixed 5 V mini buck (for example D24V) | 6 to 36 V | 5 V | 2 to 3 A |

### Using one correctly
- **Set the output voltage with a multimeter before** connecting the Arduino or any load.
- Make sure the input voltage is at least about 1 to 2 V above the output.
- Typical use: 12 V adapter or 2S/3S LiPo to a stable 5 V for servos and the Arduino.

---

## 6.7 Boost Converters

A **boost converter** is a *step-up* switching regulator: output voltage is higher than the input.

### How it works
The inductor is charged while the switch is on, and when the switch turns off the inductor's energy is added on top of the input voltage and delivered to the output capacitor.

```
Vout ≈ Vin / (1 − D)
```

### Important consequence: input current
Power is conserved (minus losses), so a higher output voltage needs a higher input current:

```
Iin ≈ (Vout × Iout) / (Vin × efficiency)
```

Example: 5 V at 500 mA from a 3.7 V cell at 85 percent efficiency:

```
Iin ≈ (5 × 0.5) / (3.7 × 0.85) ≈ 0.8 A
```

The battery and wires must handle this current.

### Common modules
| Module | Input | Output | Notes |
|--------|-------|--------|-------|
| MT3608 | 2 to 24 V | up to 28 V, adjustable | About 2 A switch limit, lower for large step-up ratios |
| XL6009 | 3 to 32 V | up to 35 V, adjustable | Higher power |
| Fixed 5 V USB boost | 0.9 to 5 V | 5 V | For single-cell projects and power banks |

### Typical use
Running a 5 V Arduino from one Li-ion or LiPo cell, or from 2 to 3 AA batteries.

### Cautions
- Set the output with a multimeter before connecting the load.
- Output ripple is higher than a buck converter. Add output capacitors.
- Without a protection cutoff, the battery can be drained below safe voltage.

---

## 6.8 Voltage Regulators

A regulator keeps the output voltage constant even when the input voltage or load changes.

### Linear regulators (7805, AMS1117-3.3, LDO)
A linear regulator behaves like a variable resistor. It **burns the extra voltage as heat**.

```
Power lost as heat = (Vin − Vout) × Iload
```

Example: 12 V input, 5 V output, 200 mA load:

```
P = (12 − 5) × 0.2 = 1.4 W   → too hot to touch without a heat sink
```

Example: 9 V input, same load: `P = 4 × 0.2 = 0.8 W`.

- **Dropout voltage** is the minimum difference between input and output. A 7805 needs about 2 V (so at least about 7 V in). An **LDO** (low-dropout) regulator needs only a few hundred millivolts, which makes it good for batteries.
- Advantages: simple, very low noise, cheap, few parts.
- Disadvantages: wasteful when the input is much higher than the output.

### Switching regulators
Buck and boost converters (6.6 and 6.7). Efficient, but noisier and bigger.

### Comparison

| Feature | Linear (7805/LDO) | Buck (switching) |
|---------|-------------------|------------------|
| Efficiency | Low when Vin is high (5/12 ≈ 42 percent) | 85 to 95 percent |
| Heat | High | Low |
| Output noise | Very low | Some ripple |
| Parts | 1 chip + 2 capacitors | Chip, inductor, diode, capacitors |
| Best for | Small loads, sensitive analog circuits | Motors, servos, bigger loads, batteries |

### The Uno's own regulator
The Uno has a regulator for 5 V and another for 3.3 V. They are intended for the board and light sensors. They overheat if the board is fed 12 V and you draw high current from the 5 V pin.

---

## 6.9 Capacitors and Decoupling

A capacitor stores a small amount of energy and can supply it extremely quickly. It protects a circuit from sudden changes and noise.

### Roles of capacitors in power circuits
1. **Decoupling (bypass):** supplies the short bursts of current a chip needs when it switches, so the supply voltage does not dip.
2. **Bulk storage:** large capacitors that smooth ripple and cover motor or servo start-up surges.
3. **Noise filtering:** removes high-frequency spikes made by switching, motors and relays.

### Typical values and where to place them

| Capacitor | Purpose | Placement |
|-----------|---------|-----------|
| 100 nF (0.1 µF) ceramic | High-frequency decoupling | As close as possible to the VCC and GND pins of every IC or module |
| 10 to 100 µF | Local stabilization | Near sensors and modules |
| 100 to 1000 µF electrolytic | Bulk smoothing | At the power input, and across servo or motor supply rails |
| 100 nF across motor terminals | Suppress brush noise | Directly on a DC motor |

### Rules
- **Electrolytic capacitors are polarized.** The stripe marks the negative leg. Reversed, they can heat and burst.
- The voltage rating must be **above** the supply voltage, ideally 1.5 to 2 times higher (for example a 16 V capacitor on a 5 V or 9 V rail).
- Keep decoupling capacitors **short-lead and close** to the chip. A capacitor far away is much less effective.
- A large capacitor across a battery or supply can cause a big inrush current when connected. Keep this in mind with fuses and switches.

### Symptoms of missing decoupling
Random resets, jittery analog readings, servos twitching, and communication errors.

---

## 6.10 Reverse Polarity Protection

Connecting a supply backwards (plus and minus swapped) can destroy a board immediately. Protection makes this mistake harmless.

### Methods

| Method | How it works | Drawback |
|--------|--------------|----------|
| **Series diode** (1N4007 or Schottky 1N5819) | Only lets current pass in the correct direction | Voltage drop about 0.7 V (silicon) or about 0.3 V (Schottky), plus wasted power `P = Vf × I` |
| **P-channel MOSFET** in the positive line | Conducts only when polarity is correct | Needs the right MOSFET; very small voltage loss |
| **Bridge rectifier** | Works with either polarity | Two diode drops (about 1.4 V) |
| **Polarized connectors** | Plug can only go in one way | Does not protect against wiring errors elsewhere |
| **Parallel diode + fuse** | Reverse voltage makes the diode short the supply and blows the fuse | The fuse must be replaced |

### On the Uno
The barrel jack has a protection diode in series with the supply, but the **5V and 3.3V pins have no protection at all**.

### Good practice
- Use polarized connectors (JST, DC barrel) and mark polarity with color: red is positive, black is negative.
- Add a Schottky diode or P-MOSFET on battery inputs.
- Double-check polarity with a multimeter before first power-up.

---

## 6.11 Short Circuit Protection

A **short circuit** connects positive directly to ground through almost no resistance. Current becomes huge (`I = V / R` with R close to 0), which causes heat, melted wires, damaged supplies and fire.

### Common causes
- Loose wire strands or bare wires touching.
- Metal objects or tools on the board.
- Wrong breadboard connections (rail to rail).
- Damaged components or solder bridges.
- Water or conductive dust.

### Protection methods
1. **Fuse** in the positive line (see 6.13).
2. **Resettable PTC fuse** (polyfuse): its resistance rises when too much current flows, and returns to normal after it cools. The Uno uses this on USB.
3. **Current-limited power supply** or bench supply with an adjustable current limit.
4. **Regulators with built-in current limiting or thermal shutdown.**
5. **Good habits:** insulate connections, use heat shrink, use proper connectors.

### Before first power-up
1. Visually inspect solder joints and wires.
2. Set the multimeter to **continuity** (beep) and test between VCC and GND. It must **not** beep.
3. Power on from a current-limited source if possible.
4. Touch components carefully. Anything unusually hot means disconnect immediately.

---

## 6.12 Overvoltage and Overcurrent Protection

### Overvoltage
Voltage higher than a part can survive. It comes from a wrong adapter, regulator failure, voltage spikes from motors or relays, long cables, or static electricity.

| Protection | Description |
|------------|-------------|
| **Zener diode clamp** | Zener in parallel with the load (with a series resistor). Conducts above its breakdown voltage and holds the line near that level (for example 5.1 V) |
| **TVS diode** | Very fast clamp for spikes and static |
| **Voltage regulator** | Keeps the downstream voltage fixed, as long as the input is within its rating |
| **Series resistor and clamp diodes on inputs** | Protects Arduino pins from signals above 5 V |
| **Crowbar circuit** | Deliberately shorts the supply (and blows the fuse) when voltage is too high |

### Overcurrent
Current higher than what the wires, components or supply can handle. It may come from motor stall, a failing component, or a short.

| Protection | Description |
|------------|-------------|
| **Current limiting resistor** | For LEDs and logic: `R = (Vsupply − Vf) / I` |
| **Fuse or PTC** | Opens the circuit above a set current |
| **Driver with current limit** | Motor drivers and some power switches have built-in limits |
| **Current sensing** | A shunt resistor or sensor (for example ACS712, INA219) lets the Arduino measure current and switch off when it is too high |
| **Correct wire gauge** | Thin wires heat up and drop voltage |

### Arduino pin limits (Uno)
- Maximum **20 mA** recommended per I/O pin (40 mA absolute maximum), about **200 mA** total for the chip.
- Never power motors, relays or big LED strips directly from a pin. Use a transistor, MOSFET or driver.

### Inductive loads
Motors, relays and solenoids produce a high-voltage spike when switched off. Always add a **flyback diode** (6.13).

---

## 6.13 Fuses and Diodes

### Fuses
A fuse is a sacrificial part: a thin conductor that melts when current is above its rating.

| Type | Behavior | Use |
|------|----------|-----|
| Glass or ceramic fuse | Fast-blow or slow-blow, replace after it blows | Mains side and battery packs |
| Blade fuse | Common in vehicles | 12 V automotive projects |
| PTC resettable fuse | Resets after cooling | USB lines, small devices |

**Choosing a fuse**
- Current rating: about **125 to 150 percent** of the normal maximum load, and below the wire's limit.
- Voltage rating: **at least** the supply voltage.
- **Slow-blow** (time-delay) for motors and loads with inrush current. **Fast-blow** for sensitive electronics.
- Place the fuse in the positive line **as close to the power source as possible**.

### Diodes
A diode allows current in one direction only (anode to cathode).

| Diode | Forward drop | Typical use |
|-------|--------------|-------------|
| Rectifier (1N4001–1N4007) | about 0.7 V | Reverse polarity protection, rectifying AC, flyback |
| Schottky (1N5819, SS14) | about 0.2 to 0.4 V | Low-loss polarity protection, fast flyback, power OR-ing |
| Zener | Conducts in reverse at its rated voltage | Voltage clamping and references |
| LED | about 1.8 to 3.3 V depending on color | Indicators (always with a series resistor) |
| TVS | Clamps spikes | Surge and ESD protection |

### Flyback (freewheeling) diode
Place a diode **in parallel with every relay coil, motor or solenoid**, with the cathode (stripe) to the positive side. When the coil is switched off, the diode gives the current a safe path and stops the voltage spike that would destroy the transistor or the Arduino.

```
+V ────┬───────────┐
       │           │
     Diode        Motor / Relay coil
   (stripe up)     │
       │           │
       └───────┬───┘
               │
            Transistor / MOSFET ── GND
```

---

## 6.14 Common Ground and Power Distribution

### Common ground
Voltages are always measured **relative to a reference**. If two parts of a circuit use different power supplies, their grounds **must be connected together**, otherwise signals between them have no shared reference and they will not work reliably.

Typical example: an Arduino (USB power) controlling a motor driver with its own battery. Connect **battery negative, driver GND and Arduino GND together**.

### Power distribution rules
1. **Separate the power for noisy loads** (motors, servos, relays, LED strips) from the supply for the microcontroller and sensors, but join the grounds.
2. Use **power rails** (a bus) and short, thick wires for high current. Voltage drop in a wire is `V = I × R`.
3. **Star grounding:** run ground wires from each part back to one point, instead of daisy-chaining high current and sensitive grounds.
4. Add **bulk and decoupling capacitors** at the distribution point and near each load (6.9).
5. Use the **correct wire gauge**:

| Current | Minimum practical wire (copper) |
|---------|--------------------------------|
| up to 1 A | 24 to 26 AWG (jumper wires are fine) |
| 1 to 3 A | 20 to 22 AWG |
| 3 to 7 A | 16 to 18 AWG |
| above 7 A | 14 AWG or thicker |

6. Label rails and use color coding (red positive, black ground).
7. Use proper connectors for high-current paths. Breadboard rails and jumper wires are not meant for large currents.

### Example layout
```
Battery (7.4 V) ─ Fuse ─ Switch ─┬─ Buck 5 V ─┬─ Arduino 5V / sensors
                                 │            └─ 100–470 µF + 100 nF
                                 └─ Motor driver / servos (own rail)
Common GND for everything
```

---

## 6.15 Safe Power Supply Design

Use this step-by-step process for every project.

### Step 1: List all loads
Write each component, its voltage and its current (typical and maximum).

### Step 2: Calculate the power budget
Add the maximum currents on each voltage rail, and add **20 to 30 percent margin**.

| Component | Voltage | Current (max) |
|-----------|---------|---------------|
| Arduino Uno | 5 V | 50 mA |
| 6 LEDs with resistors | 5 V | 6 × 15 = 90 mA |
| Potentiometer and sensors | 5 V | 20 mA |
| SG90 servo (moving, stall can be higher) | 5 V | up to 650 mA |
| **Total** | 5 V | **about 810 mA** |
| **With 25 percent margin** | 5 V | **about 1 A** |

This is more than a USB 2.0 port (500 mA) and the Uno's USB fuse can supply, so power the servo from its own 5 V supply (for example a buck converter) and join the grounds.

### Step 3: Choose the source
Battery or adapter with enough voltage and current, and for batteries, enough capacity for the required run time.

### Step 4: Convert the voltage
Use a **buck converter** for high-current step-down, a **boost converter** for step-up, or an **LDO** for small loads and low noise. Check heat: `P = (Vin − Vout) × I` for linear regulators.

### Step 5: Add protection
- Fuse near the source.
- Reverse polarity protection.
- Flyback diodes on inductive loads.
- Zener or TVS where spikes are possible.

### Step 6: Add decoupling
100 nF at each IC, bulk capacitor at the input and on motor or servo rails.

### Step 7: Connect the grounds and wire correctly
Common ground, star points, correct wire gauge, secure connectors.

### Step 8: Test safely
1. Inspect the wiring.
2. Test for shorts with continuity mode.
3. Measure the supply voltage **without the load**.
4. Power the circuit and measure the rail voltages.
5. Check that regulators and converters are not hot.
6. Test under full load.

### Safe design checklist
- [ ] Voltage of every part is within its rating
- [ ] Total current is below the source and regulator limits, with margin
- [ ] Fuse or PTC in the positive line
- [ ] Reverse polarity protection on the main input
- [ ] Flyback diode on every motor, relay and solenoid
- [ ] Decoupling capacitors at ICs and bulk capacitors on supply rails
- [ ] Common ground between all supplies
- [ ] Motors and servos on a separate rail from the microcontroller
- [ ] Wire gauge suits the current
- [ ] No short circuit (continuity test passed)
- [ ] Battery has low-voltage protection and a suitable charger

---

## Quick Reference

| Topic | Key facts |
|-------|-----------|
| Ohm's law | `V = I × R` |
| Power | `P = V × I` |
| Linear regulator heat | `P = (Vin − Vout) × I` |
| Uno barrel jack / VIN | 7 to 12 V recommended |
| Uno 3.3 V pin | about 50 mA max |
| Uno I/O pin | 20 mA recommended, 40 mA absolute max |
| USB limits | 500 mA (USB 2.0), 900 mA (USB 3.0) |
| LiPo / Li-ion voltages | 4.2 V full, 3.7 V nominal, about 3.0–3.3 V empty |
| Fuse rating | 125 to 150 percent of normal load |
| Decoupling | 100 nF close to every IC, bulk 100–1000 µF on rails |
| Flyback diode | Across every coil, cathode to positive |

---

## Review Questions

1. Calculate the resistor for a red LED (2 V, 15 mA) from a 5 V supply.
2. Why does a 7805 get hotter when fed 12 V than when fed 9 V, for the same load?
3. What is the difference between a buck converter and a boost converter? Give one use for each.
4. Why must the grounds of two power supplies be connected together?
5. Where should a 100 nF capacitor be placed, and why?
6. List three ways to protect a circuit from reverse polarity and one drawback of each.
7. Why is a flyback diode necessary across a relay coil?
8. A motor project draws 1.2 A. Choose a suitable fuse rating and type, and explain your choice.
9. Why should a servo not be powered from the Uno's 5 V pin when the board is powered by USB?
10. Calculate the run time of a 2000 mAh battery supplying a 250 mA load at 80 percent usable capacity.

---

## Prerequisites

- Chapter 1: Understanding Arduino and Its Architecture
- Basic electronics components (resistor, LED, breadboard, multimeter)

## Safety Note

Disconnect power before changing wiring. Check polarity and voltage before connecting any supply. Treat lithium batteries with care: they can catch fire if shorted, punctured, overcharged or over-discharged. Never work on mains voltage unless you are trained.