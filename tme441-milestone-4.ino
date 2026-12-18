/* TME 441
*  Milestone 4
*
*  This template includes example code to test your stepper and servo motors.
*  Once you are done testing, you should create your own Arduino sketch and
*  import the rest of your reusable code (motor_control.h and other *.ino files).
*
*  @author Matthew Ford
*  @version 2026
*/
#include <Stepper.h>
#include <Servo.h>
#include <Encoder.h>
#include "motor_control.h"
#include "HUSKYLENS.h"


HUSKYLENS cam;

// Global variables for the stepper motor homing function (see below)
volatile bool swPressed = false;  // Flag to indicate if the limit switch is pressed

// Initialize stepper motor with 2048 steps per revolution
// Replace In1, In2, In3, In4 with the pin numbers connected to the stepper motor driver
Stepper stm(2048, 30, 34, 32, 36);

// Initialize servo motor
Servo svm;

//Array of ignored tags
int ignoredTags[4] = { 13, 13, 13, 13 };
int ignoredTagArrayPos = 0;

long initialTime = millis();

int main() {
  init();
  Serial.begin(9600);
  Serial3.begin(9600);  // HuskyLens
  delay(3000);
  cam.begin(Serial3);

  // Set the HuskyLens to tag recognition mode
  cam.writeAlgorithm(ALGORITHM_TAG_RECOGNITION);
  delay(2000);

  initMotors();  // Configure motor pins for output

  // Initialize communication interfaces
  Serial.begin(115200);  // USB serial for debugging
  HUSKYLENSResult result;


  /* Initialize the servo motor
  Replace PIN with the pin number connected to the servo motor control signal.
  The second and third parameters specify the minimum and maximum pulse widths
  corresponding to 0 and 180 degrees. If your servo motor does not turn far
  enough, try adjusting these values.
   */
  svm.attach(42, 500, 2500);
  svm.write(85);  //raise arm
  // for (int i = 0; i < 10; i++) {  //raise arm slower
  //   svm.write((180 - (i * 10)));
  //   delay(100);
  // }
  delay(500);

  while (true) {
    if (millis() - initialTime < 45000) {  //Will not search more than 45sec
      if (cam.request() && cam.available()) {
        result = cam.read();  // Check next available block
        // Serial.println(result.ID);
        if ((result.ID >= 1) && (result.ID <= 12) && shouldNotIgnore(result.ID)) {
          // Serial.println("tag valid");
          float heading = -(160 - result.xCenter) * 0.186;  //deg
          // Serial.println(heading);
          rotateCCW(heading);
          // Serial.println("rotated");
          driveAndPickUpTag();
          // Serial.println("done drive");
          driveAndDropTag();
          delay(200);
          ignoredTags[ignoredTagArrayPos] = result.ID;
          ignoredTagArrayPos++;
          // Serial.println("tag ignored");
          delay(200);
          initialTime = millis();
        } else {
          rotateCCW(-20);
          delay(800);
        }
      } else {
        rotateCCW(-20);
        delay(800);
      }
    } else {
      returnToOrigin();
      break;
    }
  }
}

/*******************************************************************************
 * Testing functions
 *******************************************************************************/

// Test the stepper motor by rotating it 1 revolution clockwise and counterclockwise
// void testStepperMotor() {
//   stm.setSpeed(10);  // Set speed to 10 RPM
//   while (true) {
//     stm.step(2048);   // Rotate 1 revolution clockwise
//     delay(1000);      // Wait for 1 second
//     stm.step(-2048);  // Rotate 1 revolution counterclockwise
//     delay(1000);      // Wait for 1 second
//   }
// }

// // Test the servo motor by moving it between 0 and 180 degrees
// void testServoMotor() {
//   while (true) {
//     svm.write(0);    // Move servo to 0 degrees
//     delay(1000);     // Wait for servo to finish moving
//     svm.write(180);  // Move servo to 180 degrees
//     delay(1000);
//   }
// }

// // Get range to target with ultrasonic sensor and print to serial monitor
// void testRangeSensor() {
//   while (true) {
//     int range = rangeToTarget();
//     Serial.print("Range to target: ");
//     Serial.print(range);
//     Serial.println(" cm");
//     delay(1000);
//   }
// }

/*******************************************************************************
 * Helper functions
 *******************************************************************************/
//Drive to block and pick it up
//No specified inputs or outputs
void driveAndPickUpTag() {
  int stopDistance = 13;  //cm
  int range = rangeToTarget();
  // Serial.println("got range");
  // Serial.println(range);
  delay(1000);
  driveDistance((range - stopDistance));  //drive to block
  // Serial.println("drive done");
  delay(1000);
  svm.write(180);  //lower arm
  // for (int i = 0; i < 10; i++) {  //lower arm slowly
  //   svm.write((80 + (i * 10)));
  //   delay(100);
  // }
  delay(1000);
  stm.setSpeed(15);
  stm.step(700);  //close arm
  delay(1000);
  svm.write(80);  //raise arm
  // for (int i = 0; i < 10; i++) {  //raise arm slower
  //   svm.write((180 - (i * 10)));
  //   delay(100);
  // }
  delay(500);
}

//Drive to boundary for boxes and place block
//No specified inputs or outputs
void driveAndDropTag() {
  float rotationToFaceBoundary = -((atan2((-robot_pose.y), (75 - robot_pose.x)) - robot_pose.theta));
  rotateCCW((atan2(sin(rotationToFaceBoundary), cos(rotationToFaceBoundary))) * RAD_TO_DEG);  //Face boundary
  driveDistance(sqrt(sq(70 - robot_pose.x) + sq(robot_pose.y)));
  svm.write(180);  //lower arm
  // for (int i = 0; i < 10; i++) {  //lower arm slowly
  //   svm.write((80 + (i * 10)));
  //   delay(100);
  // }
  stm.setSpeed(15);
  stm.step(-683);  //open arm
  svm.write(80);   //raise arm
  // for (int i = 0; i < 10; i++) {  //raise arm slower
  //   svm.write((180 - (i * 10)));
  //   delay(100);
  // }
  driveDistance(-20);
}

//Check if tag is in list of ignored tags
//Input: April tag ID
//Output: boolean, True if tag is not on the list of tags to ignore
//                 False if tag is on the list of tags to ignore
bool shouldNotIgnore(int tagID) {
  for (int i = 0; i < 4; i++) {
    if (ignoredTags[i] == tagID) {
      return false;
    }
  }
  return true;
}

//Find distance and heading to origin and go there
//No specified inputs or outputs
void returnToOrigin() {
  delay(500);
  float rotationToOrigin = -((atan2((-robot_pose.y), (-robot_pose.x)) - robot_pose.theta));
  delay(100);
  rotateCCW((atan2(sin(rotationToOrigin), cos(rotationToOrigin))) * RAD_TO_DEG);  //Face rotation
  delay(100);
  float distanceToOrigin = sqrt(sq(robot_pose.x) + sq(robot_pose.y));
  delay(100);
  driveDistance(distanceToOrigin);
  delay(100);
  // Serial.println(robot_pose.theta);
  rotateCCW((robot_pose.theta - 180));
}

/**
 * Home a stepper motor by rotating until the limit switch is triggered,
 * then backing off slightly to release the switch and establish a known start position.
 * 
//  * @param s1 The stepper motor object to home
//  * @param SWITCH_PIN The pin number connected to the limit switch
 */
// void findStepperHome(Stepper s1, int SWITCH_PIN) {

//   s1.setSpeed(10);  // Set speed to 10 RPM

//   // Initialize the limit switch
//   pinMode(SWITCH_PIN, INPUT_PULLUP);
//   attachInterrupt(digitalPinToInterrupt(SWITCH_PIN), toggleSwitch, FALLING);

//   while (!swPressed) {
//     s1.step(5);  // Rotate by a small increment
//   }

//   s1.step(-10);  // Reverse a small amount to unpress the switch

//   // Detach the interrupt to prevent further triggering
//   detachInterrupt(digitalPinToInterrupt(SWITCH_PIN));
// }

// // Interrupt to toggle limit switch
// void toggleSwitch() {
//   swPressed = true;
// }

/**
 * Measure range to target with ultrasonic sensor
 * @return Range to target in centimeters
 */
int rangeToTarget() {
  const int TRIG = 22;  // Pin connected to the ultrasonic sensor TRIG
  const int ECHO = 23;  // Pin connected to the ultrasonic sensor ECHO

  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  // Send trigger pulse
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(15);
  digitalWrite(TRIG, LOW);

  // Measure echo pulse
  long dt = pulseIn(ECHO, HIGH);

  return dt / 58;  // Estimate range to target
}
