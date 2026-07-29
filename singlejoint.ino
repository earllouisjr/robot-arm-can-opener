#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver();



void setup() {
  Serial.begin(9600);
  Serial.println("Initializing servo driver...");

  pwm.begin();              // Initialize I2C communication
  pwm.setPWMFreq(50);       // Set PWM frequency to 50 Hz (standard for servos)
  delay(10);                // Wait for device to settle


}

void loop() {
Serial.println("Choose Joint:");
Serial.println("0 - Base");
Serial.println("1 - Shoulder");
Serial.println("2 - Elbow");
Serial.println("3 - Wrist");



while (Serial.available() == 0) {
}
int joint = Serial.parseInt();
while (Serial.available()) Serial.read();

int jointpin = joint + 12;

int min = 0;
int max = 0;

if (joint == 0) {
min = 495;
max = 105;

} else if (joint == 1) {
min = 140;
max = 510;

} else if (joint == 2) {
min = 150;
max = 525;

} else if (joint == 3) {
min = 100;
max = 500;
} else {
Serial.println("Invalid joint! Must be between 0 and 3.");
return;
}

Serial.println("Choose Angle between 0 and 180");

while (Serial.available() == 0) {
}

int angle = Serial.parseInt();
while (Serial.available()) Serial.read();

if (angle < 0 || angle > 180) {
Serial.println("Invalid angle! Must be between 0 and 180.");
return;
}

int pulse = map(angle, 0, 180, min, max);

pwm.setPWM(jointpin, 0, pulse);

Serial.print("Moved Joint ");
Serial.print(joint);
Serial.print(" to ");
Serial.print(angle);
Serial.println(" degrees.");
}


