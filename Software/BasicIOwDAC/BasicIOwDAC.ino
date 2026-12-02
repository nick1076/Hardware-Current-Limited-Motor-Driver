
#include <Wire.h>
#include "7Semi_MCP4728.h"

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

MCP4728_7Semi dac;

void setup() {
  Serial.begin(9600); //Init Serial
  Serial.println("Serial Initialized Successfully...");
  Serial.println("");

  Wire.begin(); //Init i2C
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
  Serial.println("");
  digitalWrite(LED_BUILT_IN, HIGH);

  ResetLatch();
  digitalWrite(MTR_ENA, HIGH);

  dac.begin(0x60);

  if (!dac.begin(0x60, Wire, 400000))
  {
    Serial.println("ERROR: MCP4728 init failed");
    while (1);
  }

  dac.setGain(GAIN_1X, GAIN_1X, GAIN_1X, GAIN_1X);
  dac.setVref(VREF_EXTERNAL, VREF_EXTERNAL, VREF_EXTERNAL, VREF_EXTERNAL);
  dac.powerDown(PWR_NORMAL, PWR_NORMAL, PWR_500KOHM, PWR_500KOHM);

  uint16_t values[4] = {0, 4095, 0, 0};
  dac.multiWrite(values, true);

  delay(50);
  
  uint16_t dacVals[4];
  uint16_t eepromVals[4];
  
  dac.readAll(dacVals, eepromVals);

  for (int i = 0; i < 4; i++){
    Serial.print("Dac Value Channel [");
    Serial.print(i);
    Serial.print("]: ");
    Serial.println(dacVals[i]);
    Serial.print("DAC EEPROM Value Channel [");
    Serial.print(i);
    Serial.print("]: ");
    Serial.println(eepromVals[i]);
  }
  Serial.println("");

  Serial.println("MCP4728 (DAC) Initialized & Ready");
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
  Forward();
  SetSpeed(150);    // Forward at 75%
  delay(2000);

  Backward();
  SetSpeed(100);   // Reverse at 50%
  delay(2000);

  Stop();          // Stop
  delay(1000);
}

void Forward(){
  digitalWrite(A1, HIGH);
  digitalWrite(A2, LOW);
}

void Backward(){
  digitalWrite(A1, LOW);
  digitalWrite(A2, HIGH);
}

void SetSpeed(int spd){
  analogWrite(APWM, spd);
  Serial.print("Setting Speed of Motor: ");
  Serial.println(spd);
}

void Stop(){
  digitalWrite(A1, LOW);
  digitalWrite(A2, LOW);
}
