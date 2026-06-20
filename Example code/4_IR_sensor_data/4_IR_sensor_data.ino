// ================= ALL 4 IR SENSOR DISTANCE DISPLAY =================
// Shows distance of all 4 sensors clearly.
// No raw value printing.

// ================= IR SENSOR PINS =================
#define IR_LEFT_DIAGONAL   PA4
#define IR_FRONT_LEFT      PB0
#define IR_FRONT_RIGHT     PB1
#define IR_RIGHT_DIAGONAL  PA5

// ================= CALIBRATION TABLE =================
// This table is from your FRONT LEFT DIRECT sensor PB0.
// cmTable = real distance in cm
// rawTable = measured raw value at that distance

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

// ================= READ AVERAGE RAW =================
int readIRAverage(int pin) {
  long sum = 0;
  int minVal = 4095;
  int maxVal = 0;

  for (int i = 0; i < 10; i++) {
    analogRead(pin);
    delayMicroseconds(300);
  }

  for (int i = 0; i < 120; i++) {
    int v = analogRead(pin);
    sum += v;

    if (v < minVal) minVal = v;
    if (v > maxVal) maxVal = v;

    delayMicroseconds(500);
  }

  sum = sum - minVal - maxVal;
  return sum / 118;
}

// ================= RAW TO DISTANCE =================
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

// ================= GET SENSOR DISTANCE =================
float getDistanceCM(int pin) {
  int raw = readIRAverage(pin);
  return rawToDistanceCM(raw);
}

// ================= SETUP =================
void setup() {
  Serial.begin(115200);
  delay(3000);

  analogReadResolution(12);

  pinMode(IR_LEFT_DIAGONAL, INPUT_ANALOG);
  pinMode(IR_FRONT_LEFT, INPUT_ANALOG);
  pinMode(IR_FRONT_RIGHT, INPUT_ANALOG);
  pinMode(IR_RIGHT_DIAGONAL, INPUT_ANALOG);

  Serial.println("ALL 4 IR DISTANCE TEST START");
  Serial.println("--------------------------------");
}

// ================= LOOP =================
void loop() {
  float leftDiag   = getDistanceCM(IR_LEFT_DIAGONAL);
  float frontLeft  = getDistanceCM(IR_FRONT_LEFT);
  float frontRight = getDistanceCM(IR_FRONT_RIGHT);
  float rightDiag  = getDistanceCM(IR_RIGHT_DIAGONAL);

  Serial.println("------------ IR DISTANCE ------------");

  Serial.print("Left Diagonal  PA4 : ");
  Serial.print(leftDiag, 1);
  Serial.println(" cm");

  Serial.print("Front Left     PB0 : ");
  Serial.print(frontLeft, 1);
  Serial.println(" cm");

  Serial.print("Front Right    PB1 : ");
  Serial.print(frontRight, 1);
  Serial.println(" cm");

  Serial.print("Right Diagonal PA5 : ");
  Serial.print(rightDiag, 1);
  Serial.println(" cm");

  Serial.println("-------------------------------------");
  Serial.println();

  delay(500);
}