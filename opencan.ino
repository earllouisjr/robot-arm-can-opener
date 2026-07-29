#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver();

const int min0 = 105, max0 = 495;
const int min1 = 140, max1 = 510;
const int min2 = 150, max2 = 525;
const int min3 = 100, max3 = 500;

const int pResistor = A0;
const int ledpin = 9;

int lightlevel;

void setServoAngle(int channel, int angle, int minPulse, int maxPulse) {
  int pulse = map(angle, 0, 180, minPulse, maxPulse);
  channel += 12;
  pwm.setPWM(channel, 0, pulse);
}

/*
Joint/PWM Info:

pwm.setPWM(12, 0, 105);      //90 Right
pwm.setPWM(12,0,300);        //Forward
pwm.setPWM(12,0,495);        //90 Left

pwm.setPWM(13, 0, 140);    //90 Back
pwm.setPWM(13,0,320);        //Straight Up
pwm.setPWM(13, 0, 510);    //90 Forward

pwm.setPWM(14, 0, 150);    //90 Forward
pwm.setPWM(14, 0, 338);        //Straight Up
pwm.setPWM(14, 0, 525);    //90 Back

pwm.setPWM(15, 0, 100);    //MIN SERVO 3
pwm.setPWM(15, 0, 300);        //MID SERVO 3
pwm.setPWM(15, 0, 500);    //MAX SERVO 3
*/

void setup() {
  Serial.begin(9600);

  pwm.begin();
  pwm.setPWMFreq(50);  // Analog servos run at ~50 Hz updates
  Serial.println("Setup complete");

  pinMode(ledpin, OUTPUT);
  pinMode(pResistor, INPUT);
}

void loop() {
  Serial.println("Press 0 to Start");
  Serial.println("Waiting for input...");

  while (Serial.available() == 0) {}

  int go = Serial.parseInt();
  while (Serial.available()) Serial.read();

  lightlevel = analogRead(pResistor);
  Serial.println(lightlevel);

  if (lightlevel < 25){
    digitalWrite(ledpin, HIGH);  //Turn led off
  
  }
  else{
    digitalWrite(ledpin, LOW); //Turn led on
  }

  delay(500); //Small delay
  


  if (go==0){
    //Initial Position
    setServoAngle(3, 20, min3, max3);
    delay(100);
    setServoAngle(1, 90, min1, max1);
    delay(100);
    setServoAngle(2, 180, min2, max2);
    delay(100);
    setServoAngle(0, 90, min0, max0);
    delay(1000);
      
    // Approach + Hooking Sequence
    setServoAngle(1, 92, min1, max1);
    delay(500);
    setServoAngle(3, 28, min3, max3);
    delay(300);
    setServoAngle(2, 33, min2, max2);
    delay(300);
    setServoAngle(1, 85, min1, max1);
    delay(500);
    setServoAngle(3, 50, min3, max3);
    delay(300);
    setServoAngle(1, 75, min1, max1);
    delay(300);

    int angle1 = 75;
    int angle2 = 38;
    int angle3 = 50;

    
    for (int i = 0; i <= 5; i++) {
      if (i<=4) {
        angle3 += 3;
        setServoAngle(3, angle3, min3, max3);
        delay(50);  
        }

      angle1 += 3;
      setServoAngle(1, angle1, min1, max1);
      delay(50);   

      if (i<=3) {
        angle2 += 3;
        setServoAngle(2, angle2, min2, max2);
        delay(50);  
        }
    }
    
    // Hooked position
    setServoAngle(1, 90, min1, max1);  
    setServoAngle(2, 50, min2, max2);  
    setServoAngle(3, 68, min3, max3);  

    delay(1000);

    // Opening Sequence
    setServoAngle(3, 75, min3, max3);
    delay(100);

    setServoAngle(1, 100, min1, max1);
    delay(100);

    setServoAngle(3, 95, min3, max3);
    delay(100);

    setServoAngle(3, 100, min3, max3);
    delay(100);

    setServoAngle(1, 110, min1, max1);
    delay(100);

    setServoAngle(2, 70, min2, max2);
    delay(100);



    // Incrementing angles in a loop
    angle1 = 110;
    angle2 = 70;
    angle3 = 100;

    for (int i = 0; i <= 8; i++) {
      angle3 += 5;
      setServoAngle(3, angle3, min3, max3);
      delay(10);

      angle2 += 5;
      setServoAngle(2, angle2, min2, max2);
      delay(10);

      angle1 += 5;
      setServoAngle(1, angle1, min1, max1);
      delay(10);
    }

    // Fully Open Position
    setServoAngle(1, 145, min1, max1);
    setServoAngle(2, 135, min2, max2);
    setServoAngle(3, 160, min3, max3);


    delay(1000);


    // Unhook Sequence
    setServoAngle(3, 150, min3, max3);
    delay(300);
    setServoAngle(2, 140, min2, max2);
    delay(250);
    
    setServoAngle(3, 155, min3, max3);
    delay(300);
    setServoAngle(2, 140, min2, max2);
    delay(300);
    
    angle2 = 140;
    angle3 = 155;
    for (int i = 0; i <= 19; i++) {
      angle2 += 1;
      setServoAngle(2, angle2, min2, max2);
      delay(50);
      angle3 += 1;
      setServoAngle(3, angle3, min3, max3);
      delay(50);
    }

    // Return Sequence - Back to Initial Position
    setServoAngle(1, 90, min1, max1);
    delay(10);
    setServoAngle(2, 180, min2, max2);
    delay(10);
    setServoAngle(3, 30, min3, max3);
    delay(10);
    
    Serial.println("Done");
  }
}
