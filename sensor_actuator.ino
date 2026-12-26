// Adaptive Traffic Signal Control System Based on Vehicle Density
// Sensor  : HC-SR04 ultrasonic (at the far end of the lane, facing the stop line)
// Actuator: traffic light (red, yellow, green LEDs)

const int RED_PIN = 2;
const int YELLOW_PIN = 3;
const int GREEN_PIN = 4;
const int TRIG_PIN = 9;
const int ECHO_PIN = 10;

const unsigned long READ_INTERVAL = 500;  // read the sensor twice a second
const unsigned long RED_TIME = 5000;
const unsigned long YELLOW_TIME = 2000;

// A longer queue reaches closer to the sensor
const long HIGH_DENSITY_CM = 100;
const long MEDIUM_DENSITY_CM = 200;
const long NO_VEHICLE_CM = 400;

enum Signal { RED, GREEN, YELLOW };

Signal signalState = RED;
unsigned long stateStart = 0;
unsigned long lastRead = 0;
unsigned long stateDuration = RED_TIME;
long distanceCm = NO_VEHICLE_CM;

long readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  if (duration == 0) return NO_VEHICLE_CM;  // no echo
  return duration / 58;
}

unsigned long greenTimeFor(long cm) {
  if (cm <= HIGH_DENSITY_CM) return 15000;
  if (cm <= MEDIUM_DENSITY_CM) return 10000;
  return 5000;
}

const char* densityName(long cm) {
  if (cm <= HIGH_DENSITY_CM) return "HIGH";
  if (cm <= MEDIUM_DENSITY_CM) return "MEDIUM";
  return "LOW";
}

void setSignal(Signal next, unsigned long duration) {
  signalState = next;
  stateDuration = duration;
  stateStart = millis();
  digitalWrite(RED_PIN, next == RED);
  digitalWrite(YELLOW_PIN, next == YELLOW);
  digitalWrite(GREEN_PIN, next == GREEN);
}

void setup() {
  Serial.begin(9600);
  pinMode(RED_PIN, OUTPUT);
  pinMode(YELLOW_PIN, OUTPUT);
  pinMode(GREEN_PIN, OUTPUT);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  setSignal(RED, RED_TIME);
}

void loop() {
  unsigned long now = millis();

  if (now - lastRead >= READ_INTERVAL) {
    lastRead = now;
    distanceCm = readDistanceCm();
    Serial.print("Distance: ");
    Serial.print(distanceCm);
    Serial.print(" cm | Density: ");
    Serial.println(densityName(distanceCm));
  }

  if (millis() - stateStart >= stateDuration) {
    if (signalState == RED) {
      unsigned long green = greenTimeFor(distanceCm);
      setSignal(GREEN, green);
      Serial.print("GREEN for ");
      Serial.print(green / 1000);
      Serial.println(" s");
    } else if (signalState == GREEN) {
      setSignal(YELLOW, YELLOW_TIME);
      Serial.println("YELLOW");
    } else {
      setSignal(RED, RED_TIME);
      Serial.println("RED");
    }
  }
}
