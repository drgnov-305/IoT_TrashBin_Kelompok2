#include <ESP32Servo.h>

Servo myServo;

// === KONFIGURASI PIN ESP32-S3 ===
const int trigPin  = 5;
const int echoPin  = 16; 
const int servoPin = 13;

// === KONFIGURASI SISTEM ===
const int JARAK_DETEKSI = 30;   // Batas jarak deteksi (cm)

long duration;
float distance;

void setup() {
  Serial.begin(115200); 
  
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  // Alokasi Timer Wajib untuk ESP32-S3
  ESP32PWM::allocateTimer(0);
  ESP32PWM::allocateTimer(1);
  ESP32PWM::allocateTimer(2);
  ESP32PWM::allocateTimer(3);

  myServo.setPeriodHertz(50);
  myServo.attach(servoPin, 500, 2400);

  // Posisi awal saat baru menyala
  myServo.write(0);
  
  Serial.println("=== SISTEM SIAP ===");
}

void loop() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  
  duration = pulseIn(echoPin, HIGH, 30000); 
  
  if (duration == 0) {
    distance = 999; 
  } else {
    distance = duration * 0.034 / 2;
  }
  
  Serial.print("Jarak: ");
  Serial.print(distance);
  Serial.println(" cm");
  
  if (distance > 0 && distance <= JARAK_DETEKSI) {
    myServo.write(90);  // Buka
  } else {
    myServo.write(0);   // Tutup
  }
  
  delay(500); 
}
