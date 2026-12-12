// 3-Path Intelligent Traffic Light Controller (ESP32 - Left-Side Wiring)
// Path 1: Red = G4,  Yellow = G16, Green = G17
// Path 2: Red = G5,  Yellow = G18, Green = G19
// Path 3: Red = G21, Yellow = G22, Green = G23

const int pathPins[3][3] = {
  {4, 16, 17},  // Path 1: {Red, Yellow, Green}
  {5, 18, 19},  // Path 2: {Red, Yellow, Green}
  {21, 22, 23}  // Path 3: {Red, Yellow, Green}
};

// Timing durations in seconds
const int GREEN_TIME   = 10;
const int YELLOW_TIME  = 3;
const int ALL_RED_TIME = 1; // Safety clearance before next path turns Green

void setPathLights(int pathIndex, bool red, bool yellow, bool green) {
  digitalWrite(pathPins[pathIndex][0], red    ? HIGH : LOW);
  digitalWrite(pathPins[pathIndex][1], yellow ? HIGH : LOW);
  digitalWrite(pathPins[pathIndex][2], green  ? HIGH : LOW);
}

void setAllRed() {
  for (int i = 0; i < 3; i++) {
    setPathLights(i, true, false, false);
  }
}

void countdown(const char* phase, int activePath, int seconds) {
  for (int t = seconds; t > 0; t--) {
    Serial.print("Path ");
    Serial.print(activePath + 1);
    Serial.print(" -> ");
    Serial.print(phase);
    Serial.print(" | Remaining: ");
    Serial.print(t);
    Serial.println("s");
    delay(1000);
  }
}

void setup() {
  Serial.begin(115200);
  for (int p = 0; p < 3; p++) {
    for (int l = 0; l < 3; l++) {
      pinMode(pathPins[p][l], OUTPUT);
      digitalWrite(pathPins[p][l], LOW);
    }
  }
  setAllRed();
  Serial.println("3-Path Traffic Light Controller Started");
}

void loop() {
  for (int activePath = 0; activePath < 3; activePath++) {
    // Active path = GREEN, other two paths = RED
    for (int p = 0; p < 3; p++) {
      if (p == activePath) {
        setPathLights(p, false, false, true);
      } else {
        setPathLights(p, true, false, false);
      }
    }
    countdown("GREEN", activePath, GREEN_TIME);

    // Active path = YELLOW, other two paths stay RED
    setPathLights(activePath, false, true, false);
    countdown("YELLOW", activePath, YELLOW_TIME);

    // Brief All-Red safety clearance
    setAllRed();
    if (ALL_RED_TIME > 0) {
      countdown("ALL-RED", activePath, ALL_RED_TIME);
    }
  }
}