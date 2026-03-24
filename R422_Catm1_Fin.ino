//#include <wdt_samd21.h>
#include <MKRNB.h>
#include <ArduinoHttpClient.h>
#include <Wire.h>

#define uint unsigned int
#define Small_5ppm Serial1

#define Sensor_Scan_Time 1000
#define Pir 150

extern "C" char* dtostrf(double val, signed char width, unsigned char prec, char* s);
extern "C" char* sbrk(int i);

unsigned long myTime;c:\Users\使用者\Desktop\R422_Catm1_Fin\R422_Catm1_Fin\Senser.h c:\Users\使用者\Desktop\R422_Catm1_Fin\R422_Catm1_Fin\StartFunction.h
unsigned long Pir_Time;
unsigned long Upload_Time;

int Pir_Scan_Time = 0;
int Timer = 0, PIR_Timer = 0;
unsigned int flag_Update;
unsigned int upload_time;
byte upload_flag = 0;

bool flag_upload_first = 1;
#include "StartFunction.h"
#include "Senser.h"
#include "Connect.h"

void setup() {
  Small_5ppm.begin(9600); //Small_5PPM
  SerialUSB.begin(115200);
  SetPinMode();

  myTime = millis();
  Pir_Time = millis();
  Upload_Time = millis();
  
  if(PIR_sensors == 3){ Pir_Scan_Time = 2; }
  else if(PIR_sensors == 2){ Pir_Scan_Time = 3; }
  else if(PIR_sensors == 1){ Pir_Scan_Time = 6; }

  for(uint8_t i=0; i <= 5; i++){
    dataRead(i);
    data_print();
    delay(500);
  }
  
  //啟用模組上傳功能
  SARA_Enable();

  //網路註冊
  Online_Registration();
  
  //wdt_init(WDT_CONFIG_PER_8K);
  if (smelly_sensors > 0) sensor_type_count++;
  if (soap_sensors   > 0) sensor_type_count++;
  if (PIR_sensors    > 0) sensor_type_count++;
  if (Paper_Sensor   > 0) sensor_type_count++;
  if (CO2_Sensor     > 0) sensor_type_count++;

  switch(sensor_type_count){
    case 5: upload_time = 60; break;
    case 4: upload_time = 75; break;
    case 3: upload_time = 100; break;
    case 2: upload_time = 150; break;
    case 1: upload_time = 300; break;
    default: upload_time = 999999; break;
  }
}

void loop() {
  //wdt_reset();
  if(millis() > Pir_Time + Pir){
    Pir_Time = millis();
    PIR_Timer++;
    if(PIR_Timer % Pir_Scan_Time == 0){
      people_count();      
    }
  }
  if(connected == true && flag_upload_first == 1){
    if(smelly_sensors != 0){
      SerialUSB.println("(Smelly) Uploading...");
      data_update("Smelly", Smelly_ID, ICA_Smelly, smelly_sensors);
      delay(5000);
    } 

    if(PIR_sensors != 0){
      for(int i = 0; i < PIR_sensors; i++){
        SerialUSB.println("(PIR) Uploading...");
        data_update_PIR("humantraffic", (Pir_ID + i), ICA_PIR[i]);
        ICA_PIR[i] = 0;
        delay(5000);
      }
    }
    if (soap_sensors != 0) {
      SerialUSB.println("(Soap) Uploading...");
      data_update_Soap("handlotion", Soap_ID, ICA_Soap, soap_sensors);
      delay(5000);
    }     
    if (Paper_Sensor != 0) {
      SerialUSB.println("(Paper) Uploading...");
      data_update("Toiletpaper", Paper_ID, ICA_Paper, Paper_Sensor);
      delay(5000);
    }  
    if (CO2_Sensor != 0) {
      SerialUSB.println("(CO2) Uploading...");
      data_update_CO2("humidity", CO2_ID, ICA_CO2, CO2_Sensor);
      delay(5000);
    } 
  }
  else if(connected == true){
    if (millis() > myTime + Sensor_Scan_Time) {
      myTime = millis();
      dataRead(Timer);
      data_print();
  
      if(Timer % upload_time == 0){
        switch (upload_flag) {
          case 0: 
            if(smelly_sensors != 0){
              SerialUSB.println("(Smelly) Uploading...");
              data_update("Smelly", Smelly_ID, ICA_Smelly, smelly_sensors);
              //count_time = 0;
            } 
          break;
          case 1:   
            if(PIR_sensors != 0){
              for(int i = 0; i < PIR_sensors; i++){
                SerialUSB.println("(PIR) Uploading...");
                data_update_PIR("humantraffic", (Pir_ID + i), ICA_PIR[i]);
                ICA_PIR[i] = 0;
                //count_time = 0;
              }
            } 
          break;
          case 2:   
            if (soap_sensors != 0) {
              SerialUSB.println("(Soap) Uploading...");
              data_update_Soap("handlotion", Soap_ID, ICA_Soap, soap_sensors);
              //count_time = 0;
            } 
          break;
          case 3:   
            if (Paper_Sensor != 0) {
              SerialUSB.println("(Paper) Uploading...");
              data_update("Toiletpaper", Paper_ID, ICA_Paper, Paper_Sensor);
              //count_time = 0;
            } 
          break;
          case 4:   
            if (CO2_Sensor != 0) {
              SerialUSB.println("(CO2) Uploading...");
              data_update_CO2("humidity", CO2_ID, ICA_CO2, CO2_Sensor);
              //count_time = 0;
            } 
          break;
        }
        upload_flag = (upload_flag + 1) % upload_time;      
      }
      
      Timer++;
    }    
  }
}
