
#define  PWM_ENABLE           0x01
#define  PWM_DISENABLE        0x00
#define  DEV_ADDR             0x32
#define  DUTY_REG_ADDR        0x0006
#define  FREQ_REG_ADDR        0x0007
#define  PWM_EN_REG_ADDR      0x0008

#include <SoftwareSerial.h>

SoftwareSerial mySerial(2, 3); // RX, TX

//Thruster Setup
static uint16_t CheckCRC(uint8_t *data, uint8_t len){
  uint16_t crc = 0xFFFF;
  for(uint8_t pos = 0; pos < len; pos++){
    crc ^= (uint16_t)data[pos];
    for(uint8_t i = 8; i!= 0; i-- ){
      if((crc & 0x0001)!= 0){
        crc >>= 1;
        crc ^= 0xA001;
      }else{
        crc >>= 1;
      }
    }
  }
  crc = ((crc & 0x00FF) << 8) | ((crc & 0xFF00) >> 8);
  return crc;
}

static void WriteRegValue(uint16_t regAddr, uint16_t value){
  uint8_t tempData[8];
  uint16_t crc;
  tempData[0] = DEV_ADDR;
  tempData[1] = 0x06;
  tempData[2] = (regAddr >> 8) & 0xFF;
  tempData[3] = regAddr & 0xFF;
  tempData[4] = (value >> 8) & 0xFF;
  tempData[5] =  value & 0xFF;
  crc = CheckCRC(tempData, 6);
  tempData[6] = (crc >> 8) & 0xFF;
  tempData[7] = crc & 0xFF;
  for(uint8_t i = 0 ;i < 8; i++){
    Serial.print((char)tempData[i]);
  }
  Serial.flush();
}


//setPwmDuty indicates POWER TO THRUSTER SETUP, CHANGE VALUES BELOW
//100% power =225
// 0% power =0
//50% power =128
static void setPwmDuty(uint8_t duty){
  WriteRegValue(DUTY_REG_ADDR, (uint16_t)duty);
}

static void setPwmFreq(uint8_t freq){
  WriteRegValue(FREQ_REG_ADDR, (uint16_t)freq);
}

static void setPwmEnable(uint8_t pwmStatus){
  WriteRegValue(PWM_EN_REG_ADDR, (uint16_t)pwmStatus);
}

//Presure Sensor
const int sensorPin = A0;  // Pin for pressure sensor

int sensorOffset = 37; // adjust for zero pressure
int fullScale = 3200; // adjust for accurate top scale readout
float pressure; // final pressure in meters

const int arraysize = 80;
float timearray[arraysize];
float pressurearray[arraysize];
int eTime = -5;
float target = 2.50;
float surface = 0.95;
int starttime = 120;
float throttle = 0;
float throttletrim = 0.00;
float Timer = 0.05;
float throttle1 = 0;
float throttle2 = 0;
float depthtrim = 0.70;



int counter = 0;

static void calibratePressure(){
 int sensorValue = analogRead(sensorPin);
   //mySerial.print("Depth: ");
  // mySerial.print(pressure);
  // mySerial.println(" meters");
}

static void AdjustTrim(){
  if ((pressure < target) & ((throttle1 + throttletrim) < 100)){
         throttletrim = throttletrim + 50.00;
      }
      if ((pressure > target) & ((throttle1 + throttletrim) > 0)) {
        throttletrim = throttletrim - 50.00;
      }
}

static void CheckPressure(){
 int sensorValue = analogRead(sensorPin);
 pressure = (sensorValue - sensorOffset) * 200.0 / fullScale; // convert to kPa
 pressure = pressure / 9.81; // convert to meters (assuming fresh water)
 pressure = pressure - 0.92;
}

static void readPressure(){
 int sensorValue = analogRead(sensorPin);
 pressure = (sensorValue - sensorOffset) * 200.0 / fullScale; // convert to kPa
 pressure = pressure / 9.81; // convert to meters (assuming fresh water)
 pressure = pressure - 0.92;
 pressurearray[counter] = pressure;
 timearray[counter] = eTime;
 counter = counter + 1;
 eTime = eTime + 5;
  //mySerial.print("Depth: ");
 // mySerial.print(pressure);
 // mySerial.println(" meters");
}

static void adjustthrottle() {
  
  throttle = pressure - depthtrim;
  throttle /= target;
  throttle *= 100;
  throttle *= -1;
  throttle1 = throttle + 100;
  throttle2 = throttle1 + (throttletrim);
  throttle2 = constrain(throttle2,0,100);
  throttle2 = throttle2 * 2.25;
  if (throttle > 225) {
    throttle = 225;
  }
  setPwmDuty(throttle2);
}

void setup() {
  // put your setup code here, to run once:
  mySerial.begin(9600);
  Serial.begin(9600);
  delay(1000);
  setPwmFreq(10);
  delay(50);
  setPwmDuty(0);
  delay(50);
  setPwmEnable(PWM_ENABLE);
  delay(50);
  delay(3000);
  mySerial.println();
  mySerial.println("BETA FISH operational and ready to start");
  mySerial.println("Team #35, cougar robotics");
  mySerial.println("time is negative 2 minutes");
 calibratePressure();
 calibratePressure();
 calibratePressure();
 calibratePressure();
 calibratePressure();
 calibratePressure();
 float timer0 = 0;
 float Timer = 0;
 float t = 0;
 while (t < starttime){
   delay(1000);
   t += 1;
    mySerial.println(starttime - t);
 }
}

//Program starts here
//complete two profiles i=2

void loop() { 
  for (int i = 0; i < 2; i++) {
    mySerial.println("*********starting vertical profile*********");
    throttletrim = 0.00;
    target = 2.5;
    float timer0 = 0;
    delay(50);
   while (pressure < target) {
     CheckPressure();
     adjustthrottle();
     AdjustTrim();
     delay(50);
     Timer = Timer + 0.05;
      if (Timer >= 5) {
        Timer = 0;
       readPressure();
      }
     
    }
    timer0 = 0;
    while (timer0 <= 45) {
      CheckPressure();
      adjustthrottle();
      delay(50);
      Timer += 0.05;
      AdjustTrim();
     if (Timer >= 5) {
        Timer = 0;
         readPressure();
          timer0 += 5;
         
      }
     }
      target = 0.4;
      timer0 = 0;
    while (timer0 <= 30) {
      CheckPressure();
      adjustthrottle();
      delay(50);
      Timer += 0.05;
      AdjustTrim();
     if (Timer >= 5) {
        Timer = 0;
         readPressure();
          timer0 += 5;
      }
     }
  }
     
     int t = 1;
     int startcheck = 1;
     target = 0.40;

     while (t == 1) {  //detects surfacing and sends data
    delay(50);
    CheckPressure();
    adjustthrottle();
    AdjustTrim();
    if (pressure <= surface) {
      startcheck += 1;
      if (startcheck == 50) {
        t = 0;
      }
    } else {
      startcheck -= 1;
    }
  
    
  }
    for (int count = 0; count < counter; count = count + 1)
    {
    mySerial.println("Ranger Team 35 Cougar Robotics");
      mySerial.print("pressure in kpa ");
      mySerial.println(pressurearray[count]*10);
      mySerial.print("depth in meters ");
      mySerial.println(pressurearray[count]);
      mySerial.print("time since start ");
      mySerial.print(timearray[count] + 5);
      mySerial.println("seconds");
      mySerial.println();
    }
    
  
  mySerial.print("*******all vertical profiles complete******");   
  delay(60000);
  for (int count = 0; count < counter; count = count + 1){
    mySerial.println("Ranger Team 35 Cougar Robotics");
      mySerial.print("pressure in kpa ");
      mySerial.println(pressurearray[count]*10);
      mySerial.print("depth in meters ");
      mySerial.println(pressurearray[count]);
      mySerial.print("time since start ");
      mySerial.print(timearray[count] + 5);
      mySerial.println("seconds");
      mySerial.println();
    }
    int s = 1;
     while(s == 1) {
      s = 1;
     }
  }
 




