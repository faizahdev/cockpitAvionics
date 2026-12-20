#include <Wire.h>

const int MPU_ADDR = 0x68;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  Wire.begin(); 

  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x6B); //0x6B is the power settings
  Wire.write(0);  //turn sleep mode off (now ON)
  Wire.endTransmission(); 

}

void loop() {
  // put your main code here, to run repeatedly:
  Wire.beginTransmission(MPU_ADDR); 
  Wire.write(0x3B);  // accelerometer data starting)
  Wire.endTransmission(false); 
  Wire.requestFrom(MPU_ADDR,6); 

  int16_t ax = Wire.read() << 8; 
  ax = ax | Wire.read(); 

  int16_t ay = Wire.read() << 8; 
  ay = ay | Wire.read(); 

  int16_t az = Wire.read() << 8; 
  az = az | Wire.read(); 


  Serial.print("ax:"); 
  Serial.print(ax); 

  Serial.print(", ay:"); 
  Serial.print(ay); 

  Serial.print(", az:"); 
  Serial.println(az); 

  delay(100); 

}
