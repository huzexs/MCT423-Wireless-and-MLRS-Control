# MCT 423 — Input & Output Control: Serial Communication & Single-Board MLRS Simulation

* **Course:** MCT 423 — Input & Output Control
* **Department:** Mechatronics Engineering, Air Force Institute of Technology (AFIT), Kaduna
* **Student Name:** Abubakar Khuzaifa Suru
* **Matric Number:** U23MTE1008
* **Simulation Environment:** Proteus 8.17 Professional & Arduino IDE 2.3.11

---

## 1. Project Overview
This repository contains the Proteus 8.17 simulation schematics, compiled firmware (`.hex`), source code (`.ino`), and state verification screenshots for two embedded input/output control systems:

1. **Question 1 — Dual-Arduino UART Serial Control System (`Question_1_Two_Board_Serial`):** Transmits control commands (`M`, `L`, `R`, `S`) from a four-button transmitter unit (`ARD1`) over asynchronous UART serial (`9600 bps`) to a receiver unit (`ARD2`) driving four discrete LED indicators (`A`, `B`, `C`, `D`).
2. **Question 2 — Single-Board MLRS I/O Control System (`Question_2_Single_Board_MLRS`):** Implements direct deterministic input-to-output mapping on a single `ATMEGA328P` controller using internal pull-up inputs and current-limited LED outputs.

---

## 2. Hardware & Pin Mapping

| Input Button | Arduino Input Pin (`INPUT_PULLUP`) | Transmitted Command (Q1) | Target LED | Arduino Output Pin (`220 Ω` Series) |
| :--- | :---: | :---: | :---: | :---: |
| **Button M** | Digital Pin `2` | `'M'` | **LED A** | Digital Pin `13` |
| **Button L** | Digital Pin `3` | `'L'` | **LED B** | Digital Pin `12` |
| **Button R** | Digital Pin `5` | `'R'` | **LED C** | Digital Pin `11` |
| **Button S** | Digital Pin `7` | `'S'` | **LED D** | Digital Pin `10` |

* **UART Cross-Connection (Question 1):** `ARD1 TX (Pin 1)` → `ARD2 RX (Pin 0)`, `ARD1 RX (Pin 0)` → `ARD2 TX (Pin 1)`, with shared common `GROUND`.

---

## 3. Question 1: Dual-Arduino UART Serial Communication

### 3.1 Transmitter Firmware (`Transmitter_ARD1.ino`)
```cpp
const int btnM = 2;
const int btnL = 3;
const int btnR = 5;
const int btnS = 7;

void setup() {
  Serial.begin(9600);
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
```

### 3.2 Receiver Firmware (`Receiver_ARD2.ino`)
```cpp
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
    digitalWrite(ledA, cmd == 'M' ? HIGH : LOW);
    digitalWrite(ledB, cmd == 'L' ? HIGH : LOW);
    digitalWrite(ledC, cmd == 'R' ? HIGH : LOW);
    digitalWrite(ledD, cmd == 'S' ? HIGH : LOW);
  }
}
```

### 3.3 Question 1 Simulation Results
* **Idle State (All Buttons Unpressed — All LEDs OFF):**
  ![Question 1 Idle State](Screenshots/q1_serial_idle.png)

* **Active State — Button M Pressed (`LED A` / Pin 13 ON):**
  ![Question 1 Active M](Screenshots/q1_serial_active_M_ledA.png)

* **Active State — Button L Pressed (`LED B` / Pin 12 ON):**
  ![Question 1 Active L](Screenshots/q1_serial_active_L_ledB.png)

* **Active State — Button R Pressed (`LED C` / Pin 11 ON):**
  ![Question 1 Active R](Screenshots/q1_serial_active_R_ledC.png)

* **Active State — Button S Pressed (`LED D` / Pin 10 ON):**
  ![Question 1 Active S](Screenshots/q1_serial_active_S_ledD.png)

---

## 4. Question 2: Single-Board MLRS I/O Control System

### 4.1 Controller Firmware (`Single_Board_MLRS.ino`)
```cpp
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
```

### 4.2 Question 2 Simulation Results
* **Idle State (All Buttons Unpressed — All LEDs OFF):**
  ![Question 2 Idle State](Screenshots/q2_mlrs_idle.png)

* **Active State — Button M Pressed (`LED A` / Pin 13 ON):**
  ![Question 2 Active M](Screenshots/q2_mlrs_active_M_ledA.png)

* **Active State — Button L Pressed (`LED B` / Pin 12 ON):**
  ![Question 2 Active L](Screenshots/q2_mlrs_active_L_ledB.png)

* **Active State — Button R Pressed (`LED C` / Pin 11 ON):**
  ![Question 2 Active R](Screenshots/q2_mlrs_active_R_ledC.png)

* **Active State — Button S Pressed (`LED D` / Pin 10 ON):**
  ![Question 2 Active S](Screenshots/q2_mlrs_active_S_ledD.png)