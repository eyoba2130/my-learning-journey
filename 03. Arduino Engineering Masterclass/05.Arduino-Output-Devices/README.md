# Chapter 5: Arduino Output Devices — Detailed Explanation

> How Arduino acts on the world: light, sound, displays, motion and fluids.
> Part of the **Arduino Engineering Masterclass**.

Inputs (Chapter 4) let Arduino sense. Outputs let it **act**. The key idea of this chapter: an Arduino pin is a *signal*, not a *power source*. Small loads (LEDs, buzzers) can be driven directly; anything that needs real current (motors, pumps, solenoids, relays) needs a **driver** and usually its **own power supply**.

> Assumes a 5V Arduino Nano/Uno (ATmega328P).

## Learning Objectives
- Drive LEDs, buzzers and displays with correct current limiting
- Control relays, motors, servos, steppers and BLDC motors
- Understand why high-current loads need drivers
- Protect outputs and the Arduino from back-EMF and overload

## Pin Limits to Remember

| Limit | Value |
|---|---|
| Recommended current per I/O pin | about 20 mA |
| Absolute maximum per pin | 40 mA (never design for this) |
| Total for the whole chip | about 200 mA |
| PWM pins (Uno/Nano) | 3, 5, 6, 9, 10, 11 |

---

## 5.1 LED Control

An LED is a diode: it conducts in one direction (long leg = anode, +) and must have a **current-limiting resistor**, or it (and the pin) will burn out.

**Resistor formula:** `R = (Vsupply − Vf) / I`

Typical forward voltage (Vf): red about 2 V, green about 2–3 V, blue/white about 3–3.3 V.

Example: 5 V supply, red LED (2 V), 10 mA → R = (5 − 2) / 0.01 = 300 Ω → use 330 Ω.

**PWM brightness:** `analogWrite(pin, 0–255)` switches the pin on and off very fast; the average controls brightness (about 490 Hz on most pins, about 980 Hz on pins 5 and 6).

```cpp
const int LED = 9;                    // PWM pin

void setup() { pinMode(LED, OUTPUT); }

void loop() {
  for (int b = 0; b <= 255; b++) { analogWrite(LED, b); delay(5); }
  for (int b = 255; b >= 0; b--) { analogWrite(LED, b); delay(5); }
}
```

For many LEDs, use transistors, shift registers (74HC595) or LED driver chips rather than one pin each.

## 5.2 Buzzer Control

| Type | Behaviour | Control |
|---|---|---|
| **Active** | Has an internal oscillator, makes one fixed tone | `digitalWrite(pin, HIGH/LOW)` |
| **Passive** | Needs a signal, tone depends on frequency | `tone(pin, frequency, duration)` |

```cpp
tone(8, 1000, 200);   // 1 kHz for 200 ms
delay(300);
noTone(8);
```

Notes: `tone()` uses Timer2 and disables PWM on pins 3 and 11. Small buzzers can run from a pin; larger ones need a transistor.

## 5.3 LCD and OLED Displays

**16×2 LCD (HD44780) with I2C backpack**
- Backpack (PCF8574) reduces wiring to 4 wires: VCC, GND, SDA (A4), SCL (A5).
- I2C address is usually `0x27` or `0x3F`: scan with an I2C scanner sketch.
- Adjust contrast with the small trimmer on the backpack.
- Library: `LiquidCrystal_I2C`.

```cpp
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  lcd.init(); lcd.backlight();
  lcd.setCursor(0, 0); lcd.print("Temp: 25.4 C");
}
void loop() {}
```

**SSD1306 OLED (128×64, I2C, address usually 0x3C)**
- Libraries: `Adafruit_SSD1306` and `Adafruit_GFX`.
- Can draw text, shapes and bitmaps.
- Uses about 1 KB of RAM for its buffer, a big share of the 2 KB on an Uno/Nano, so keep other memory use small.

Always `clear` before redrawing and avoid refreshing faster than needed.

## 5.4 Relay Modules

A relay is an **electromagnetic switch**: a small coil current closes isolated contacts that can switch a much larger load.

- Contacts: **COM** (common), **NO** (normally open), **NC** (normally closed).
- A 5 V relay coil draws roughly 70–90 mA, too much for a pin; the module's transistor (and often an optocoupler) handles this.
- Many modules are **active LOW**: the relay turns ON when the pin is LOW. Check your module.
- Typical rating: 10 A at 250 V AC / 30 V DC (verify on the relay body).
- Relays are slow and wear out: **never use them for PWM** (use a MOSFET).

```cpp
pinMode(RELAY, OUTPUT);
digitalWrite(RELAY, LOW);   // ON for active-LOW module
```

> **Safety:** switching mains voltage is dangerous. Do not work with mains unless properly trained, with insulated enclosures and correct fusing. For learning, switch a low-voltage lamp or pump instead.

## 5.5 DC Motors

A DC motor spins when current flows; speed depends on voltage, torque on current.

- Even small motors draw far more than 20 mA, and **stall current** (blocked shaft) can be many times higher than running current.
- Never connect a motor directly to an Arduino pin.
- Basic drive: transistor/MOSFET switch + flyback diode, with PWM for speed (full details in Chapter 7).
- Place a 100 nF ceramic capacitor across the motor terminals to reduce electrical noise.
- Power the motor from a separate supply; join the grounds.

```
Arduino pin ──[1 kΩ]── Gate/Base of switch
Motor +  ── supply +
Motor −  ── Drain/Collector ;  Source/Emitter ── GND
Diode across motor (cathode to supply +)
```

## 5.6 Servo Motors

A hobby servo has a motor, gearbox, position sensor and control circuit in one case.

- Three wires: **GND** (brown/black), **V+** (red, 5–6 V), **Signal** (orange/yellow).
- Signal: a pulse every **20 ms (50 Hz)**; about 1 ms = one end, 1.5 ms = centre, 2 ms = other end (many servos accept roughly 500–2500 µs).
- SG90 micro servo: stall current can reach about 650 mA. MG996R: can reach about 2.5 A at 6 V.
- **Power servos from an external 5–6 V supply**, with ground shared with the Arduino. Powering several servos from the Arduino 5 V pin often causes resets.
- The Servo library disables `analogWrite()` on pins 9 and 10 (Uno/Nano).

```cpp
#include <Servo.h>
Servo s;

void setup() { s.attach(9); }
void loop() {
  for (int a = 0; a <= 180; a++) { s.write(a); delay(15); }
  for (int a = 180; a >= 0; a--) { s.write(a); delay(15); }
}
```

## 5.7 Stepper Motors

A stepper moves in fixed steps, giving precise position without feedback.

**28BYJ-48 + ULN2003 driver board** (5 V, cheap, geared)
- About 2048 steps per revolution in full-step mode (gearbox 1:64).

**NEMA 17 + A4988 / DRV8825 driver** (higher torque)
- 200 steps per revolution (1.8° per step), microstepping supported.
- Driver has `STEP` and `DIR` pins.
- Set the driver's current limit with the Vref trimmer.
- **Never disconnect the motor while powered**; the driver can be damaged.

**Angle to steps:** `steps = angle / 360 × stepsPerRevolution`.

```cpp
#include <Stepper.h>
const int STEPS = 2048;
Stepper st(STEPS, 8, 10, 9, 11);   // 28BYJ-48 order: IN1, IN3, IN2, IN4

void setup() { st.setSpeed(10); }  // RPM
void loop() {
  st.step(STEPS / 4);   // 90 degrees
  delay(1000);
}
```

The `AccelStepper` library gives smoother acceleration and multi-motor control. Steppers get hot when holding position: use sensible current and cooling.

## 5.8 Brushless DC Motors (BLDC)

BLDC motors have three phase wires and **no brushes**; they need an **ESC (Electronic Speed Controller)** that creates the correct sequence of phase currents.

- The ESC is controlled like a servo: pulse about 1000 µs = zero throttle, about 2000 µs = full throttle.
- ESCs usually need an **arming** step: send minimum throttle for a couple of seconds at startup.
- Many ESCs include a BEC giving 5 V for the receiver/Arduino; know its current limit.
- Motor size is described by **KV** (RPM per volt without load).
- Swapping any two motor wires reverses direction.

```cpp
#include <Servo.h>
Servo esc;
void setup() {
  esc.attach(9);
  esc.writeMicroseconds(1000);  // arm
  delay(3000);
}
void loop() { esc.writeMicroseconds(1100); }   // low throttle
```

> **Safety:** always remove the propeller during bench tests. BLDC motors on LiPo batteries can cause serious injury.

## 5.9 Solenoid Valves

A solenoid valve uses a coil to open or close a fluid path.

- Common coils: 12 V (also 24 V or 5 V), drawing from a few hundred mA upward.
- Most are **normally closed**: open only while powered.
- Drive with a **MOSFET or relay** plus a **flyback diode**.
- Some valves need minimum water pressure to work (pilot-operated type).
- Coils heat up if left energized: don't keep them on longer than needed.
- Keep water far from electronics.

## 5.10 Water Pumps

Small DC submersible/peristaltic pumps (typically 3–12 V) draw hundreds of mA.

- Drive with a MOSFET/transistor and a flyback diode; use PWM to adjust flow.
- **Do not run dry**: most small pumps overheat and wear quickly.
- Typical project: automatic irrigation: soil moisture sensor → Arduino → MOSFET → pump, with a maximum run time as a safety limit.
- Waterproof all connections and mount electronics higher than the water.

## 5.11 Output Device Protection

| Hazard | Protection |
|---|---|
| Back-EMF from coils (motor, relay, solenoid, pump) | **Flyback diode** across the load: cathode to positive supply (e.g. 1N4007, or Schottky 1N5819) |
| Pin overcurrent | Series resistor; use transistor/MOSFET for loads over about 20 mA |
| Floating MOSFET gate | 10 kΩ pull-down gate-to-source; about 100–220 Ω series gate resistor |
| Transistor base | About 1 kΩ base resistor |
| Supply noise/dips | 100 nF ceramic near the load + 100–470 µF electrolytic on the supply |
| Overload / shorts | Fuse on the load supply; correct wire gauge |
| Mains/high voltage | Optocoupler-isolated modules, insulated enclosure |

Other rules:
- Use a **logic-level MOSFET** (e.g. IRLZ44N) if the Arduino drives the gate directly at 5 V.
- Separate motor and logic supplies, but **connect grounds together**.
- Check the Arduino's 5 V budget: USB limits total current to about 500 mA.

---

## Practical Work
1. LED patterns with PWM fading.
2. Display sensor values on LCD/OLED.
3. Switch a lamp or pump with a relay module (low-voltage only for practice).
4. Sweep a servo and control it with a potentiometer.
5. Step a stepper motor by angle.

## Safety Notes
- Arduino pins supply only about 20 mA: never power motors, pumps or solenoids directly from a pin.
- Relays may switch mains voltage: do not work on mains circuits without proper training and insulation.
- Remove propellers during all BLDC tests.

## Review Questions
1. Calculate a resistor for a blue LED (3.2 V) on 5 V at 10 mA.
2. What is the difference between an active and passive buzzer?
3. Why shouldn't a servo be powered from the Arduino 5 V pin when it is under load?
4. Why does a motor or relay coil need a flyback diode?
5. How many steps move a 28BYJ-48 by 90°?
6. Why must an ESC be armed before use?

