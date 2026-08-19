#include <Servo.h>

// Pin definitions
#define SERVO1_PIN 9
#define SERVO2_PIN 10
#define LED1_PIN 2
#define LED2_PIN 3

// Create servo objects
Servo servo1;
Servo servo2;

// Current angles
int currentAngle1 = 90;
int currentAngle2 = 90;

// LED states
bool led1State = false;
bool led2State = false;

void setup() {
  // Initialize serial communication
  Serial.begin(9600);
  
  // Attach servos
  servo1.attach(SERVO1_PIN);
  servo2.attach(SERVO2_PIN);
  
  // Set initial positions
  servo1.write(currentAngle1);
  servo2.write(currentAngle2);
  
  // Initialize LED pins
  pinMode(LED1_PIN, OUTPUT);
  pinMode(LED2_PIN, OUTPUT);
  
  // Turn off LEDs initially
  digitalWrite(LED1_PIN, LOW);
  digitalWrite(LED2_PIN, LOW);
  
  // Send ready message
  Serial.println("Arduino ready!");
  Serial.println("Format: servo,angle (e.g., 1,90)");
}

void loop() {
  // Check if data is available
  if (Serial.available() > 0) {
    String command = Serial.readStringUntil('\n');
    command.trim();
    
    // Parse command
    if (command.length() > 0) {
      processCommand(command);
    }
  }
  
  // Small delay to prevent excessive CPU usage
  delay(10);
}

void processCommand(String command) {
  // Expected format: "servo,angle"
  int commaIndex = command.indexOf(',');
  
  if (commaIndex != -1) {
    String servoStr = command.substring(0, commaIndex);
    String angleStr = command.substring(commaIndex + 1);
    
    int servo = servoStr.toInt();
    int angle = angleStr.toInt();
    
    // Validate angle
    if (angle < 0) angle = 0;
    if (angle > 180) angle = 180;
    
    // Process based on servo number
    if (servo == 1) {
      currentAngle1 = angle;
      servo1.write(angle);
      
      // Control LED
      if (angle > 0) {
        digitalWrite(LED1_PIN, HIGH);
        led1State = true;
      } else {
        digitalWrite(LED1_PIN, LOW);
        led1State = false;
      }
      
      // Send feedback
      Serial.print("Servo 1 set to: ");
      Serial.print(angle);
      Serial.print("° LED: ");
      Serial.println(led1State ? "ON" : "OFF");
      
    } else if (servo == 2) {
      currentAngle2 = angle;
      servo2.write(angle);
      
      // Control LED
      if (angle > 0) {
        digitalWrite(LED2_PIN, HIGH);
        led2State = true;
      } else {
        digitalWrite(LED2_PIN, LOW);
        led2State = false;
      }
      
      // Send feedback
      Serial.print("Servo 2 set to: ");
      Serial.print(angle);
      Serial.print("° LED: ");
      Serial.println(led2State ? "ON" : "OFF");
      
    } else {
      Serial.println("Invalid servo number. Use 1 or 2.");
    }
  } else {
    Serial.println("Invalid command format. Use: servo,angle");
  }
}