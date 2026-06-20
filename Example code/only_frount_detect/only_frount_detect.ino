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

// ================= IR SENSOR PINS =================
#define IR_LEFT_DIAGONAL   PA4
#define IR_FRONT_LEFT      PB0
#define IR_FRONT_RIGHT     PB1
#define IR_RIGHT_DIAGONAL  PA5

// ================= GYRO TURN SETTINGS =================
float gyroX_bias = 0.0;
float yawAngle = 0.0;

int TURN_PWM = 80;
float TARGET_ANGLE = 85.0;     // your working value: gives about real 90 degrees
int YAW_SIGN = 1;

unsigned long MAX_TURN_TIME = 5000;

// ================= FORWARD SETTINGS =================
int FORWARD_LEFT_PWM  = 101;
int FORWARD_RIGHT_PWM = 100;

float STOP_FRONT_DISTANCE_CM = 7;   // turn when front wall is around 5.4cm to 6cm
unsigned long DELAY_TIME_MS = 500;

// ================= IR CALIBRATION TABLE =================
// This table is from your FRONT LEFT DIRECT sensor PB0.
// Used for front-left and front-right for now.

const int RAW_TABLE_SIZE = 27;

float cmTable[RAW_TABLE_SIZE] = {
  1,  2,  3,  4,  5,  6,  7,  8,  9,
  10, 11, 12, 13, 14, 15, 16, 17, 18,
  19, 20, 21, 22, 23, 24, 25, 26, 27
};

int rawTable[RAW_TABLE_SIZE] = {
  3055, 2770, 2080, 1633, 1376, 1161, 1014, 893, 797,
  700,  620,  540,  478,  405,  354,  304,  255, 230,
  181,  132,  107,  69,   57,   45,   35,   33,  30
};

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
  int16_t rawGyroX = read16(0x43);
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

// ================= IR FUNCTIONS =================
int readIRAverage(int pin) {
  long sum = 0;
  int minVal = 4095;
  int maxVal = 0;

  for (int i = 0; i < 5; i++) {
    analogRead(pin);
    delayMicroseconds(300);
  }

  for (int i = 0; i < 50; i++) {
    int v = analogRead(pin);
    sum += v;

    if (v < minVal) minVal = v;
    if (v > maxVal) maxVal = v;

    delayMicroseconds(400);
  }

  sum = sum - minVal - maxVal;
  return sum / 48;
}

float rawToDistanceCM(int raw) {
  if (raw >= rawTable[0]) {
    return cmTable[0];
  }

  if (raw <= rawTable[RAW_TABLE_SIZE - 1]) {
    return cmTable[RAW_TABLE_SIZE - 1];
  }

  for (int i = 0; i < RAW_TABLE_SIZE - 1; i++) {
    int raw1 = rawTable[i];
    int raw2 = rawTable[i + 1];

    float cm1 = cmTable[i];
    float cm2 = cmTable[i + 1];

    if (raw <= raw1 && raw >= raw2) {
      return cm1 + (raw - raw1) * (cm2 - cm1) / (float)(raw2 - raw1);
    }
  }

  return 27.0;
}

float getDistanceCM(int pin) {
  int raw = readIRAverage(pin);
  return rawToDistanceCM(raw);
}

// ================= GO FORWARD UNTIL FRONT WALL =================
void moveForwardUntilFrontWall() {
  Serial.println("FORWARD until wall");

  int detectCount = 0;
  unsigned long lastPrint = 0;

  while (true) {
    float frontLeft = getDistanceCM(IR_FRONT_LEFT);
    float frontRight = getDistanceCM(IR_FRONT_RIGHT);

    float frontDistance = min(frontLeft, frontRight);

    if (millis() - lastPrint > 250) {
      Serial.print("FL = ");
      Serial.print(frontLeft, 1);
      Serial.print(" cm   FR = ");
      Serial.print(frontRight, 1);
      Serial.print(" cm   Used = ");
      Serial.print(frontDistance, 1);
      Serial.println(" cm");
      lastPrint = millis();
    }

    if (frontDistance <= STOP_FRONT_DISTANCE_CM) {
      detectCount++;
    }
    else {
      detectCount = 0;
    }

    if (detectCount >= 3) {
      break;
    }

    motorLeft(FORWARD_LEFT_PWM);
    motorRight(FORWARD_RIGHT_PWM);
  }

  stopMotors();
  Serial.println("FRONT WALL DETECTED. STOP.");
}

// ================= TURN RIGHT 90 =================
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

  pinMode(IR_LEFT_DIAGONAL, INPUT_ANALOG);
  pinMode(IR_FRONT_LEFT, INPUT_ANALOG);
  pinMode(IR_FRONT_RIGHT, INPUT_ANALOG);
  pinMode(IR_RIGHT_DIAGONAL, INPUT_ANALOG);

  analogReadResolution(12);

  Wire.setSDA(I2C_SDA);
  Wire.setSCL(I2C_SCL);
  Wire.begin();

  writeMPU(0x6B, 0x00);
  delay(100);

  writeMPU(0x1B, 0x00);

  calibrateGyroX();

  Serial.println("Ready. Wall detect right-turn loop starting.");
  stopMotors();
  delay(3000);
}

// ================= LOOP =================
void loop() {
  moveForwardUntilFrontWall();

  delay(300);

  turnRight90();

  delay(DELAY_TIME_MS);
}