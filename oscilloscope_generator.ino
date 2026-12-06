// =====================================================
//   ARDUINO UNO OSCILLOSCOPE & FUNCTION GENERATOR
//   Author: Martin Ezequiel Guerrero Guaman (USFQ)
// =====================================================

// ---- Pin Definitions ----
#define SEL0_PIN 2      // Mode switch: Sine (HIGH) / Square (LOW)
#define SEL1_PIN 3      // Mode switch: External Oscilloscope (active LOW)
#define SEL2_PIN A3     // Mode switch: DC Source (active LOW, A3 as digital)

#define SENO_PIN A5     // Filtered sine wave feedback input
#define CUAD_PIN A2     // Filtered square wave feedback input
#define EXT_PIN  A4     // Auxiliary external input
#define EXT2_PIN A0     // Primary external oscilloscope input (0-5V)

#define PWM_SENO 9      // Sine wave PWM output
#define PWM_CUAD 10     // Square wave PWM output
#define PWM_DC   6      // DC voltage PWM output

// ---- System Parameters ----
float freq = 10.0;       // Generated waveform frequency (Hz)
float dcVoltage = 2.5;   // Target DC output voltage (0-5V)
unsigned long t0;        // Reference start time (us)

void setup() {
  Serial.begin(115200);

  // Mode selector switches using internal pull-up resistors
  pinMode(SEL0_PIN, INPUT_PULLUP);
  pinMode(SEL1_PIN, INPUT_PULLUP);
  pinMode(SEL2_PIN, INPUT_PULLUP);

  // PWM outputs
  pinMode(PWM_SENO, OUTPUT);
  pinMode(PWM_CUAD, OUTPUT);
  pinMode(PWM_DC, OUTPUT);

  t0 = micros();
}

void loop() {
  // 1. Read DIP-switch state
  int s0 = digitalRead(SEL0_PIN);
  int s1 = digitalRead(SEL1_PIN);
  int s2 = digitalRead(SEL2_PIN);

  // 2. Acquire analog channels (10-bit ADC: 0-1023 -> 0-5V)
  int rawSeno = analogRead(SENO_PIN);
  int rawCuad = analogRead(CUAD_PIN);
  int rawExt  = analogRead(EXT_PIN);
  int rawExt2 = analogRead(EXT2_PIN);

  float vSeno = rawSeno * (5.0 / 1023.0);
  float vCuad = rawCuad * (5.0 / 1023.0);
  float vExt  = rawExt  * (5.0 / 1023.0);
  float vExt2 = rawExt2 * (5.0 / 1023.0);

  // 3. Synthesize waveforms and update PWM duty cycles (0-255)
  float t = (micros() - t0) / 1e6;
  float phase = freq * t;

  float ySeno = sin(2.0 * PI * phase);
  float yCuad = (ySeno > 0.0) ? 1.0 : -1.0;

  // Shift and scale to 0-5V range
  float ySenoVolt = (ySeno + 1.0) * 2.5;
  float yCuadVolt = (yCuad + 1.0) * 2.5;

  int pwmSeno = (int)(ySenoVolt * 255.0 / 5.0);
  int pwmCuad = (int)(yCuadVolt * 255.0 / 5.0);
  int pwmDC   = (int)(dcVoltage * 255.0 / 5.0);

  analogWrite(PWM_SENO, pwmSeno);
  analogWrite(PWM_CUAD, pwmCuad);
  analogWrite(PWM_DC, pwmDC);

  // 4. Stream selected channel(s) to Arduino Serial Plotter
  if (s2 == LOW) {
    // DC Mode
    Serial.println(dcVoltage);
  }
  else if (s1 == LOW) {
    // External Oscilloscope Mode
    Serial.println(vExt2);
  }
  else if (s0 == HIGH) {
    // Sine Wave Generator Mode (Ideal Ref | Filtered Feedback | Aux)
    Serial.print(ySenoVolt);
    Serial.print(" ");
    Serial.print(vSeno);
    Serial.print(" ");
    Serial.println(vExt);
  }
  else {
    // Square Wave Generator Mode (Ideal Ref | Filtered Feedback | Aux)
    Serial.print(yCuadVolt);
    Serial.print(" ");
    Serial.print(vCuad);
    Serial.print(" ");
    Serial.println(vExt);
  }

  // Stability delay for Serial Plotter visualization (~100 Hz effective rate)
  delay(10);
}
