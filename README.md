AB TEAM 7


**MEMBERS:**

1.) Sonu Khunt

2.) Damien Bradley

3.) Robert Pellegrino

4.) Simon Huynh


**FUNCTIONS USED:**

**rangeToTag:** Uses the sonar sensor to find the distance to an object through sound waves. One pin sends out a sound wave and another listens for it. The time it takes for the sound to come back is then converted to a distance using the speed of sound.

**driveAndPickUpTag:** First, the rangeToTag function is used to get the distance to an object (block hopefully). The robot then drives to the block and stops within a specified distance. Then, the servo and stepper motor are actuated as needed to drop the arms, grab the box and raise the arms.

**driveAndDropTag:** The goal of the robot is to get to point (75,0). Using the current x and y position, the angle needed to face the point is determined. The current heading is subtracted from that angle to find how much the robot actually needs to rotate to face the point. Using the current x and y location from point (75,0), the distance is also found using the Pythagorean theorem. Then it drives the required distance and the servo and stepper motors are actuated as needed to drop, open, and raise the arms.

**shouldNotIgnore:** This function is used to check if the current ID of the tag that the camera is facing is not in the list of tags that should be ignored. Tags are moved to the list once they have been dropped within the boundary. It returns true if the tag should NOT be ignored and returns false if the tag SHOULD be ignored. 

**returnToOrigin:** Using the current x and y position, the angle needed to face the origin is determined. The current heading is subtracted from that angle to find how much the robot actually needs to rotate to face the origin. Using the current x and y location, the distance is found using the Pythagorean theorem. Then it drives the required distance to point (0,0) and rotates the necessary amount to face back to angle 0. Delays have been put in there to give the Arduino time to process, as we have noticed it was randomly not returning to the origin without them.


**CODE LOGIC WALKTHROUGH:**

**Initialize:** A global array of tags to be ignored is initialized with all positions having 13. Since the tags go only to 12, none will be on there. (0 cannot be used as the camera reads 0 if it sees a tag it does not recognize or none at all) A global integer is also initialized with 0, representing the position in the array we are currently at. The last global variable is an initial start time used to check how long the robot has been searching for a tag. Various lines of code then initialize the HUSKYLens and set up communication with Arduino as well as initialize the motors. (The delays are important! The HUSKYLens needs some time to get started or it will ignore a tag if it sees it too soon.) Then the servo motor is initialized and actuated to move the arms up and out of the way of the camera and sonar sensor.

**While loop:** The while loop continuously runs until broken out of. The first if statement makes sure the robot has not been searching for more than 45 seconds. If it has not found anything within that time, it assumes the area is clean and goes to the else statement, which returns it back to the origin and breaks out of the while loop, completing the run. If it hasn't been more than 45 seconds, it goes to the next if statement where it checks if the camera is working AND if it sees an AprilTag. If it does not, it will go to the else statement, which makes it rotate 20 degrees. It then circles back because of the while loop and continuously rotates looking for a tag until a) it has been more than 45 seconds, or b) it finds a tag. The next if statement checks if the tag is between 1 and 12 (redundant since it ONLY knows tags 1 through 12) AND checks if it is on the list of tags to ignore. If it is on the list, it will move to the else statement, where it rotates 20 degrees. Like the previous if statement, it will continuously loop through the if statements until a) it has been more than 45 seconds, or b) it finds a tag NOT on the ignore list. (Both if statements will also stop if the camera stops working) If it finds a tag it should not ignore, it rotates to face it using the current pixel location of the AprilTag center. It then drives and picks up the tag using the driveAndPickUpTag function. Then it drops the tag in the designated area using the driveAndDropTag function. Then it moves the tag ID into the array of tags to ignore in the future and increments the array position by one for the next tag. Finally, a new initial time is set to reset the search time back to 0. Once all blocks have been found (AKA the robot has searched for 45 seconds), it will return back to the origin using the returnToOrigin function.
