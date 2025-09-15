#include <OneWire.h>
#include <DallasTemperature.h>

// --- Pins ---
const int DO_PIN = A0;           // DO signal connected to A0
const int ONE_WIRE_BUS = 2;      // DS18B20 data pin

// --- DO calibration constants ---
const float VREF   = 5.0;        // UNO ADC reference (5V)
const int   ADC_MAX = 1023;      // UNO 10-bit ADC
const float CAL1_V = 469.2;      // <-- Replace with YOUR measured mV at air-sat calibration
const float CAL1_T = 27.69;       // <-- Replace with calibration temperature (°C)

// --- Temp sensor setup ---
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

// Function: theoretical DO saturation in mg/L (freshwater, 1 atm)
float DOsaturation(float T) {
  // Polynomial approx 0–40°C
  return 14.621 - 0.41022 * T + 0.007991 * T * T - 0.000077774 * T * T * T;
}

void setup() {
  Serial.begin(115200);
  pinMode(DO_PIN, INPUT);
  pinMode(ONE_WIRE_BUS, INPUT_PULLUP);  // enable internal pull-up if no resistor
  sensors.begin();

  Serial.println("DO + Temperature Monitoring");
}

void loop() {
  // --- Read analog DO voltage ---
  int adc = analogRead(DO_PIN);
  float volts = (adc * VREF) / ADC_MAX;
  float mV = volts * 1000.0;

  // --- Read water temperature ---
  sensors.requestTemperatures();
  float tempC = sensors.getTempCByIndex(0);

  // --- Compute DO ---
  float DO_mgL = NAN;
  if (CAL1_V > 0) {
    float DO_sat = DOsaturation(tempC);
    DO_mgL = (mV / CAL1_V) * DO_sat;
  }

  // --- Print results ---
  Serial.print("ADC="); Serial.print(adc);
  Serial.print("  mV="); Serial.print(mV, 1);
  Serial.print("  Temp="); Serial.print(tempC, 2); Serial.print(" C");

  if (!isnan(DO_mgL)) {
    Serial.print("  DO="); Serial.print(DO_mgL, 2); Serial.println(" mg/L");
  } else {
    Serial.println("  DO=NA (not calibrated yet)");
  }

  delay(1000);
}
