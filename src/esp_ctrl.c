#define ENABLE_PIN 4


// ==========================================
// HC-SR04
// ==========================================

#define TRIG_PIN 5
#define ECHO_PIN 18


// ==========================================
// L293D
// ==========================================

// Left-side motors
#define ENA 25
#define IN1 26
#define IN2 27

// Right-side motors
#define ENB 33
#define IN3 14
#define IN4 12


// ==========================================
// SETTINGS
// ==========================================

int motorSpeed = 180;
int obstacleDistance = 25;


// ==========================================
// SETUP
// ==========================================

void setup() {

  Serial.begin(115200);

  // Enable input
  pinMode(ENABLE_PIN, INPUT);

  // Ultrasonic
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  // L293D
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  stopMotors();

  Serial.println("Robot Ready");
}


// ==========================================
// ULTRASONIC DISTANCE
// ==========================================

float getDistance() {

  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000);

  if (duration == 0) {
    return 999;
  }

  float distance = duration * 0.0343 / 2;

  return distance;
}


// ==========================================
// FORWARD
// ==========================================

void forward() {

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  analogWrite(ENA, motorSpeed);
  analogWrite(ENB, motorSpeed);
}


// ==========================================
// BACKWARD
// ==========================================

void backward() {

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);

  analogWrite(ENA, motorSpeed);
  analogWrite(ENB, motorSpeed);
}


// ==========================================
// TURN RIGHT
// ==========================================

void turnRight() {

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);

  analogWrite(ENA, motorSpeed);
  analogWrite(ENB, motorSpeed);
}


// ==========================================
// TURN LEFT
// ==========================================

void turnLeft() {

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  analogWrite(ENA, motorSpeed);
  analogWrite(ENB, motorSpeed);
}


// ==========================================
// STOP
// ==========================================

void stopMotors() {

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);

  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
}


// ==========================================
// MAIN LOOP
// ==========================================

void loop() {

  // ----------------------------------------
  // CHECK ENABLE
  // ----------------------------------------

  if (digitalRead(ENABLE_PIN) == LOW) {

    stopMotors();

    delay(100);

    return;
  }


  // ----------------------------------------
  // ROBOT ENABLED
  // ----------------------------------------

  float distance = getDistance();

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");


  // ----------------------------------------
  // NO OBSTACLE
  // ----------------------------------------

  if (distance > obstacleDistance) {

    forward();

  }


  // ----------------------------------------
  // OBSTACLE DETECTED
  // ----------------------------------------

  else {

    Serial.println("Obstacle detected!");

    stopMotors();
    delay(300);

    backward();
    delay(400);

    turnRight();
    delay(600);

    stopMotors();
    delay(200);
  }

  delay(50);
}
