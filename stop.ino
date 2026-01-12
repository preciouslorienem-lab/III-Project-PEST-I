void stop() {
  analogWrite(ENA, speed);
  analogWrite(ENB, speed);
  
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}