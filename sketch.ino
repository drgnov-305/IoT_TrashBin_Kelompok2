// ============================================
// Mini Project: Trash Detection (ESP32 Version)
// Kelompok 2 - ESP32 + HC-SR04 + Servo
// ============================================

#include <ESP32Servo.h>

Servo myServo;

// Penyesuaian Pin untuk ESP32
const int trigPin  = 5;  
const int echoPin  = 18; 
const int servoPin = 19; 

const int JARAK_DETEKSI = 15;   // cm
const int DELAY_BUKA    = 5000; // ms (5 detik)

long duration;
int  distance;

void setup() {
  Serial.begin(115200); // ESP32 standar menggunakan baudrate 115200
  
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  // Alokasi timer untuk PWM Servo pada ESP32
  ESP32PWM::allocateTimer(0);
  ESP32PWM::allocateTimer(1);
  ESP32PWM::allocateTimer(2);
  ESP32PWM::allocateTimer(3);
  
  myServo.setPeriodHertz(50);    // Standar 50Hz servo
  myServo.attach(servoPin, 500, 2400); // Menghubungkan servo dengan range pulsa
  
  myServo.write(0);   // Posisi awal: TUTUP
  delay(500);
  Serial.println("Sistem Siap...");
}

int bacaJarak() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // pulseIn pada ESP32 bekerja dengan baik untuk HC-SR04
  duration = pulseIn(echoPin, HIGH);
  int cm = duration * 0.034 / 2;
  
  // Filter nilai abnormal (terkadang sensor membaca 0 jika terlalu jauh)
  if (cm == 0) return 999; 
  return cm;
}

void loop() {
  distance = bacaJarak();

  Serial.print("Jarak: ");
  Serial.print(distance);
  Serial.println(" cm");

  if (distance < JARAK_DETEKSI) {
    Serial.println(">> Objek terdeteksi! Membuka tutup...");
    myServo.write(90);        // BUKA
    delay(DELAY_BUKA);        
    
    myServo.write(0);         // TUTUP
    Serial.println(">> Tutup kembali.");
    delay(1000);              // Cooldown
  }

  delay(200); 
}
