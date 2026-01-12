/* digitalWrite(trigPin, LOW);
 delayMicroseconds(2);
 digitalWrite(trigPin, HIGH);
 delayMicroseconds(10);
 digitalWrite(trigPin, LOW);

// read echo time
 long duration = pulseIn(echoPin, HIGH);

 //calculate in cm
 float distance = duration * 0.0343 / 2;
 
 // print monitor
 Serial.print("Distance: ");
 Serial.print(distance);
 Serial.println("cm");

 delay(1000);

if (distance > 0 && distance <= stopDistance) {
    analogWrite(ENA, 0);
    analogWrite(ENB, 0);

    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, LOW); 
  } else {
    analogWrite(ENA, speed);
    analogWrite(ENB, speed);

    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW); 
  }

  for (int angle = 0; angle <= 180; angle++) {
    myServo.write(angle);
    delay(slowSpeed);
  }
  for (int angle = 180; angle >= 0; angle--) {
    myServo.write(angle);
    delay(slowSpeed);
  }
  delay(500);

  digitalWrite(relayPin, LOW);
  delay(5000);

  digitalWrite(relayPin, HIGH);
  delay(5000); */

