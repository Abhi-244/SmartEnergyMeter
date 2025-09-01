const int sensorPin = A0;
const int relayPin = 8;
const int buzzerPin = 7;

void setup() {
  Serial.begin(9600);
  pinMode(relayPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
}

void loop() {
  int sensorValue = analogRead(sensorPin);
  float voltage = sensorValue * (5.0 / 1023.0);
  float current = (voltage - 2.5) / 0.066;  // ACS712 (simulated)
  float power = current * 230.0;

  Serial.print("Current: ");
  Serial.print(current);
  Serial.print(" A | Power: ");
  Serial.print(power);
  Serial.println(" W");

  if (power > 500.0) {
    digitalWrite(relayPin, LOW);     // Turn OFF load (LED)
    digitalWrite(buzzerPin, HIGH);   // Buzzer ON
  } else {
    digitalWrite(relayPin, HIGH);    // Load ON (LED ON)
    digitalWrite(buzzerPin, LOW);    // Buzzer OFF
  }

  delay(1000);
}
