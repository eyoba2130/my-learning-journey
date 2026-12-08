# Chapter 4: Arduino Input Devices and Sensors — Detailed Explanation

An Arduino can only react to what it can measure. Inputs convert a physical quantity (a press, light, distance, heat, motion) into a voltage or digital signal that the microcontroller can read. This chapter covers the most common input devices, how they work, how to wire them and how to read them in code.

> Voltages below assume a 5V Arduino Nano/Uno (ATmega328P) with a 10-bit ADC (0–1023).

---

## 4.1 Digital Input Devices

A digital input reads only two states: **HIGH** (about 5V) or **LOW** (about 0V). On the ATmega328P at 5V, a reading above roughly 3V is HIGH and below roughly 1.5V is LOW; in between is undefined.

**Floating pins:** an input pin connected to nothing picks up noise and reads randomly. Always give it a defined level with a **pull-up** (resistor to 5V) or **pull-down** (resistor to GND).

The Arduino has built-in pull-up resistors (about 20–50 kΩ), enabled with `INPUT_PULLUP`:

```cpp
pinMode(2, INPUT_PULLUP);   // pin idles HIGH
int state = digitalRead(2); // LOW when connected to GND
```

## 4.2 Push Buttons and Switches

A push button connects two points while pressed. The easiest wiring: one leg to the pin, the other leg to GND, with `INPUT_PULLUP`. The pin reads **HIGH when released and LOW when pressed** (inverted logic).

**Bounce:** real contacts bounce for about 5–50 ms, so one press can look like many. Fix it in code by ignoring changes for a short time:

```cpp
const int BTN = 2;
bool lastState = HIGH;
unsigned long lastChange = 0;

void setup() {
  pinMode(BTN, INPUT_PULLUP);
  Serial.begin(9600);
}

void loop() {
  bool s = digitalRead(BTN);
  if (s != lastState && millis() - lastChange > 30) {
    lastChange = millis();
    lastState = s;
    if (s == LOW) Serial.println("Pressed");
  }
}
```

Switches (toggle, slide) work the same way but stay in one state.

## 4.3 Potentiometers

A potentiometer is a variable **voltage divider**. Outer pins go to 5V and GND; the middle pin (wiper) outputs a voltage between 0 and 5V depending on the knob position. Connect the wiper to an analog pin.

- `analogRead()` returns 0–1023 (5V ÷ 1024 ≈ 4.9 mV per step).
- Use `map()` to scale to something useful.

```cpp
int raw = analogRead(A0);
int angle = map(raw, 0, 1023, 0, 180);   // e.g. for a servo
```

Typical value: 10 kΩ linear.

## 4.4 LDR Light Sensors

An LDR (light dependent resistor) has **high resistance in the dark (megaohms) and low resistance in bright light (hundreds of ohms to a few kΩ)**. An Arduino reads voltage, not resistance, so build a divider: LDR + fixed resistor (commonly 10 kΩ) with the middle point to an analog pin.

Higher or lower reading depends on which side the LDR sits, so test with a Serial print. For on/off decisions (automatic light), add a **hysteresis**: turn ON below one threshold and OFF above a slightly higher one, so the light doesn't flicker at the boundary.

## 4.5 Ultrasonic Sensors (HC-SR04)

The HC-SR04 sends an ultrasonic burst and times the echo.

- Pins: VCC (5V), Trig, Echo, GND.
- Trigger with a 10 µs HIGH pulse; Echo goes HIGH for as long as the sound takes to go and return.
- **Distance (cm) = duration (µs) × 0.0343 ÷ 2**, roughly `duration / 58`.
- Range about 2–400 cm, detection cone about 15°.

```cpp
long readCm() {
  digitalWrite(TRIG, LOW);  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  long us = pulseIn(ECHO, HIGH, 30000);  // timeout 30 ms
  return us * 0.0343 / 2;
}
```

Limitations: soft materials (cloth, foam) and angled surfaces reflect poorly; temperature changes the speed of sound slightly.

## 4.6 IR Sensors

Common IR obstacle/line modules contain an infrared LED and a photodiode with a comparator. They give a **digital output** (often LOW when an object is detected) and many have a trimmer to adjust sensitivity.

- Obstacle detection: effective range is a few cm to about 30 cm depending on the module.
- Line following: black surfaces absorb IR, white reflects it.
- Weak points: direct sunlight and strongly absorbing/shiny surfaces.

(IR remote receivers such as 38 kHz demodulating receivers are a different part, used with IR remotes.)

## 4.7 Temperature Sensors

| Sensor | Output | Notes |
|---|---|---|
| **LM35** | Analog, 10 mV per °C | Simple, no calibration needed for basics |
| **DS18B20** | Digital (1-Wire) | Accurate (about ±0.5°C), needs 4.7 kΩ pull-up, libraries OneWire + DallasTemperature |
| **NTC thermistor** | Resistance changes | Use a voltage divider and the Steinhart–Hart/Beta equation |

LM35 example (5V reference):

```cpp
float v = analogRead(A0) * 5.0 / 1023.0;
float tempC = v * 100.0;   // 10 mV per °C
```

## 4.8 Humidity Sensors

The **DHT11** and **DHT22** measure temperature and relative humidity over a single data wire.

- DHT11: about 20–80% RH (±5%), 0–50°C, slow, inexpensive.
- DHT22: about 0–100% RH (±2–5%), −40 to 80°C, more accurate.
- Read no faster than about once per 1–2 seconds.
- Use a DHT library; add a pull-up (about 10 kΩ) if the module doesn't include one.

## 4.9 Joystick Modules

A joystick module is two potentiometers (X and Y axes) plus a push button.

- VRx and VRy go to analog pins; at rest each reads about 512.
- SW is the button, normally read with `INPUT_PULLUP` (LOW when pressed).
- Add a **deadzone** (for example ±20) around the centre so small drift is ignored.

```cpp
int x = analogRead(A0) - 512;
if (abs(x) < 20) x = 0;
```

This is the basis of the RC transmitter in Chapter 14.

## 4.10 MPU6050 Accelerometer and Gyroscope

The MPU6050 combines a 3-axis accelerometer and 3-axis gyroscope on **I2C** (default address `0x68`; `0x69` if AD0 is HIGH). On Nano/Uno: SDA = A4, SCL = A5.

- Accelerometer ranges ±2/4/8/16 g (at ±2 g: 16384 LSB per g).
- Gyroscope ranges ±250/500/1000/2000 °/s (at ±250: 131 LSB per °/s).
- **Tilt from accelerometer:** pitch/roll via `atan2()`. Accurate over time but noisy and affected by vibration.
- **Gyroscope:** smooth and fast, but integrating it **drifts**.
- A **complementary filter** combines both: `angle = 0.98 × (angle + gyro × dt) + 0.02 × accelAngle`.

The module wakes from sleep by writing 0 to register `0x6B`. Most people use a library (for example Adafruit MPU6050 or MPU6050 by Electronic Cats).

## 4.11 GPS Modules

Modules like the **NEO-6M** output position over UART (commonly 9600 baud) as **NMEA sentences** (`$GPGGA`, `$GPRMC`, …) containing time, latitude, longitude, altitude, speed and satellite count.

- Use the **TinyGPS++** library and `SoftwareSerial` (or a hardware serial port) to parse them.
- Needs a clear view of the sky; the first fix (cold start) can take from under a minute to several minutes.
- Update rate is typically 1 Hz by default.
- Check the module's supply and logic voltage.

## 4.12 Current and Voltage Sensors

**Voltage:** the ADC accepts only 0–5V. To measure higher voltages, use a divider: `Vin = Vout × (R1 + R2) / R2`. Common "0–25V" modules use 30 kΩ and 7.5 kΩ (ratio 5). **Never connect more than 5V directly to an analog pin.**

**Current:**
- **ACS712** (Hall effect): analog output centred at 2.5V at zero current; sensitivity about 185 mV/A (5 A), 100 mV/A (20 A), 66 mV/A (30 A).
- **INA219** (I2C): measures bus voltage and current via a shunt resistor with built-in ADC; more accurate.
- Measure the zero-current offset first and subtract it.

## 4.13 Sensor Calibration and Troubleshooting

**Calibration methods**
- **Offset:** subtract the reading when the true value is zero (zero-current, level MPU6050, etc.).
- **Two-point (gain + offset):** compare two known reference values with the sensor, then fit `real = gain × raw + offset`.
- **Reference:** use a trusted multimeter, thermometer, or ruler.

**Reducing noise**
- Average several samples, or use a median filter.
- Add a small capacitor (about 100 nF) near the sensor's power pins.
- Keep sensor wires short and away from motor wiring.

**Common faults**

| Symptom | Likely cause |
|---|---|
| Random/jumping readings | Floating pin, missing pull-up, noise |
| Always 0 or max | Wrong pin, wrong wiring, no power |
| Slow drift | Temperature effects, gyro integration |
| I2C device not found | Wrong address, swapped SDA/SCL, no pull-ups, wrong voltage |
| Readings change when motors run | Supply noise, shared power, missing decoupling |

---

## Practical Exercises
1. Button with debounce counting presses on Serial Monitor.
2. Potentiometer controlling LED brightness (PWM).
3. Light-activated lamp with hysteresis (LDR).
4. HC-SR04 parking sensor: faster beeping as distance shrinks.
5. MPU6050 tilt display; compare accelerometer-only vs complementary filter.
6. Calibrate a temperature sensor against a reference thermometer.

## Review Questions
1. Why does a floating input read randomly, and how do you fix it?
2. Why does `INPUT_PULLUP` invert the button logic?
3. How do you convert an HC-SR04 echo time into distance?
4. Why do accelerometer and gyroscope readings need to be combined?
5. How can you safely measure a 12V battery with Arduino?