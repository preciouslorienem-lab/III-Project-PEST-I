#include <Wire.h>        
#include <LiquidCrystal_I2C.h> 
#include <Servo.h>
#include <DHT.h>

// Motor control pins
#define ENA 5 
#define ENB 10 
#define IN1 6
#define IN2 7
#define IN3 8
#define IN4 9

// Sensors and components
#define Sensor A0 
#define SOIL_MOISTURE_PIN A3  
#define PIR_PIN_1 53 
#define PIR_PIN_2 51          
#define DHTPIN 52         
#define DHTTYPE DHT22     
#define RELAY_PIN 4 

// LCD Setup
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Servo motor
Servo servo;
DHT dht(DHTPIN, DHTTYPE);

// Buttons
int buttonPin_1 = 53;
int buttonPin_2 = 51;
int buttonState_1 = 0;
int buttonState_2 = 0;
int buttonCondition_1 = 0;
int buttonCondition_2 = 0;

// Motor settings
int speed = 255;
const int obstacle = 31;
const int detection = 100;

// Linear Regression Model
float coefficients[] = {0.00028257527971295004, 0.0011358733532341988, -5.317533870601923e-05, 0.20483981331099876}; //Run through python for results
float intercept = -0.04991865962508897;

void setup() {
    // Setup pins
    pinMode(buttonPin_1, INPUT_PULLUP);
    pinMode(buttonPin_2, INPUT_PULLUP);
    pinMode(ENA, OUTPUT);
    pinMode(ENB, OUTPUT);
    pinMode(IN1, OUTPUT);
    pinMode(IN2, OUTPUT);
    pinMode(IN3, OUTPUT);
    pinMode(IN4, OUTPUT);
    pinMode(RELAY_PIN, OUTPUT);
    pinMode(PIR_PIN_1, INPUT);
    pinMode(PIR_PIN_2, INPUT);
    
    // Initialize components
    servo.attach(22);
    servo.write(90);
    dht.begin();
    Wire.begin();
    lcd.init();
    lcd.backlight();
    
    // Serial Monitor
    Serial.begin(9600);
    Serial.println("System Ready. Enter sensor values in format: humidity temperature soil_moisture infrared_movement");
    delay(2000);
}

void loop() {
    // Button controls for movement
    buttonCondition_1 = digitalRead(buttonPin_1);
    buttonCondition_2 = digitalRead(buttonPin_2);

    if (buttonCondition_1 == 1) buttonState_1++;
    if (buttonCondition_2 == 1) buttonState_2++;

    if (buttonState_1 == 1) {
        buttonState_2 = 0;
        moveForward();
    } else if (buttonState_2 == 1) {
        buttonState_1 = 0;
        stopMotors();
    }

    // Read sensors
    float temp = dht.readTemperature();
    float humidity = dht.readHumidity();
    int soilValue = analogRead(SOIL_MOISTURE_PIN);
    float moisturePercent = map(soilValue, 1023, 300, 0, 100);
    int motion1 = digitalRead(PIR_PIN_1);
    int motion2 = digitalRead(PIR_PIN_2);
    int infrared_movement = motion1 || motion2;

    // Compute pest prediction using regression model
    float prediction = intercept + 
                        (coefficients[0] * humidity) +
                        (coefficients[1] * temp) +
                        (coefficients[2] * moisturePercent) +
                        (coefficients[3] * infrared_movement);
    
    int pest_detected = (prediction >= 0.5) ? 1 : 0;

    // Display results on Serial Monitor
    Serial.println("----- Sensor Readings -----");
    Serial.print("Temperature: "); Serial.print(temp); Serial.println(" °C");
    Serial.print("Humidity: "); Serial.print(humidity); Serial.println(" %");
    Serial.print("Soil Moisture: "); Serial.print(moisturePercent); Serial.println(" %");
    Serial.print("Motion Detected: "); Serial.println(infrared_movement ? "YES" : "NO");
    Serial.print("Pest Detection Prediction: "); Serial.println(prediction);
    Serial.print("Pests Detected: "); Serial.println(pest_detected);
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
    lcd.print(infrared_movement ? "Pest!" : "Safe");

    // Activate pump if pest detected
    if (pest_detected) {
        activatePump();
    }

    delay(2000);
}

// Move forward
void moveForward() {
    analogWrite(ENA, speed);
    analogWrite(ENB, speed);
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
    Serial.println("Moving Forward");
}

// Stop motors
void stopMotors() {
    analogWrite(ENA, 0);
    analogWrite(ENB, 0);
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, LOW);
    Serial.println("Stopped");
}

// Activate pump
void activatePump() {
    Serial.println("Pest detected! Activating pump.");
    digitalWrite(RELAY_PIN, HIGH);  // Turn ON pump
    delay(5000); // Run for 5 seconds
    digitalWrite(RELAY_PIN, LOW);   // Turn OFF pump
}
