/*
 * KOD PENUH ROBOT MECANUM - CYTRON MD10A (VERSI FINAL V4 - PEMBETULAN)
 * * KEMASKINI V4:
 * 1. Logik Suis CH6 DITUKAR: 
 * - Posisi ATAS (ON, rcCH6==1) = Mod PUSING (Spin).
 * - Posisi BAWAH (OFF, rcCH6==0) = Mod PEPENJURU (Diagonal).
 * * 2. Logik Arah Pepenjuru DIBETULKAN:
 * Memandangkan input Kiri/Kanan remote anda terbalik (High=Kiri, Low=Kanan),
 * tetapi input Atas/Bawah normal (High=Atas, Low=Bawah),
 * pemetaan fungsi telah diperbetulkan agar gerakan fizikal sepadan dengan stick.
 */

// ==========================================
// 1. TETAPAN PIN (PIN ASSIGNMENTS)
// ==========================================

// Input dari RC Receiver
const int pinCH1 = A0; // Joystick Kanan (Kiri/Kanan)
const int pinCH2 = A1; // Joystick Kanan (Atas/Bawah)
const int pinCH3 = A2; // Joystick Kiri (Atas/Bawah)
const int pinCH4 = A3; // Joystick Kiri (Kiri/Kanan)
const int pinCH5 = A4; // Knob Kelajuan (Master Speed)
const int pinCH6 = A5; // Suis Penukar Mod (SWA/SWB)

// Output ke Motor Driver (Cytron MD10A)
const int dir1Pin = 2; const int pwm1Pin = 3; // M1: Depan Kiri
const int dir2Pin = 4; const int pwm2Pin = 5; // M2: Depan Kanan
const int dir3Pin = 7; const int pwm3Pin = 6; // M3: Belakang Kiri
const int dir4Pin = 8; const int pwm4Pin = 9; // M4: Belakang Kanan

#define DEPAN HIGH
#define BELAKANG LOW
printf("SDP2");
printf("NURIN QISTINA");

// ==========================================
// 2. PEMBOLEHUBAH
// ==========================================
int rcCH1 = 0; int rcCH2 = 0;
int rcCH3 = 0; int rcCH4 = 0;
int motorSpeed = 0;
int rcCH6 = 0;

// ==========================================
// SETUP
// ==========================================
void setup() {
  Serial.begin(115200);
  pinMode(pinCH1, INPUT); pinMode(pinCH2, INPUT);
  pinMode(pinCH3, INPUT); pinMode(pinCH4, INPUT);
  pinMode(pinCH5, INPUT); pinMode(pinCH6, INPUT);

  pinMode(dir1Pin, OUTPUT); pinMode(pwm1Pin, OUTPUT);
  pinMode(dir2Pin, OUTPUT); pinMode(pwm2Pin, OUTPUT);
  pinMode(dir3Pin, OUTPUT); pinMode(pwm3Pin, OUTPUT);
  pinMode(dir4Pin, OUTPUT); pinMode(pwm4Pin, OUTPUT);

  Stop();
  delay(500);
}

// ==========================================
// MAIN LOOP
// ==========================================
void loop() {
  // --- MAPPING INPUT ---
  rcCH1 = map(pulseIn(pinCH1, HIGH, 30000), 1000, 2000, 0, 255);
  rcCH2 = map(pulseIn(pinCH2, HIGH, 30000), 1000, 2000, 0, 255);
  rcCH3 = map(pulseIn(pinCH3, HIGH, 30000), 1000, 2000, 0, 255);
  rcCH4 = map(pulseIn(pinCH4, HIGH, 30000), 1000, 2000, 0, 255);
  
  motorSpeed = map(pulseIn(pinCH5, HIGH, 30000), 1000, 2000, 0, 255);
  if(motorSpeed < 0) motorSpeed = 0;

  // Baca CH6 (Suis). >1500 = ON (1), <1500 = OFF (0)
  rcCH6 = (pulseIn(pinCH6, HIGH, 30000) > 1500) ? 1 : 0;

  // --- LOGIK PERGERAKAN ---
  // Deadzone besar (170 dan 80) dikekalkan.

  // KEUTAMAAN 1: Joystick Kanan (Bos Besar)
  // (Logik arah Kiri/Kanan masih diterbalikkan sebab remote anda terbalik)
  
  if(rcCH1 > 170) {            // Remote kata KANAN (High)
    MoveLeft();                // Kita gerak KIRI
  } else if (rcCH1 < 80) {     // Remote kata KIRI (Low)
    MoveRight();               // Kita gerak KANAN
  } else if (rcCH2 > 170) {    // Remote kata ATAS/DEPAN (High)
    MoveForward();             // Gerak DEPAN (Normal)
  } else if (rcCH2 < 80) {     // Remote kata BAWAH/BELAKANG (Low)
    MoveBackward();            // Gerak BELAKANG (Normal)
  } else {
    // Jika Joystick Kanan tengah, Hentikan motor, periksa Joystick Kiri.
    Stop();

    // KEUTAMAAN 2: Mod Tambahan (Joystick Kiri & Suis CH6)

    if(rcCH6 == 1) {
      // ============================================================
      // MOD PUSING SETEMPAT (Spin Mode)
      // SUIS SEKARANG POSISI ATAS (ON)
      // ============================================================
      // Logik input Kiri/Kanan diterbalikkan di sini juga.
      
      if ((rcCH3 < 80) && (rcCH4 < 80)){        // Input Kiri-Bawah -> Pusing Kiri
        LeftTurn();
      } else if ((rcCH3 < 80) && (rcCH4 > 170)){  // Input Kanan-Bawah -> Pusing Kanan
        RightTurn();
      }
      // Nota: Logik asal hanya guna separuh bawah stick untuk pusing.

    } else {
      // ============================================================
      // MOD GERAK PEPENJURU (Diagonal Drive)
      // SUIS SEKARANG POSISI BAWAH (OFF)
      // ============================================================
      // PEMBETULAN LOGIK ARAH DI SINI:
      // CH3 (Atas/Bawah) adalah Normal (>170 Atas, <80 Bawah)
      // CH4 (Kiri/Kanan) adalah Terbalik (>170 Kiri, <80 Kanan)

      // Input: BAWAH (<80) & KANAN (<80)
      if ((rcCH3 < 80) && (rcCH4 < 80)){
        MoveBackRight(); // Gerak Belakang-Kanan
      } 
      // Input: BAWAH (<80) & KIRI (>170)
      else if ((rcCH3 < 80) && (rcCH4 > 170)){
        MoveBackLeft(); // Gerak Belakang-Kiri
      } 
      // Input: ATAS (>170) & KANAN (<80)
      else if ((rcCH3 > 170) && (rcCH4 < 80)){
        MoveTopRight(); // Gerak Depan-Kanan
      } 
      // Input: ATAS (>170) & KIRI (>170)
      else if ((rcCH3 > 170) && (rcCH4 > 170)) {
        MoveTopLeft(); // Gerak Depan-Kiri
      }
    }
  }
  
  delay(20);
}


// ==========================================
// FUNGSI KAWALAN MOTOR
// ==========================================
void setMotor(int dPin, int pPin, int dir, int spd) {
  digitalWrite(dPin, dir); analogWrite(pPin, spd);
}
void Stop() {
  analogWrite(pwm1Pin, 0); analogWrite(pwm2Pin, 0);
  analogWrite(pwm3Pin, 0); analogWrite(pwm4Pin, 0);
}

// --- GERAK ASAS ---
void MoveForward() {
  setMotor(dir1Pin, pwm1Pin, DEPAN, motorSpeed); setMotor(dir2Pin, pwm2Pin, DEPAN, motorSpeed);
  setMotor(dir3Pin, pwm3Pin, DEPAN, motorSpeed); setMotor(dir4Pin, pwm4Pin, DEPAN, motorSpeed);
}
void MoveBackward() {
  setMotor(dir1Pin, pwm1Pin, BELAKANG, motorSpeed); setMotor(dir2Pin, pwm2Pin, BELAKANG, motorSpeed);
  setMotor(dir3Pin, pwm3Pin, BELAKANG, motorSpeed); setMotor(dir4Pin, pwm4Pin, BELAKANG, motorSpeed);
}

// --- GERAK SISI ---
void MoveRight() {
  setMotor(dir1Pin, pwm1Pin, DEPAN, motorSpeed);    setMotor(dir2Pin, pwm2Pin, BELAKANG, motorSpeed);
  setMotor(dir3Pin, pwm3Pin, BELAKANG, motorSpeed); setMotor(dir4Pin, pwm4Pin, DEPAN, motorSpeed);
}
void MoveLeft() {
  setMotor(dir1Pin, pwm1Pin, BELAKANG, motorSpeed); setMotor(dir2Pin, pwm2Pin, DEPAN, motorSpeed);
  setMotor(dir3Pin, pwm3Pin, DEPAN, motorSpeed);    setMotor(dir4Pin, pwm4Pin, BELAKANG, motorSpeed);
}

// --- GERAK PEPENJURU ---
void MoveTopRight() {
  setMotor(dir1Pin, pwm1Pin, DEPAN, motorSpeed); analogWrite(pwm2Pin, 0);
  analogWrite(pwm3Pin, 0);                       setMotor(dir4Pin, pwm4Pin, DEPAN, motorSpeed);
}
void MoveTopLeft() {
  analogWrite(pwm1Pin, 0);                       setMotor(dir2Pin, pwm2Pin, DEPAN, motorSpeed);
  setMotor(dir3Pin, pwm3Pin, DEPAN, motorSpeed); analogWrite(pwm4Pin, 0);
}
void MoveBackRight() {
  analogWrite(pwm1Pin, 0);                          setMotor(dir2Pin, pwm2Pin, BELAKANG, motorSpeed);
  setMotor(dir3Pin, pwm3Pin, BELAKANG, motorSpeed); analogWrite(pwm4Pin, 0);
}
void MoveBackLeft() {
  setMotor(dir1Pin, pwm1Pin, BELAKANG, motorSpeed); analogWrite(pwm2Pin, 0);
  analogWrite(pwm3Pin, 0);                          setMotor(dir4Pin, pwm4Pin, BELAKANG, motorSpeed);
}

// --- PUSING SETEMPAT ---
void RightTurn() {
  setMotor(dir1Pin, pwm1Pin, DEPAN, motorSpeed); setMotor(dir2Pin, pwm2Pin, BELAKANG, motorSpeed);
  setMotor(dir3Pin, pwm3Pin, DEPAN, motorSpeed); setMotor(dir4Pin, pwm4Pin, BELAKANG, motorSpeed);
}
void LeftTurn() {
  setMotor(dir1Pin, pwm1Pin, BELAKANG, motorSpeed); setMotor(dir2Pin, pwm2Pin, DEPAN, motorSpeed);
  setMotor(dir3Pin, pwm3Pin, BELAKANG, motorSpeed); setMotor(dir4Pin, pwm4Pin, DEPAN, motorSpeed);
}
