#include <Wire.h>        // I2C communication
#include <LiquidCrystal_I2C.h> // LCD library
#include <Servo.h>
#include <DHT.h>

Servo servo;

// Enable pins for motors
#define ENA 5 
#define ENB 10 

// Left motors
#define IN1 6
#define IN2 7

// Right motors
#define IN3 8
#define IN4 9

// Infrared Distance Sensor
#define Sensor A0  // Analog pin

#define SOIL_MOISTURE_PIN A3  // Analog pin for soil sensor
#define PIR_PIN_1 53 
#define PIR_PIN_2 51          // Digital pin for motion sensors

#define DHTPIN 52         // DHT sensor data pin
#define DHTTYPE DHT22     // Use DHT22 if you have one

DHT dht(DHTPIN, DHTTYPE);

// Channel relay for pump
const int relayPin = 4;

// LCD Setup
LiquidCrystal_I2C lcd(0x27, 16, 2); // Change 0x27 to 0x3F if needed

// Buttons
int buttonPin_1 = 53;
int buttonPin_2 = 51;

int buttonState_1 = 0;
int buttonState_2 = 0;

int buttonCondition_1 = 0;
int buttonCondition_2 = 0;

// Movement speeds (ms per step)
int fastSpeed = 10;
int mediumSpeed = 20;
int slowSpeed = 40;

// Motor speed
int speed = 255;

const int obstacle = 31; // cm
const int detection = 100; // cm

void setup() {
  // Button setup
  pinMode(buttonPin_1, INPUT_PULLUP);
  pinMode(buttonPin_2, INPUT_PULLUP);

  // Motor setup
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  // Relay pin
  pinMode(relayPin, OUTPUT);

  // PIR sensors
  pinMode(PIR_PIN_1, INPUT);
  pinMode(PIR_PIN_2, INPUT);

  // Servo setup
  servo.attach(22);
  servo.write(90);

  // DHT sensor setup
  dht.begin();
  
  Wire.begin();  

  // LCD setup
  lcd.init();  // ✅ Fixed from lcd.begin();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("System Ready");

  // Serial monitor
  Serial.begin(9600);
  delay(2000);
}

void loop() {
  buttonCondition_1 = digitalRead(buttonPin_1);
  buttonCondition_2 = digitalRead(buttonPin_2);

  if (buttonCondition_1 == 1) {
    buttonState_1++;
  }

  if (buttonCondition_2 == 1) {
    buttonState_2++;
  }

  if (buttonState_1 == 1) {
    buttonState_2 = 0;
    buttonCondition_2 = digitalRead(buttonPin_2);

    // Move forward
    analogWrite(ENA, speed);
    analogWrite(ENB, speed);

    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);

    Serial.println("Button Pressed");
  } 
  else if (buttonState_2 == 1) {
    buttonState_1 = 0;
    buttonCondition_1 = digitalRead(buttonPin_1);

    analogWrite(ENA, 0);
    analogWrite(ENB, 0);

    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, LOW);

    Serial.println("Standby");

  }

    int soilValue = analogRead(SOIL_MOISTURE_PIN);
    int moisturePercent = map(soilValue, 1023, 300, 0, 100);  // Adjust for your sensor

    // Read motion sensors
    int motionDetected1 = digitalRead(PIR_PIN_1);
    int motionDetected2 = digitalRead(PIR_PIN_2);

    float temp = dht.readTemperature();
    float humidity = dht.readHumidity();

    // Display values on Serial Monitor
    Serial.println("----- Sensor Readings -----");
    Serial.print("Temperature: "); Serial.print(temp); Serial.println(" °C");
    Serial.print("Humidity: "); Serial.print(humidity); Serial.println(" %");
    Serial.print("Soil Moisture: "); Serial.print(moisturePercent); Serial.println(" %");
    Serial.print("Motion Detected1: "); Serial.println(motionDetected1 ? "YES" : "NO");
    Serial.print("Motion Detected2: "); Serial.println(motionDetected2 ? "YES" : "NO");
    Serial.println("---------------------------\n");

    // Display on LCD
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("T:");
    lcd.print(temp);
    lcd.print("C H:");
    lcd.print(humidity);
    lcd.print("%");

    lcd.setCursor(0, 1);
    lcd.print("M:");
    lcd.print(moisturePercent);
    lcd.print("% ");
    lcd.print(motionDetected1 || motionDetected2 ? "Pest!" : "Safe");

    delay(2000);  // Wait before next reading
  
}



/*

   //measure();
  buttonState = digitalRead(buttonPin);
  if(buttonState == HIGH) {
    buttonCondition++;
  } 

  if(buttonCondition == 1) {
     buttonState = digitalRead(buttonPin);
    if(buttonState == HIGH) {
      buttonCondition++;
    } 
    // Move forward
      analogWrite(ENA, speed);
      analogWrite(ENB, speed);

      digitalWrite(IN1, HIGH);
      digitalWrite(IN2, LOW);
      digitalWrite(IN3, HIGH);
      digitalWrite(IN4, LOW);

      Serial.println("Button Pressed");

  } else if (buttonCondition == 2) {
      buttonCondition == 0;

      analogWrite(ENA, 0);
      analogWrite(ENB, 0);

      digitalWrite(IN1, LOW);
      digitalWrite(IN2, LOW);
      digitalWrite(IN3, LOW);
      digitalWrite(IN4, LOW);

      Serial.println("Standby");
  }
/*
  // Check for pest detection
  if (digitalRead(pestDetectionPin) == HIGH) {
    Serial.println("Pest detected! Activating pump.");
    stop();
    pump();
  }

  // Check for obstacles
  int distance = measure();
  if (distance < obstacle && distance > 0) {
    avoid();
  }

  delay(100); 
  */

  
