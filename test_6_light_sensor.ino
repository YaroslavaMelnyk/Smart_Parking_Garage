// Test 6: LDR light sensor (photoresistor)
// Prints the raw analog value 0..1023 (9600 baud).
// Measured: finger on the sensor ~170, room light ~265, phone flashlight ~800.
// Wiring: LDR between 5V and A0, 10k resistor between A0 and GND (voltage divider)

void setup() {
  Serial.begin(9600);
}

void loop() {
  int raw = analogRead(A0);          // read the light sensor: 0..1023
  Serial.println(raw);               // print the raw value
  delay(300);
}
