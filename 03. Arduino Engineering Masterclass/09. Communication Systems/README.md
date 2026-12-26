# Chapter 9: Communication Systems

> Wired and wireless links between boards, modules and controllers.
> Part of the **Arduino Engineering Masterclass**.

Almost every real project needs devices to talk to each other: Arduino to sensor, Arduino to Arduino, Arduino to phone, transmitter to receiver. This chapter explains the three main wired protocols (UART, I2C, SPI) and the common wireless links (Bluetooth, Wi-Fi, nRF24L01), then shows how to build a reliable transmitter/receiver system and troubleshoot it.

> Assumes a 5V Arduino Nano/Uno (ATmega328P).

## Learning Objectives
- Understand UART, I2C and SPI and when to use each
- Connect Bluetooth, Wi-Fi and nRF24L01 modules
- Build a basic transmitter/receiver pair
- Evaluate range and interference and troubleshoot wireless links

## Topics
- 9.1 UART Communication
- 9.2 I2C Communication
- 9.3 SPI Communication
- 9.4 Bluetooth Modules (HC-05/HC-06)
- 9.5 Wi-Fi Modules (ESP8266/ESP32)
- 9.6 nRF24L01 Wireless Communication
- 9.7 GPS Communication
- 9.8 Transmitter and Receiver Systems
- 9.9 Communication Range and Signal Interference
- 9.10 Wireless Troubleshooting

## Components and Tools
- Two Arduino Nano boards
- HC-05 / HC-06 Bluetooth module
- ESP8266 / ESP32 board
- nRF24L01 (and the PA/LNA version)
- I2C devices (OLED, MPU6050)
- GPS module
- Logic level shifter (for 3.3V modules)

---

## Wired Protocols at a Glance

| | UART | I2C | SPI |
|---|---|---|---|
| Wires | 2 (TX, RX) + GND | 2 (SDA, SCL) + GND | 4 (MOSI, MISO, SCK, CS) + GND |
| Devices | 2 (point to point) | Many on the same bus (by address) | Many (one CS line each) |
| Speed | Typically 9600–115200 baud | 100 kHz (standard), 400 kHz (fast) | Several MHz |
| Clock | None (asynchronous) | Yes | Yes |
| Typical use | GPS, Bluetooth, PC link | Sensors, OLED, RTC | SD card, nRF24L01, fast displays |

---

## 9.1 UART Communication

UART sends data one bit at a time on two lines, **without a shared clock**. Both sides must agree on the **baud rate** (bits per second) and format (usually **8N1**: 8 data bits, no parity, 1 stop bit).

Wiring:
- **TX of one device → RX of the other, and RX → TX** (crossed).
- **GND connected together.**
- Logic levels must match (5 V vs 3.3 V).

On the Uno/Nano, hardware UART uses **pins 0 (RX) and 1 (TX)**, shared with the USB connection: disconnect devices from these pins when uploading code. For extra serial ports use `SoftwareSerial` (reliable at lower speeds such as 9600–57600; it can listen to only one port at a time).

Arduino A sends, Arduino B receives:

```cpp
// Arduino A (sender)
void setup() { Serial.begin(9600); }
void loop() {
  Serial.println("Hello");
  delay(1000);
}
```

```cpp
// Arduino B (receiver) using SoftwareSerial on pins 10 (RX) and 11 (TX)
#include <SoftwareSerial.h>
SoftwareSerial link(10, 11);

void setup() { Serial.begin(9600); link.begin(9600); }
void loop() {
  if (link.available()) Serial.write(link.read());
}
```

## 9.2 I2C Communication

I2C uses a **shared two-wire bus**: **SDA** (data) and **SCL** (clock). One **master** (Arduino) talks to many **slaves**, each with a unique 7-bit **address**.

- Uno/Nano pins: **SDA = A4, SCL = A5**.
- The bus needs **pull-up resistors** (about 4.7 kΩ to VCC). Many breakout modules already include them.
- Speeds: 100 kHz standard, 400 kHz fast (`Wire.setClock(400000)`).
- Keep wires short; very long wires cause errors.
- Two devices with the same address conflict (some chips have an address-select pin).
- Match voltages: use a level shifter between 5 V and 3.3 V devices.

**I2C scanner** (finds the address of connected devices):

```cpp
#include <Wire.h>

void setup() {
  Wire.begin();
  Serial.begin(9600);
  for (byte addr = 1; addr < 127; addr++) {
    Wire.beginTransmission(addr);
    if (Wire.endTransmission() == 0) {
      Serial.print("Found: 0x"); Serial.println(addr, HEX);
    }
  }
}
void loop() {}
```

Typical addresses: MPU6050 `0x68`, SSD1306 OLED `0x3C`, I2C LCD `0x27` or `0x3F`.

## 9.3 SPI Communication

SPI is a **fast, full-duplex, clocked** bus with four signals:

| Signal | Meaning | Uno/Nano pin |
|---|---|---|
| MOSI | Master out, slave in | 11 |
| MISO | Master in, slave out | 12 |
| SCK | Clock | 13 |
| CS / SS | Chip select (one per slave) | any pin (10 by convention) |

- The master pulls a slave's **CS LOW** to talk to it; other slaves ignore the bus.
- Four **modes (0–3)** define clock polarity/phase; both sides must match.
- Faster than I2C, but needs more wires.
- Used by SD cards, nRF24L01, many TFT displays and ADCs.
- The `SPI.h` library is built in; usually a device library handles it for you.

## 9.4 Bluetooth Modules (HC-05/HC-06)

HC-05 and HC-06 are classic Bluetooth (serial port profile) modules. To the Arduino they look like a **UART**.

| | HC-05 | HC-06 |
|---|---|---|
| Role | Master or slave | Slave only |
| Default pairing code | 1234 (often) | 1234 or 0000 |
| Default baud | 9600 (data mode); 38400 in AT mode | 9600 |

- Power: module board accepts about 3.6–6 V; the **RX pin is 3.3 V logic**. Use a **voltage divider** (e.g. 1 kΩ + 2 kΩ) from Arduino TX to module RX. Module TX → Arduino RX is fine.
- Pair with a phone and use a "Bluetooth serial terminal" app.
- Range: about 10 m in the open.
- (HM-10 and similar modules use Bluetooth Low Energy, which needs different apps.)

```cpp
#include <SoftwareSerial.h>
SoftwareSerial bt(10, 11);   // Arduino RX=10 (from BT TX), TX=11 (to BT RX via divider)

void setup() { pinMode(13, OUTPUT); bt.begin(9600); }
void loop() {
  if (bt.available()) {
    char c = bt.read();
    if (c == '1') digitalWrite(13, HIGH);
    if (c == '0') digitalWrite(13, LOW);
  }
}
```

## 9.5 Wi-Fi Modules (ESP8266/ESP32)

ESP8266 and ESP32 are microcontrollers with built-in Wi-Fi (ESP32 also has Bluetooth/BLE and more pins, dual core).

- **3.3 V only. Pins are not 5 V tolerant.** Use level shifting when connecting to a 5 V Arduino.
- Wi-Fi transmission causes **current peaks (a few hundred mA)**: use a good 3.3 V supply and a capacitor, otherwise they crash or reset.
- They can be programmed directly in the **Arduino IDE** (install the board package), so they often **replace** the Arduino rather than being a add-on.
- Typical uses: web server, HTTP requests, MQTT/IoT dashboards, remote control from a phone browser.
- Bare ESP-01 modules use **AT commands** over UART; dev boards (NodeMCU, ESP32 DevKit) are easier.

Minimal connection example:

```cpp
#include <WiFi.h>             // ESP32 (use <ESP8266WiFi.h> for ESP8266)

void setup() {
  Serial.begin(115200);
  WiFi.begin("YourSSID", "YourPassword");
  while (WiFi.status() != WL_CONNECTED) { delay(500); Serial.print("."); }
  Serial.println(WiFi.localIP());
}
void loop() {}
```

## 9.6 nRF24L01 Wireless Communication

The nRF24L01(+) is a low-cost **2.4 GHz** radio transceiver controlled over **SPI**. It is the link used in the RC airplane project (Chapter 14).

- Supply: **1.9–3.6 V (use 3.3 V)**. The signal pins tolerate 5 V in practice (per datasheet), but the supply must **not** be 5 V.
- Pins: VCC, GND, CE, CSN, SCK, MOSI, MISO, IRQ (optional).
- 126 channels, data rates 250 kbps / 1 Mbps / 2 Mbps. Lower data rate = more range.
- Maximum payload: **32 bytes** per packet.
- Library: **RF24** (by TMRh20).
- **Power stability is the #1 problem.** Add a 10–100 µF capacitor close to VCC–GND of the module, or use an adapter board with its own 3.3 V regulator.
- **PA/LNA version** (with external antenna) can reach hundreds of meters in open space; real range depends heavily on the environment and power supply.

Pin connections on Uno/Nano: CE → 9, CSN → 10, SCK → 13, MOSI → 11, MISO → 12.

```cpp
// Transmitter
#include <SPI.h>
#include <RF24.h>
RF24 radio(9, 10);
const byte address[6] = "00001";

void setup() {
  radio.begin();
  radio.openWritingPipe(address);
  radio.setPALevel(RF24_PA_LOW);
  radio.stopListening();
}
void loop() {
  const char text[] = "Hello";
  radio.write(&text, sizeof(text));
  delay(1000);
}
```

```cpp
// Receiver
#include <SPI.h>
#include <RF24.h>
RF24 radio(9, 10);
const byte address[6] = "00001";

void setup() {
  Serial.begin(9600);
  radio.begin();
  radio.openReadingPipe(0, address);
  radio.setPALevel(RF24_PA_LOW);
  radio.startListening();
}
void loop() {
  if (radio.available()) {
    char text[32] = "";
    radio.read(&text, sizeof(text));
    Serial.println(text);
  }
}
```

## 9.7 GPS Communication

GPS modules (e.g. NEO-6M) send position data over **UART**, usually at **9600 baud**, as text **NMEA sentences** such as `$GPGGA` (fix data) and `$GPRMC` (position, speed, date).

- Use the **TinyGPS++** library to parse sentences into latitude, longitude, altitude, speed, satellites and time.
- Wire module TX → Arduino RX (SoftwareSerial pin), module RX → Arduino TX (if needed), VCC and GND (check module voltage).
- Needs a clear view of the sky; a **cold start** can take minutes. A blinking LED on the module often means a fix.
- Update rate is commonly 1 Hz; consumer accuracy is a few meters.
- Always check `gps.location.isValid()` before using values.

```cpp
#include <SoftwareSerial.h>
#include <TinyGPS++.h>
SoftwareSerial ss(4, 3);   // Arduino RX = 4 (from GPS TX), TX = 3
TinyGPSPlus gps;

void setup() { Serial.begin(9600); ss.begin(9600); }
void loop() {
  while (ss.available()) gps.encode(ss.read());
  if (gps.location.isUpdated() && gps.location.isValid()) {
    Serial.print(gps.location.lat(), 6); Serial.print(", ");
    Serial.println(gps.location.lng(), 6);
  }
}
```

## 9.8 Transmitter and Receiver Systems

A transmitter/receiver (TX/RX) system has this structure:

```
Inputs (joysticks, switches) → Arduino TX → radio → radio → Arduino RX → Outputs (servos, ESC, motors)
```

Good design rules:
- **Pack data in a `struct`** so transmitter and receiver share one format.
- Send **only what's needed**; keep packets small (fits in 32 bytes for nRF24L01).
- Send **at a fixed rate** (e.g. 20–50 times per second), not as fast as possible.
- Add a **checksum or sequence number** to detect bad or lost packets.
- **Failsafe:** if the receiver gets no valid packet for a set time (e.g. 500 ms), set outputs to a safe state (motors off, throttle zero).
- Optional **telemetry** (e.g. battery voltage) can go back using acknowledgment payloads.
- Keep loops **non-blocking** (`millis()`), so a delay doesn't make the link stall.

```cpp
struct Packet {
  int16_t throttle;
  int16_t yaw;
  int16_t pitch;
  int16_t roll;
  uint8_t flags;
};
Packet data;

// Transmitter: radio.write(&data, sizeof(data));
// Receiver:    radio.read(&data, sizeof(data));  lastPacket = millis();
// Failsafe:    if (millis() - lastPacket > 500) { /* safe outputs */ }
```

## 9.9 Communication Range and Signal Interference

2.4 GHz is a crowded band (Wi-Fi, Bluetooth, microwave ovens, many other radios).

Factors that reduce range:
- Obstacles (walls, metal, human body, ground)
- Poor antenna orientation or no line of sight
- Low or noisy power supply
- High data rate (lower rate = better sensitivity)
- Interference from nearby 2.4 GHz devices

Ways to improve it:
- Use the **PA/LNA** module with a good antenna and a clean 3.3 V supply
- Lower the data rate (e.g. 250 kbps)
- Pick a **quiet channel**: Wi-Fi mostly uses 2.412–2.472 GHz (channels 1–13), so high nRF24 channels (about 100 and above) often have less interference. Check local regulations
- Keep antennas away from metal, batteries and motors, and mount them vertically
- Use decoupling capacitors; separate noisy motor wiring from radio modules
- Test range in steps and record results (see the practical work)

## 9.10 Wireless Troubleshooting

| Symptom | Likely causes and fixes |
|---|---|
| No communication at all | TX/RX not crossed (UART); no common GND; wrong baud; wrong pins; both modules set as transmitters |
| nRF24L01 not detected (`radio.begin()` fails / `isChipConnected()` false) | Wrong CE/CSN pins; weak 3.3 V supply; loose wires; module fake/damaged; add capacitor |
| Works close but drops at distance | Power issues, antenna, channel interference; lower data rate; use PA/LNA |
| Random or garbled characters | Baud mismatch; noise; long wires; voltage level mismatch |
| I2C device not found | Wrong address; SDA/SCL swapped; no pull-ups; different voltage; run the scanner |
| Bluetooth won't pair or connect | Wrong pairing code; module in AT mode; baud mismatch; RX divider missing |
| ESP resets or crashes on Wi-Fi connect | Insufficient current; add capacitor and a stable supply |
| Intermittent loss during motor operation | Motor noise on power or radio; separate/shield wiring, add capacitors |
| Delayed or jerky control | Code uses long `delay()`; send rate too low/high; add rate control with `millis()` |

---

## Practical Work
1. Send data between two Arduinos over UART.
2. Scan the I2C bus for device addresses.
3. Control an LED from a phone via Bluetooth.
4. Send joystick data between two nRF24L01 modules.
5. Measure usable range and note interference sources.

## Safety Notes
- Most radio modules are 3.3 V: use proper regulation and level shifting.
- Add a decoupling capacitor close to nRF24L01 modules to avoid dropouts.
- Follow local regulations for radio transmission power and frequencies.

## Review Questions
1. Why must TX and RX be crossed in UART, and what else must match?
2. How can many sensors share the same two wires in I2C?
3. What does each of the four SPI lines do?
4. Why can't you connect an HC-05 RX pin straight to a 5 V Arduino pin?
5. What problems does an nRF24L01 have with an unstable power supply?
6. Why should a receiver implement a failsafe timeout?
7. Give three ways to improve nRF24L01 range.

## How Each Topic Is Taught
1. Theoretical Explanation
2. Component Identification
3. Datasheet and Pinout Analysis
4. Circuit Diagram and Wiring
5. Programming and Code Explanation
6. Practical Experiment
7. Testing and Measurement
8. Troubleshooting
9. Safety Precautions
10. Review Questions and Practical Exercises

## Suggested Folder Structure

```
chapter-09-communication-systems/
├── README.md
├── notes/         # theory and datasheet summaries
├── diagrams/      # circuit diagrams and wiring
├── code/          # Arduino sketches (.ino)
└── tests/         # measurements and test results
```

## Chapter Checklist
- [ ] 9.1 UART Communication
- [ ] 9.2 I2C Communication
- [ ] 9.3 SPI Communication
- [ ] 9.4 Bluetooth Modules (HC-05/HC-06)
- [ ] 9.5 Wi-Fi Modules (ESP8266/ESP32)
- [ ] 9.6 nRF24L01 Wireless Communication
- [ ] 9.7 GPS Communication
- [ ] 9.8 Transmitter and Receiver Systems
- [ ] 9.9 Communication Range and Signal Interference
- [ ] 9.10 Wireless Troubleshooting
- [ ] Review questions completed
- [ ] Practical exercises tested and documented

---
Previous: Chapter 8 | Next: Chapter 10