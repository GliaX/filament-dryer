#include <LiquidCrystal.h>

LiquidCrystal lcd(9, 10, 8, 7, 5, 4);

const int THERM_PIN  = A0; // Thermistor analog input pin (T-sens)
const int POT_PIN    = A1; // Setpoint potentiometer analog input pin (T-cont)
const int HEATER_PIN = 3;  // PWM output pin driving heater stage (H)

const float SERIES_R  = 10000.0;  // Fixed pull-up resistor R2 value in ohms
const float NOMINAL_R = 100000.0; // Thermistor resistance at nominal temperature
const float NOMINAL_T = 25.0;     // Nominal temperature in Celsius
const float BETA      = 3950.0;   // Thermistor Beta coefficient

const int   SET_MIN = 30;    // Minimum allowed target temperature in Celsius
const int   SET_MAX = 110;   // Maximum allowed target temperature in Celsius
const float CUTOFF  = 120.0; // Over-temperature safety cutoff in Celsius

// Initial PID gains (tune empirically for the specific heat bed)
float Kp = 30.0;
float Ki = 0.3;
float Kd = 100.0;

const unsigned long LOOP_MS = 250; // Control loop interval in milliseconds
float integral = 0.0;
float lastTemp = 0.0;
bool firstRun = true;
unsigned long lastTime = 0;

// Read and average ADC samples to convert thermistor resistance to Celsius
float readTemp() {
  long sum = 0;
  for (int i = 0; i < 16; i++) {
    sum += analogRead(THERM_PIN);
    delay(2);
  }

  float adc = sum / 16.0;

  // Reject open/short or out-of-range ADC readings
  if (adc <= 1.0 || adc >= 1022.0) {
    return -999.0;
  }

  // Voltage divider with SERIES_R tied to 5V and thermistor tied to GND
  float r = SERIES_R / (1023.0 / adc - 1.0);

  // Steinhart-Hart simplified Beta equation converted from Kelvin to Celsius
  float kelvin = 1.0 / (log(r / NOMINAL_R) / BETA + 1.0 / (NOMINAL_T + 273.15));
  return kelvin - 273.15;
}

void setup() {
  pinMode(HEATER_PIN, OUTPUT);
  analogWrite(HEATER_PIN, 0); // Ensure heater is off at startup
  lcd.begin(20, 4);           // Initialize 20x4 character LCD
  lastTime = millis();
}

void loop() {
  unsigned long now = millis();
  if (now - lastTime < LOOP_MS) {
    return;
  }

  float dt = (now - lastTime) / 1000.0; // Elapsed time in seconds
  lastTime = now;

  float temp = readTemp();
  int target = map(analogRead(POT_PIN), 0, 1023, SET_MIN, SET_MAX);
  bool fault = (temp == -999.0) || (temp > CUTOFF);

  int pwm = 0;

  if (fault) {
    // Disable heater output and reset controller state on fault
    analogWrite(HEATER_PIN, 0);
    integral = 0.0;
    firstRun = true;
  } else {
    if (firstRun) {
      lastTemp = temp;
      firstRun = false;
    }

    float error = target - temp;

    // Accumulate integral term only near setpoint to reduce windup
    if (abs(error) < 10.0 && Ki > 0.0001) {
      integral += error * dt;
      float maxIntegral = 255.0 / Ki;
      integral = constrain(integral, -maxIntegral, maxIntegral);
    } else {
      integral = 0.0;
    }

    // Derivative on measurement to avoid setpoint step spikes
    float derivative = -(temp - lastTemp) / dt;
    lastTemp = temp;

    float out = (Kp * error) + (Ki * integral) + (Kd * derivative);
    pwm = constrain((int)out, 0, 255);
    analogWrite(HEATER_PIN, pwm);
  }

  int pct = (pwm * 100) / 255;

  // Render status lines with trailing spaces to clear stale characters
  lcd.setCursor(0, 0);
  lcd.print("   BED CONTROLLER   ");

  lcd.setCursor(0, 1);
  if (fault) {
    lcd.print("Temp: ERROR         ");
  } else {
    lcd.print("Temp:   ");
    lcd.print(temp, 1);
    lcd.print(" C     ");
  }

  lcd.setCursor(0, 2);
  lcd.print("Set:    ");
  lcd.print(target);
  lcd.print(" C     ");

  lcd.setCursor(0, 3);
  if (fault) {
    lcd.print("FAULT - HEATER OFF  ");
  } else {
    lcd.print("Power:  ");
    lcd.print(pct);
    lcd.print(" %     ");
  }
}
