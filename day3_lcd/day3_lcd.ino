#include <Wire.h>

#include <LiquidCrystal.h>
const int rs = 12, en = 11, d4 = 5, d5 = 4, d6 = 3, d7 = 2;  
LiquidCrystal lcd(rs, en, d4, d5, d6, d7); 

const int MPU_ADDR = 0x68;
float pitchGyro = 0; 
unsigned long lastTime = 0; 
float pitchFiltered = 0; 
float gyBias = 0; 
float gxBias = 0; 
float rollFiltered = 0; 
unsigned long lastLcdTime = 0; 

void setup() {
  // put your setup code here, to run once:
  lcd.begin(16,2); 
  lcd.print("Calibrating..."); 
  lcd.setCursor(0,1); 
  lcd.print("Hold still"); 

  long sum = 0; 
  long sumX = 0; 
  Serial.begin(115200);
  Wire.begin(); 

  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x6B); //0x6B is the power settings
  Wire.write(0);  //turn sleep mode off (now ON)
  Wire.endTransmission(); 

  
  for(int i = 0; i < 500; i++)
  {
    Wire.beginTransmission(MPU_ADDR); 
    Wire.write(0x43); 
    Wire.endTransmission(false); 
    Wire.requestFrom(MPU_ADDR, 4);

    int16_t gx = Wire.read() << 8; 
    gx = gx | Wire.read(); 

    int16_t gy = Wire.read() << 8; 
    gy = gy | Wire.read(); 

    sum+=gy; 
    sumX+= gx; 
    delay(2); 
  }

  gyBias = sum/500.0; 
  gxBias = sumX/500.0; 

  lcd.clear(); 
  Serial.print("gyBias:"); 
  Serial.println(gyBias); 
  Serial.print("gxBias:"); 
  Serial.println(gxBias); 

 

  Wire.beginTransmission(MPU_ADDR); 
  Wire.write(0x3B); 
  Wire.endTransmission(false); 
  Wire.requestFrom(MPU_ADDR, 6); 

  int16_t ax = Wire.read() << 8; 
  ax = ax | Wire.read(); 

  int16_t ay = Wire.read() << 8; 
  ay = ay | Wire.read(); 

  int16_t az = Wire.read() << 8; 
  az = az | Wire.read(); 

  float axf = ax; 
  float ayf = ay; 
  float azf = az; 

  
  rollFiltered = atan2(ayf, azf) * RAD_TO_DEG;
  pitchFiltered = atan2(axf, sqrt((ayf*ayf)+(azf*azf))) * RAD_TO_DEG;

  Serial.print("startPitch:");
  Serial.println(pitchFiltered);
  Serial.print("startRoll:");
  Serial.println(rollFiltered);


  
  lastTime = millis(); // starting it fresh since startup may include some time. 

}

void loop() {
  // put your main code here, to run repeatedly:
  unsigned long currTime = millis(); 
  float numerator = currTime - lastTime;
  float dt = numerator / 1000.0; 
  lastTime = currTime; 

  Wire.beginTransmission(MPU_ADDR); 
  Wire.write(0x3B);  // accelerometer data starting
  Wire.endTransmission(false); 
  Wire.requestFrom(MPU_ADDR,6); 

  int16_t ax = Wire.read() << 8; 
  ax = ax | Wire.read(); 

  int16_t ay = Wire.read() << 8; 
  ay = ay | Wire.read(); 

  int16_t az = Wire.read() << 8; 
  az = az | Wire.read(); 

  float axf = ax; 
  float ayf = ay; 
  float azf = az; 

  Wire.beginTransmission(MPU_ADDR); 
  Wire.write(0x43); 
  Wire.endTransmission(false); 
  Wire.requestFrom(MPU_ADDR, 6); 

  int16_t gx = Wire.read() << 8; 
  gx = gx | Wire.read(); 

  int16_t gy = Wire.read() << 8; 
  gy = gy | Wire.read(); 

  int16_t gz = Wire.read() << 8; 
  gz = gz | Wire.read(); 

  float gxRate = (gx-gxBias)/ 131.0; 
  float gyRate = (gy-gyBias)/131.0;

   pitchGyro = pitchGyro + gyRate*dt; 

  //Serial.print("gx:"); 
  //Serial.print(gxRate); 
  //Serial.print(", gy:"); 
  //Serial.println(gyRate); 


   float pitch = atan2(axf, sqrt((ayf*ayf)+(azf*azf))) * RAD_TO_DEG; 
   pitchFiltered = 0.98 * (pitchFiltered+gyRate*dt) + 0.02 * pitch; 
   float roll = atan2(ayf, azf) * RAD_TO_DEG; 
   rollFiltered = 0.98*(rollFiltered+gxRate*dt) + 0.02 * roll; 

   if(currTime - lastLcdTime >= 200)
   {
    lcd.setCursor(0,0); 
    lcd.print("Pitch: "); 
    lcd.print(pitchFiltered, 1);
    lcd.print("   "); 

    lcd.setCursor(0,1); 
    lcd.print("Roll: "); 
    lcd.print(rollFiltered, 1); 
    lcd.print("   ");

    lastLcdTime = currTime; 

   }

   




  Serial.print("pitchFiltered:"); 
  Serial.print(pitchFiltered); 

  Serial.print(", roll:"); 
  Serial.print(roll); 

  Serial.print(", rollFiltered:"); 
  Serial.println(rollFiltered); 


  delay(20); 

}
