void driveDistance(int distance_cm) {
  resetPID();
  int direction = (distance_cm < 0) ? -1 : 1;

  unsigned long countsNeeded = abs(distance_cm) * 65;
  long InitialLeftCount = enc_l.read();  //Check count for left wheel

  unsigned long startTime = millis();

  while (abs(InitialLeftCount - enc_l.read()) <= countsNeeded) {
    long countsTraveled = abs(InitialLeftCount - enc_l.read());
    long countsRemaining = countsNeeded - countsTraveled;

    // Acceleration: 0 to 1500 over 1500 ms
    int accelerationSpeed = min(1500, (int)(millis() - startTime));

    int decelerationSpeed = 1500;
    int minDecelerationSpeed = 500;

    // Deceleration: slow down over the last 10% of movement
    if (countsRemaining < countsNeeded / 10) {
      decelerationSpeed = max(minDecelerationSpeed, 1500 * countsRemaining / (countsNeeded / 10));
    }

    // Use the lower speed
    int targetSpeed = min(accelerationSpeed, decelerationSpeed);

    updatePID(direction * targetSpeed, direction * targetSpeed, false);
  }

  updatePID(0, 0, false);
  motorHalt(LMOTOR);
  motorHalt(RMOTOR);
}

void rotateCCW(int angle_deg) {
  resetPID();
  int direction = (angle_deg < 0) ? -1 : 1;

  long countsNeeded = (3510L * abs(angle_deg)) / 360;
  long decelerationCounts = countsNeeded / 5;
  long InitialLeftCount = enc_l.read();

  long startTime = millis();

  int maxSpeed = 600;
  int minSpeed = 300;

  while (abs(InitialLeftCount - enc_l.read()) <= countsNeeded) {
    long countsTraveled = abs(InitialLeftCount - enc_l.read());
    long countsRemaining = countsNeeded - countsTraveled;

    // Acceleration
    unsigned long timeElapsed = millis() - startTime;

    int accelerationSpeed = (timeElapsed < 1000) ? maxSpeed * timeElapsed / 1000 : maxSpeed;

    // Deceleration
    int decelerationSpeed = maxSpeed;

    if (countsRemaining < decelerationCounts) {
      decelerationSpeed = max(minSpeed, maxSpeed * countsRemaining / decelerationCounts);
    }

    // Select the lower speed
    int targetSpeed = min(accelerationSpeed, decelerationSpeed);

    // Rotate motors in opposite directions
    updatePID(direction * targetSpeed, direction * -targetSpeed, false);
  }
  updatePID(0, 0, false);
  motorHalt(LMOTOR);
  motorHalt(RMOTOR);
}