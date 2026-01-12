void pump() {
  digitalWrite(relayPin, HIGH);
  delay(3000); // Run the pump for 3 seconds
  digitalWrite(relayPin, LOW);
}