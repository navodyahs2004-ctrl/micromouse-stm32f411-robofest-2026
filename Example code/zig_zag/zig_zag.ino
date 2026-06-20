#include <Wire.h>
#include <math.h>

// ================= IMU PINS =================
#define I2C_SCL PB8
#define I2C_SDA PB9
#define MPU_ADDR 0x68

// ================= TB6612FNG MOTOR PINS =================
#define PWMA PA8
#define AIN1 PB12
#define AIN2 PB13

#define PWMB PA9
#define BIN1 PB14
#define BIN2 PB15

#define STBY PA10


// ================= SETTINGS =================
float gyroX_bias = 0.0;
float yawAngle = 0.0;

int TURN_PWM = 80;
float TARGET_ANGLE = 85.0;

int YAW_SIGN = 1;   // your working yaw direction

unsigned long MAX_TURN_TIME = 5000;   // safety stop after 5s

// ================= FORWARD SETTINGS =================
int FORWARD_LEFT_PWM  = 100;
int FORWARD_RIGHT_PWM = 101;

unsigned long FORWARD_TIME_MS = 1000;   // forward moving time
unsigned long DELAY_TIME_MS   = 500;    // delay between actions

// ================= MPU6050 FUNCTIONS =================
void writeMPU(byte reg, byte data) {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(reg);
  Wire.write(data);
  Wire.endTransmission();
}

int16_t read16(byte reg) {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(reg);
  Wire.endTransmission(false);
  Wire.requestFrom(MPU_ADDR, 2);

  int16_t value = (Wire.read() << 8) | Wire.read();
  return value;
}

float readGyroX_dps() {
  int16_t rawGyroX = read16(0x43);   // Gyro X register
  float gyroX_dps = (rawGyroX - gyroX_bias) / 131.0;

  return gyroX_dps * YAW_SIGN;
}

void calibrateGyroX() {
  Serial.println("Keep robot still. Calibrating gyro X...");

  long sum = 0;
  int samples = 1000;

  for (int i = 0; i < samples; i++) {
    sum += read16(0x43);
    delay(2);
  }

  gyroX_bias = (float)sum / samples;

  Serial.print("GyroX bias = ");
  Serial.println(gyroX_bias);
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
  pwm = -pwm;   // right motor direction fix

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

// ================= FORWARD FUNCTION =================
void moveForwardTime() {
  Serial.println("FORWARD start");

  unsigned long startTime = millis();

  while (millis() - startTime < FORWARD_TIME_MS) {
    motorLeft(FORWARD_LEFT_PWM);
    motorRight(FORWARD_RIGHT_PWM);
    delay(10);
  }

  stopMotors();
  Serial.println("FORWARD complete");
}

// ================= TURN FUNCTIONS =================
void turnLeft90() {
  yawAngle = 0.0;

  unsigned long lastTime = millis();
  unsigned long turnStart = millis();

  Serial.println("LEFT 90 turn start");

  while (fabs(yawAngle) < TARGET_ANGLE) {
    if (millis() - turnStart > MAX_TURN_TIME) {
      Serial.println("Safety timeout. Stop turn.");
      break;
    }

    unsigned long now = millis();
    float dt = (now - lastTime) / 1000.0;
    lastTime = now;

    float gyroX_dps = readGyroX_dps();

    if (fabs(gyroX_dps) < 0.3) {
      gyroX_dps = 0.0;
    }

    yawAngle += gyroX_dps * dt;

    motorLeft(-TURN_PWM);
    motorRight(TURN_PWM);

    delay(5);
  }

  stopMotors();
  Serial.println("LEFT turn complete");
}

void turnRight90() {
  yawAngle = 0.0;

  unsigned long lastTime = millis();
  unsigned long turnStart = millis();

  Serial.println("RIGHT 90 turn start");

  while (fabs(yawAngle) < TARGET_ANGLE) {
    if (millis() - turnStart > MAX_TURN_TIME) {
      Serial.println("Safety timeout. Stop turn.");
      break;
    }

    unsigned long now = millis();
    float dt = (now - lastTime) / 1000.0;
    lastTime = now;

    float gyroX_dps = readGyroX_dps();

    if (fabs(gyroX_dps) < 0.3) {
      gyroX_dps = 0.0;
    }

    yawAngle += gyroX_dps * dt;

    motorLeft(TURN_PWM);
    motorRight(-TURN_PWM);

    delay(5);
  }

  stopMotors();
  Serial.println("RIGHT turn complete");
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

  Wire.setSDA(I2C_SDA);
  Wire.setSCL(I2C_SCL);
  Wire.begin();

  writeMPU(0x6B, 0x00);  // wake MPU6050
  delay(100);

  writeMPU(0x1B, 0x00);  // gyro ±250 deg/s

  calibrateGyroX();

  Serial.println("Ready. Path test starting.");
  stopMotors();
  delay(3000);
}

// ================= LOOP =================
// Path:
// Forward
// Left
// Forward
// Right
// Forward
// Right
// Forward
// Left
// Repeat forever
void loop() {
  moveForwardTime();
  delay(DELAY_TIME_MS);

  turnLeft90();
  delay(DELAY_TIME_MS);

  moveForwardTime();
  delay(DELAY_TIME_MS);

  turnRight90();
  delay(DELAY_TIME_MS);

  moveForwardTime();
  delay(DELAY_TIME_MS);

  turnRight90();
  delay(DELAY_TIME_MS);

  moveForwardTime();
  delay(DELAY_TIME_MS);

  turnLeft90();
  delay(DELAY_TIME_MS);
}