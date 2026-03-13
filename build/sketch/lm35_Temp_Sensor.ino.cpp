#include <Arduino.h>
#line 1 "c:\\Users\\USER\\Desktop\\arduino_vscode\\lm35 Temperature Sensor\\lm35_Temp_Sensor.ino"

// PIN CONFIGURATION

// a,b,c,d,e,f,g
const int segmentPins[] = {13,12,11,10,9,8,7};

// decimal point
const int dpPin = 6;

// critical temperature LED pin
const int criticPin = 2;

// digit control pins
const int digPins[] = {5,4,3};

// DIGIT PATTERNS

const byte digits[10] = {
  0b00111111, //0
  0b00000110, //1
  0b01011011, //2
  0b01001111, //3
  0b01100110, //4
  0b01101101, //5
  0b01111101, //6
  0b00000111, //7
  0b01111111, //8
  0b01101111  //9
};

int voltNums[3];
float temperature;

// SETUP

#line 36 "c:\\Users\\USER\\Desktop\\arduino_vscode\\lm35 Temperature Sensor\\lm35_Temp_Sensor.ino"
void setup();
#line 50 "c:\\Users\\USER\\Desktop\\arduino_vscode\\lm35 Temperature Sensor\\lm35_Temp_Sensor.ino"
void loop();
#line 69 "c:\\Users\\USER\\Desktop\\arduino_vscode\\lm35 Temperature Sensor\\lm35_Temp_Sensor.ino"
void displayDigits();
#line 92 "c:\\Users\\USER\\Desktop\\arduino_vscode\\lm35 Temperature Sensor\\lm35_Temp_Sensor.ino"
float readVoltage();
#line 111 "c:\\Users\\USER\\Desktop\\arduino_vscode\\lm35 Temperature Sensor\\lm35_Temp_Sensor.ino"
float readTemperature();
#line 120 "c:\\Users\\USER\\Desktop\\arduino_vscode\\lm35 Temperature Sensor\\lm35_Temp_Sensor.ino"
void controlAlarm(float temp);
#line 130 "c:\\Users\\USER\\Desktop\\arduino_vscode\\lm35 Temperature Sensor\\lm35_Temp_Sensor.ino"
float temperatureToVoltage(float temp);
#line 143 "c:\\Users\\USER\\Desktop\\arduino_vscode\\lm35 Temperature Sensor\\lm35_Temp_Sensor.ino"
void showSegments(byte pattern);
#line 36 "c:\\Users\\USER\\Desktop\\arduino_vscode\\lm35 Temperature Sensor\\lm35_Temp_Sensor.ino"
void setup() {

  for(int i=0;i<3;i++)
    pinMode(digPins[i],OUTPUT);

  for(int i=0;i<7;i++)
    pinMode(segmentPins[i],OUTPUT);

  pinMode(dpPin,OUTPUT);
  pinMode(criticPin,OUTPUT);
}

// MAIN LOOP

void loop() {

  temperature = readTemperature();

  controlAlarm(temperature);

  float displayVoltage = temperatureToVoltage(temperature);

  int voltDisplay = displayVoltage * 1000;

  voltNums[0] = voltDisplay / 1000;
  voltNums[1] = (voltDisplay / 100) % 10;
  voltNums[2] = (voltDisplay / 10) % 10;

  displayDigits();
}

// MULTIPLEX DISPLAY

void displayDigits(){

  for(int i=0;i<3;i++){

    digitalWrite(digPins[i],LOW);

    byte pattern = digits[voltNums[i]];

    if(i == 0)
      digitalWrite(dpPin,HIGH);
    else
      digitalWrite(dpPin,LOW);

    showSegments(pattern);

    delay(4);

    digitalWrite(digPins[i],HIGH);
  }
}

// STABLE VOLTAGE READING

float readVoltage(){

  long sum = 0;

  for(int i=0;i<20;i++){
    sum += analogRead(A0);
    delayMicroseconds(200);
  }

  float avg = sum / 20.0;

  float voltage = avg * 5.0 / 1023.0;

  return voltage;
}

// TEMPERATURE CALCULATION
// amplifier gain = 5

float readTemperature(){

  float temp = readVoltage() * 20.0;

  return temp;
}

// LED ALARM CONTROL

void controlAlarm(float temp){

  if(temp >= 45.1)
    digitalWrite(criticPin,HIGH);
  else
    digitalWrite(criticPin,LOW);
}

// TEMPERATURE → VOLTAGE SCALE

float temperatureToVoltage(float temp){

  if(temp < 0)
    return 0.0;

  if(temp > 100)
    return 5.0;

  return (temp / 100.0) * 5.0;
}

// SEGMENT CONTROL

void showSegments(byte pattern){

  for(int i=0;i<7;i++){

    bool state = pattern & (1 << i);

    digitalWrite(segmentPins[i], state ? HIGH : LOW);
  }
}
