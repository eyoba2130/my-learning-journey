/*
  PROJECT:  LED CONTROL SYSTEM
  BOARD: Arduino UNO

  LED A: Fast Blinking
  LED B: Automatic Fade In
  LED C: Potentiometer Brightness Control
  LED D, E, F: Sequential Lighting

  Created for Abaynew
*/

// ---------------- PIN DEFINITIONS ----------------

const int LED_A = 2;
const int LED_B = 3;
const int LED_C = 5;

const int LED_D = 6;
const int LED_E = 7;
const int LED_F = 8;

const int POT_PIN = A0;


// ---------------- TIME SETTINGS ----------------

const unsigned long BLINK_INTERVAL = 500;

const unsigned long FADE_DURATION = 3000;

const unsigned long SEQUENCE_INTERVAL = 500;


// ---------------- LED A VARIABLES ----------------

unsigned long previousBlinkTime = 0;

bool ledAState = HIGH;


// ---------------- LED B VARIABLES ----------------

unsigned long fadeStartTime = 0;


// ---------------- SETUP ----------------

void setup() {

  pinMode(LED_A, OUTPUT);
  pinMode(LED_B, OUTPUT);
  pinMode(LED_C, OUTPUT);

  pinMode(LED_D, OUTPUT);
  pinMode(LED_E, OUTPUT);
  pinMode(LED_F, OUTPUT);

  pinMode(POT_PIN, INPUT);

  // Initial LED states

  digitalWrite(LED_A, HIGH);

  analogWrite(LED_B, 0);
  analogWrite(LED_C, 0);

  digitalWrite(LED_D, LOW);
  digitalWrite(LED_E, LOW);
  digitalWrite(LED_F, LOW);

}


// ---------------- MAIN LOOP ----------------

void loop() {

  unsigned long currentTime = millis();


  // ========== LED A: FAST BLINKING ==========

  if (currentTime - previousBlinkTime >= BLINK_INTERVAL) {

    previousBlinkTime = currentTime;

    ledAState = !ledAState;

    digitalWrite(LED_A, ledAState);

  }


  // ========== LED B: AUTOMATIC FADE IN ==========

  unsigned long fadeElapsed = currentTime - fadeStartTime;

  if (fadeElapsed >= FADE_DURATION) {

    fadeStartTime = currentTime;

    fadeElapsed = 0;

  }

  int brightness = map(
    fadeElapsed,
    0,
    FADE_DURATION,
    0,
    255
  );

  analogWrite(LED_B, brightness);


  // ========== LED C: POTENTIOMETER CONTROL ==========

  int potValue = analogRead(POT_PIN);

  int ledBrightness = map(
    potValue,
    0,
    1023,
    0,
    255
  );

  analogWrite(LED_C, ledBrightness);


  // ========== LED D, E, F: SEQUENTIAL LIGHTING ==========

  int sequenceStep =
    (currentTime / SEQUENCE_INTERVAL) % 4;

  switch (sequenceStep) {

    case 0:

      digitalWrite(LED_D, HIGH);
      digitalWrite(LED_E, LOW);
      digitalWrite(LED_F, LOW);

      break;


    case 1:

      digitalWrite(LED_D, HIGH);
      digitalWrite(LED_E, HIGH);
      digitalWrite(LED_F, LOW);

      break;


    case 2:

      digitalWrite(LED_D, HIGH);
      digitalWrite(LED_E, HIGH);
      digitalWrite(LED_F, HIGH);

      break;


    case 3:

      digitalWrite(LED_D, LOW);
      digitalWrite(LED_E, LOW);
      digitalWrite(LED_F, LOW);

      break;

  }

}