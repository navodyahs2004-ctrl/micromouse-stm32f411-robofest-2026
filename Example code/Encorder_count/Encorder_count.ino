// ================= MOTOR PINS =================
#define PWMA PA8
#define AIN1 PB12
#define AIN2 PB13

#define PWMB PA9
#define BIN1 PB14
#define BIN2 PB15

#define STBY PA10

// ================= ENCODER PINS =================
#define LEFT_ENC_A   PB6
#define LEFT_ENC_B   PB7

#define RIGHT_ENC_A  PA0
#define RIGHT_ENC_B  PA1

// ================= SETTINGS =================
volatile long leftCount = 0;
volatile long rightCount = 0;

// Start guess for 54 cm
// Later we correct this value after measuring real distance
long TARGET_COUNT = 3000000000;

int LEFT_PWM  = 79.5;
int RIGHT_PWM = 80;

// ================= ENCODER INTERRUPTS =================
void leftEncoderISR() {
  if (digitalRead(LEFT_ENC_A) == digitalRead(LEFT_ENC_B)) {
    leftCount++;
  } else {
    leftCount--;
  }
}

void rightEncoderISR() {
  if (digitalRead(RIGHT_ENC_A) == digitalRead(RIGHT_ENC_B)) {
    rightCount++;
  } else {
    rightCount--;
  }
}

// ================= MOTOR FUNCTIONS =================
void motorLeft(int pwm) {
  pwm = constrain(pwm, -255, 255);

  if (pwm > 0) {
    digitalWrite(AIN1, HIGH);
    digitalWrite(AIN2, LOW);
    analogWrite(PWMA, pwm);
  }
  else if (pwm < 0) {
    digitalWrite(AIN1, LOW);
    digitalWrite(AIN2, HIGH);
    analogWrite(PWMA, -pwm);
  }
  else {
    analogWrite(PWMA, 0);
  }
}

void motorRight(int pwm) {
  pwm = -pwm;   // keep this because your right motor direction needed fixing

  pwm = constrain(pwm, -255, 255);

  if (pwm > 0) {
    digitalWrite(BIN1, HIGH);
    digitalWrite(BIN2, LOW);
    analogWrite(PWMB, pwm);
  }
  else if (pwm < 0) {
    digitalWrite(BIN1, LOW);
    digitalWrite(BIN2, HIGH);
    analogWrite(PWMB, -pwm);
  }
  else {
    analogWrite(PWMB, 0);
  }
}

void stopMotors() {
  analogWrite(PWMA, 0);
  analogWrite(PWMB, 0);
  motorLeft(0);
  motorRight(0);
}

// ================= SETUP =================
void setup() {
  Serial.begin(115200);
  delay(2000);

  pinMode(PWMA, OUTPUT);
  pinMode(AIN1, OUTPUT);
  pinMode(AIN2, OUTPUT);

  pinMode(PWMB, OUTPUT);
  pinMode(BIN1, OUTPUT);
  pinMode(BIN2, OUTPUT);

  pinMode(STBY, OUTPUT);
  digitalWrite(STBY, HIGH);

  pinMode(LEFT_ENC_A, INPUT_PULLUP);
  pinMode(LEFT_ENC_B, INPUT_PULLUP);
  pinMode(RIGHT_ENC_A, INPUT_PULLUP);
  pinMode(RIGHT_ENC_B, INPUT_PULLUP);

  attachInterrupt(digitalPinToInterrupt(LEFT_ENC_A), leftEncoderISR, CHANGE);
  attachInterrupt(digitalPinToInterrupt(RIGHT_ENC_A), rightEncoderISR, CHANGE);

  leftCount = 0;
  rightCount = 0;

  Serial.println("54 cm forward encoder test");
  Serial.println("Robot will start in 3 seconds...");
  delay(3000);
}

// ================= LOOP =================
void loop() {
  leftCount = 0;
  rightCount = 0;

  Serial.println("Moving forward...");

  while (true) {
    long L = abs(leftCount);
    long R = abs(rightCount);
    long avg = (L + R) / 2;

    // Equal PWM to both motors
    // This helps you see whether motors are same speed or different
    motorLeft(LEFT_PWM);
    motorRight(RIGHT_PWM);

    Serial.print("L = ");
    Serial.print(L);
    Serial.print(" | R = ");
    Serial.print(R);
    Serial.print(" | AVG = ");
    Serial.println(avg);

    if (avg >= TARGET_COUNT) {
      break;
    }

    delay(20);
  }

  stopMotors();

  Serial.println("Stopped.");
  Serial.print("Final Left count = ");
  Serial.println(abs(leftCount));
  Serial.print("Final Right count = ");
  Serial.println(abs(rightCount));
  Serial.print("Final Average count = ");
  Serial.println((abs(leftCount) + abs(rightCount)) / 2);

  while (1) {
    stopMotors();
  }
}