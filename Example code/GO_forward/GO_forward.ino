// ================= TB6612FNG MOTOR PINS =================
#define PWMA PA8
#define AIN1 PB12
#define AIN2 PB13

#define PWMB PA9
#define BIN1 PB14
#define BIN2 PB15

#define STBY PA10

// ================= SPEED SETTINGS =================
int LEFT_PWM  = 200;
int RIGHT_PWM = 205;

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
  pwm = -pwm;   // right motor direction fix for your robot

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
}

// ================= SETUP =================
void setup() {
  pinMode(PWMA, OUTPUT);
  pinMode(AIN1, OUTPUT);
  pinMode(AIN2, OUTPUT);

  pinMode(PWMB, OUTPUT);
  pinMode(BIN1, OUTPUT);
  pinMode(BIN2, OUTPUT);

  pinMode(STBY, OUTPUT);
  digitalWrite(STBY, HIGH);

  stopMotors();

  delay(3000);   // wait 3 seconds before moving
}

// ================= LOOP =================
void loop() {
  motorLeft(LEFT_PWM);
  motorRight(RIGHT_PWM);
}