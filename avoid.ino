void avoid() {
  stop();
  delay(500);

  // Analyze right side
  servo.write(0);
  delay(5000);
  int distanceRight = measure();

  // Analyze left side
  servo.write(180);
  delay(5000);
  int distanceLeft = measure();

  servo.write(90); // Reset servo position

  // Decide where to turn
  if (distanceRight < detection && distanceLeft >= detection) {
    Serial.println("Obstacle on the right side detected, turning left.");
    left();
  } else if (distanceLeft < detection && distanceRight >= detection) {
    Serial.println("Obstacle on the left side detected, turning right.");
    right();
  } else {
    // If both sides clear or both sides blocked, turn right by default
    Serial.println("Uncertain environment, defaulting to right.");
    right();
  }
}