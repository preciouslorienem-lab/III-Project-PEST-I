unsigned int measure() {
  int numReadings = 5;
  float totalVoltage = 0;

  for (int i = 0; i < numReadings; i++) {
    totalVoltage += analogRead(Sensor) * (5.0 / 1023.0);
    delay(10); // Small delay to stabilize readings
  }

  float voltage = totalVoltage / numReadings;
  int distance = 27.86 * pow(voltage, -1.15);

  Serial.print("Avg Voltage: ");
  Serial.print(voltage);
  Serial.print("V | Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  delay(2500);
  return distance;
}
