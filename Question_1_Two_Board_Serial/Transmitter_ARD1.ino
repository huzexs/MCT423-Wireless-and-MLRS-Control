// TRANSMITTER CODE (Load onto ARD1)
const int btnM = 2;
const int btnL = 3;
const int btnR = 5;
const int btnS = 7;

void setup() {
  Serial.begin(9600);
  // Internal pull-ups keep pins HIGH until a button connects them to GROUND
  pinMode(btnM, INPUT_PULLUP);
  pinMode(btnL, INPUT_PULLUP);
  pinMode(btnR, INPUT_PULLUP);
  pinMode(btnS, INPUT_PULLUP);
}

void loop() {
  if (digitalRead(btnM) == LOW) {
    Serial.write('M');
    delay(200);
  }
  else if (digitalRead(btnL) == LOW) {
    Serial.write('L');
    delay(200);
  }
  else if (digitalRead(btnR) == LOW) {
    Serial.write('R');
    delay(200);
  }
  else if (digitalRead(btnS) == LOW) {
    Serial.write('S');
    delay(200);
  }
}
