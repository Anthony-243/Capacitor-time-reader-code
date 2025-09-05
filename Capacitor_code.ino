
// Capacitor Timer Reader on ESP32
const int capPin = 32;          // ADC pin connected to capacitor
const float VREF = 3.3;         // Reference voltage of ESP32 ADC (adjust if needed)
const int ADC_RES = 4095;       // 12-bit ADC resolution

void setup() {
  Serial.begin(115200);
  delay(500);  // Small delay for Serial to stabilize
  Serial.println("ESP32 Capacitor Voltage Reader Started");
}

void loop() {
  // Take multiple samples for stability
  long sum = 0;
  const int samples = 10;
  for (int i = 0; i < samples; i++) {
    sum += analogRead(capPin);
    delay(5); // small delay between samples
  }

  int rawValue = sum / samples;                 // Average raw ADC reading
  float voltage = (rawValue * VREF) / ADC_RES;  // Convert to volts

  Serial.print("Capacitor Voltage: ");
  Serial.print(voltage, 3); // 3 decimal places
  Serial.print(" V (Raw: ");
  Serial.print(rawValue);
  Serial.println(")");

  delay(200);  // Sampling interval
}