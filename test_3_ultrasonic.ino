// Test 3: HC-SR04 ultrasonic distance sensor
// Prints the distance in cm to the Serial Monitor (9600 baud).
// Wiring: VCC -> 5V, Trig -> pin 7, Echo -> pin 8, GND -> GND

const int TRIG_PIN = 7;   // "mouth" of the sensor (sends sound)
const int ECHO_PIN = 8;   // "ear" of the sensor (hears the echo)

void setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  Serial.begin(9600);     // start talking to the laptop
}

void loop() {
  // send a short ultrasonic "ping"
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // measure how long the echo takes to come back (microseconds)
  long duration = pulseIn(ECHO_PIN, HIGH, 25000);

  // convert time to distance: speed of sound, there and back
  float distance = duration * 0.0343 / 2;

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  delay(200);             // measure 5 times per second
}
