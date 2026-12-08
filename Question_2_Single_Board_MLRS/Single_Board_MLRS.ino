// SINGLE-BOARD MLRS SYSTEM (Question 2)
const int btnM = 2;
const int btnL = 3;
const int btnR = 5;
const int btnS = 7;

const int ledA = 13;
const int ledB = 12;
const int ledC = 11;
const int ledD = 10;

void setup() {
  pinMode(btnM, INPUT_PULLUP);
  pinMode(btnL, INPUT_PULLUP);
  pinMode(btnR, INPUT_PULLUP);
  pinMode(btnS, INPUT_PULLUP);

  pinMode(ledA, OUTPUT);
  pinMode(ledB, OUTPUT);
  pinMode(ledC, OUTPUT);
  pinMode(ledD, OUTPUT);
}

void loop() {
  if (digitalRead(btnM) == LOW) {
    setOutputs(HIGH, LOW, LOW, LOW);
  }
  else if (digitalRead(btnL) == LOW) {
    setOutputs(LOW, HIGH, LOW, LOW);
  }
  else if (digitalRead(btnR) == LOW) {
    setOutputs(LOW, LOW, HIGH, LOW);
  }
  else if (digitalRead(btnS) == LOW) {
    setOutputs(LOW, LOW, LOW, HIGH);
  }
}

void setOutputs(int a, int b, int c, int d) {
  digitalWrite(ledA, a);
  digitalWrite(ledB, b);
  digitalWrite(ledC, c);
  digitalWrite(ledD, d);
}