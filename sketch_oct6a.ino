#include <Stepper.h>

// Stepper motor configuration
const int STEPS_PER_REV = 2048;  
const int PIN1 = 8;
const int PIN2 = 9;
const int PIN3 = 10;
const int PIN4 = 11;

// Create Stepper object
Stepper stepMotor(STEPS_PER_REV, PIN1, PIN3, PIN2, PIN4);

String userCommand = "";

void setup() {
  Serial.begin(9600);
  stepMotor.setSpeed(15);
  Serial.println("Stepper Motor Initialized");
  Serial.println("Enter command in format: rotate <angle>");
}

void loop() {
  if (!Serial.available()) return;

  userCommand = Serial.readStringUntil('\n');
  userCommand.trim();

  if (!userCommand.startsWith("rotate")) {
    Serial.println("Invalid command. Try: rotate <angle>");
    return;
  }

  int spacePos = userCommand.indexOf(' ');
  if (spacePos < 0) {
    Serial.println("Error: command must include an angle.");
    return;
  }

  String valuePart = userCommand.substring(spacePos + 1);
  float degrees = valuePart.toFloat();

  // Convert degrees to motor steps
  long totalSteps = (long)((degrees / 360.0) * STEPS_PER_REV);

  Serial.print("Rotating ");
  Serial.print(degrees);
  Serial.println(" degrees...");

  stepMotor.step(totalSteps);

  Serial.println("Rotation complete.");
}
