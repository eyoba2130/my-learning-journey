# Chapter 6: Power Supply and Protection Engineering

*Arduino Engineering Masterclass · Study Notes*

This chapter explains how to power Arduino projects correctly and how to protect the board, sensors and motors from electrical faults. It starts from the basic electrical quantities, moves through the common power sources and converters, and ends with protection techniques and a complete safe power supply design.

---

## Table of Contents

| Section | Topic |
|---------|-------|
| 6.1 | Voltage, Current, Resistance and Power |
| 6.2 | Understanding 5V and 3.3V Systems |
| 6.3 | USB Power Supply |
| 6.4 | External Power Supply |
| 6.5 | Battery Types (Li-ion, LiPo, NiMH) |
| 6.6 | Buck Converters |
| 6.7 | Boost Converters |
| 6.8 | Voltage Regulators |
| 6.9 | Capacitors and Decoupling |
| 6.10 | Reverse Polarity Protection |
| 6.11 | Short Circuit Protection |
| 6.12 | Overvoltage and Overcurrent Protection |
| 6.13 | Fuses and Diodes |
| 6.14 | Common Ground and Power Distribution |
| 6.15 | Safe Power Supply Design |

---

## Chapter Parts

### Part 1: Electrical Foundations (6.1 – 6.2)
- The relationship between voltage, current, resistance and power (Ohm's law and P = V × I).
- The difference between 5V and 3.3V logic, and why mixing them needs care.

### Part 2: Power Sources (6.3 – 6.5)
- Powering the board from USB and its current limits.
- Using an external supply through the power jack or the VIN pin.
- Battery types: Li-ion, LiPo and NiMH, and how they differ.

### Part 3: Voltage Conversion (6.6 – 6.8)
- Buck converters (step down).
- Boost converters (step up).
- Linear voltage regulators and the heat they produce.

### Part 4: Stability and Protection (6.9 – 6.13)
- Capacitors and decoupling to remove noise and voltage dips.
- Protection against reverse polarity, short circuits, overvoltage and overcurrent.
- Fuses and diodes as protection components.

### Part 5: System Design (6.14 – 6.15)
- Common ground and how to distribute power across a project.
- Putting everything together into a safe power supply design.

---

## Learning Objectives

After completing this chapter you will be able to:

- Calculate voltage, current, resistance and power in a simple circuit.
- Choose between USB, an external adapter and batteries for a project.
- Select a buck converter, boost converter or linear regulator for a given voltage.
- Use capacitors to keep the supply stable.
- Protect a circuit from reverse polarity, short circuits, overvoltage and overcurrent.
- Connect grounds correctly and distribute power safely.
- Design a safe power supply for a complete Arduino project.

---

## Folder Structure

```
Chapter-6-Power-Supply-and-Protection/
├── README.md
├── notes/          # Study notes for each section (6.1 – 6.15)
├── diagrams/       # Circuit diagrams and figures
├── examples/       # Arduino sketches and wiring examples
└── exercises/      # Practice questions and quiz
```

> Adjust the folder names to match what is actually in this repository.

---

## Prerequisites

- Chapter 1: Understanding Arduino and Its Architecture
- Basic knowledge of electronics components (resistors, LEDs, breadboard)

## Safety Note

Always disconnect power before changing wiring. Check polarity and voltage before connecting a supply, and never connect a battery or adapter whose voltage is higher than the board or module allows.

---

## Author

Computer Science student, Debre Tabor University, Institute of Technology.