// ================= IR RAW VALUE TEST =================
// Use this to collect your real raw values.
// Put wall at 3cm, 4cm, 5cm... and write the raw value.

// Select sensor:
// 0 = Left diagonal      PA4
// 1 = Front left direct  PB0
// 2 = Front right direct PB1
// 3 = Right diagonal     PA5
int SENSOR_TO_TEST = 1;

// ================= IR SENSOR PINS =================
#define IR_LEFT_DIAGONAL   PA4
#define IR_FRONT_LEFT      PB0
#define IR_FRONT_RIGHT     PB1
#define IR_RIGHT_DIAGONAL  PA5

int sensorPins[4] = {
  IR_LEFT_DIAGONAL,
  IR_FRONT_LEFT,
  IR_FRONT_RIGHT,
  IR_RIGHT_DIAGONAL
};

// ================= READ AVERAGE RAW =================
int readIRAverage(int pin) {
  long sum = 0;

  for (int i = 0; i < 10; i++) {
    analogRead(pin);
    delayMicroseconds(300);
  }

  for (int i = 0; i < 100; i++) {
    sum += analogRead(pin);
    delayMicroseconds(500);
  }

  return sum / 100;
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

  Serial.println("IR RAW TEST START");
}

// ================= LOOP =================
void loop() {
  int raw = readIRAverage(sensorPins[SENSOR_TO_TEST]);

  Serial.print("Raw = ");
  Serial.println(raw);

  delay(500);
}