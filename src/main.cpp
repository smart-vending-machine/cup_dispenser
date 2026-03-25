#include <Arduino.h>
#include <ESP32Servo.h>

Servo servo1; // GPIO18 (반대로)
Servo servo2; // GPIO19 (정방향)

#define SERVO1_PIN 18
#define SERVO2_PIN 19

void setup() {
    Serial.begin(115200);

    ESP32PWM::allocateTimer(0);
    ESP32PWM::allocateTimer(1);
    ESP32PWM::allocateTimer(2);
    ESP32PWM::allocateTimer(3);

    servo1.setPeriodHertz(50);
    servo2.setPeriodHertz(50);

    servo1.attach(SERVO1_PIN, 500, 2500);
    servo2.attach(SERVO2_PIN, 500, 2500);

    delay(1000);
}

void loop() {
    // 100 → 120 올라가기
    for (int angle = 0; angle <= 50; angle += 2) {
        servo1.write(100 + angle);   // 100 → 120
        servo2.write(100 - angle);   // 100 → 80
        delay(100);
    }

    // 120 → 100 내려오기
    for (int angle = 50; angle >= 0; angle -= 2) {
        servo1.write(100 + angle);   // 120 → 100
        servo2.write(100 - angle);   // 80 → 100
        delay(100);
    }

    delay(2000);
}