
#include <Wire.h>
#include "AlashMotorControlLite.h"

#define PA4   0
#define PA5   1
#define PA6   2
#define PA7   3
#define PB5   4
#define PB4   5
#define PA3   16
#define PA2   15
#define PA1   14
#define PC2   12
#define PB1   8
#define PB0   9

#define A1                    PA4
#define A2                    PA5
#define LDAC                  PA6
#define RDY                   PA7
#define MTR_RST               PB5
#define MTR_ENA               PB4
#define APWM                  PA3
#define OVR_CRNT_INTERRUPT    PA2
#define ADC_IN                PA1
#define LED_BUILT_IN          PC2

#define SDA                   PB1
#define SCL                   PB0

AlashMotorControlLite motor(DIR_PWM, A1, MTR_ENA);

void setup() {
  Serial.begin(9600); //Init Serial
  Serial.println("Serial Initialized Successfully...");
  Serial.println("");

  Wire.begin(SDA, SCL); //Init i2C
  Serial.println("Wire (i2C) Initialized Successfully...");
  Serial.println("");

  pinMode(OVR_CRNT_INTERRUPT, INPUT);
  attachInterrupt(digitalPinToInterrupt(OVR_CRNT_INTERRUPT), OnOverCurrentEvent, RISING); //Rising edge triggered interrupt from DFF to MCU
  Serial.println("Overcurrent Interrupt Initialized Successfully...");
  Serial.println("");

  pinMode(MTR_RST, OUTPUT);
  pinMode(MTR_ENA, OUTPUT);
  pinMode(LDAC, OUTPUT);
  pinMode(A1, OUTPUT);
  pinMode(A2, OUTPUT);
  pinMode(APWM, OUTPUT);
  pinMode(LED_BUILT_IN, OUTPUT);

  pinMode(RDY, INPUT);

  Serial.println("IO Initialized Successfully...");
  digitalWrite(LED_BUILT_IN, HIGH);

}

void OnOverCurrentEvent(){
  Serial.println("Overcurrent Event Occured! Latch Triggered; Motor Stopped.");
}

void ResetLatch(){
  Serial.println("Reseting Latch to Re-Enable Motor...");
  digitalWrite(MTR_RST, HIGH);
  delay(200);
  digitalWrite(MTR_RST, LOW);
}

void loop() {
  SetSpeed(75);    // Forward at 75%
  delay(2000);

  SetSpeed(-50);   // Reverse at 50%
  delay(2000);

  Stop();          // Stop
  delay(1000);
}

void SetSpeed(int spd){
  motor.setSpeed(spd);
  Serial.print("Setting Speed of Motor: ");
  Serial.println(spd);
}

void Stop(){
  motor.stop();
}
