// RECEIVER CODE (Load onto ARD2)
const int ledA = 13;
const int ledB = 12;
const int ledC = 11;
const int ledD = 10;

void setup() {
  Serial.begin(9600);
  pinMode(ledA, OUTPUT);
  pinMode(ledB, OUTPUT);
  pinMode(ledC, OUTPUT);
  pinMode(ledD, OUTPUT);
}

void loop() {
  if (Serial.available() > 0) {
    char cmd = Serial.read();

    // Turn all LEDs OFF before lighting the active one
    digitalWrite(ledA, LOW);
    digitalWrite(ledB, LOW);
    digitalWrite(ledC, LOW);
    digitalWrite(ledD, LOW);

    if (cmd == 'M') {
      digitalWrite(ledA, HIGH);
    }
    else if (cmd == 'L') {
      digitalWrite(ledB, HIGH);
    }
    else if (cmd == 'R') {
      digitalWrite(ledC, HIGH);
    }
    else if (cmd == 'S') {
      digitalWrite(ledD, HIGH);
    }
  }
}