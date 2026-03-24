uint8_t detect1 = 0;

//Sensor數據讀取暫存
float ICA_Smelly[2] ={0, 0}; 
float ICA_Paper[5] ={0, 0, 0, 0, 0}; 
int ICA_PIR[3] = {0, 0, 0};
int ICA_Soap[3] = {0, 0, 0};
float ICA_CO2;

float Temp_VOC;
float Temp_Temperature;
float Temp_Humidity;

float Temp_VOC_2;
float Temp_Temperature_2;
float Temp_Humidity_2;


//給皂感測
int sensor_soap(int Sensor) {
  int soap = 0;
  // 判斷感測腳位
  switch(Sensor){
    case 0: detect1 = digitalRead(DIG1); break;  
    case 1: detect1 = digitalRead(DIG2); break;  
    case 2: detect1 = digitalRead(DIG3); break;  
    default: break;  
  }

  // 判斷是否達到給皂觸發門檻
  if (detect1 == 1) {
    soap = 1;
  } else {
    soap = 0;
  }
  return soap;
}
//廁紙模組感測
float sensor_paper(uint8_t Sensor){
  unsigned int paper_detect = 0;
  float distance;
  float v = 0;
  float real_distance = 0;
  for(uint8_t i = 0; i < 100; i++){
    switch(Sensor){
      case 0: paper_detect += analogRead(ADC1); break;  
      case 1: paper_detect += analogRead(ADC2); break; 
      case 2: paper_detect += analogRead(ADC3); break; 
      case 3: paper_detect += analogRead(ADC4); break; 
      case 4: paper_detect += analogRead(ADC5); break; 
      default: break;
    }  
  }
  distance = paper_detect / 100;
  v = (6762 / (distance - 9));
  real_distance = 0.00000708931978211924 * pow(v, 3) 
                - 0.00147196166861904 * pow(v, 2) 
                + 0.314880423355999 * pow(v, 1) 
                - 1.67262058046792;
                
  return real_distance;
}

void read_small_5ppm_1(){
   byte cmd_5[] = {0xFF, 0x01, 0x87, 0x00, 0x00, 0x00, 0x00, 0x00, 0x78}; //5ppm
   Small_5ppm.write(cmd_5, sizeof(cmd_5));
   delay(200);

   if (Small_5ppm.available() >= 13) {
    byte response[13];
    Small_5ppm.readBytes(response, 13);

    if (response[0] == 0xFF && response[1] == 0x87) {
      int gas_ppb = (response[6] << 8) | response[7];
      Temp_VOC = gas_ppb / 1000.0;
      int16_t raw_temp = (response[8] << 8) | response[9];
      Temp_Temperature = raw_temp / 100.0;
      uint16_t raw_hum = (response[10] << 8) | response[11];
      Temp_Humidity = raw_hum / 100.0;
    }
  }
}

void read_small_5ppm_2(){
   byte cmd_5[] = {0xFF, 0x01, 0x87, 0x00, 0x00, 0x00, 0x00, 0x00, 0x78}; //5ppm
   Small_5ppm.write(cmd_5, sizeof(cmd_5));
   delay(200);

   if (Small_5ppm.available() >= 13) {
    byte response[13];
    Small_5ppm.readBytes(response, 13);

    if (response[0] == 0xFF && response[1] == 0x87) {
      int gas_ppb = (response[6] << 8) | response[7];
      Temp_VOC_2 = gas_ppb / 1000.0;
      int16_t raw_temp = (response[8] << 8) | response[9];
      Temp_Temperature_2 = raw_temp / 100.0;
      uint16_t raw_hum = (response[10] << 8) | response[11];
      Temp_Humidity_2 = raw_hum / 100.0;
    }
  }
}

//************數值讀取函數************
void dataRead(uint8_t count_time){
  if (smelly_sensors == 1) {
    digitalWrite(VOC_Enable, LOW);
    digitalWrite(VOC_2_Enable, HIGH);
    delay(200);
    read_small_5ppm_1();
    ICA_Smelly[0] = Temp_VOC;
  }
  else if(smelly_sensors == 2){
    if(count_time % 2 == 0){
      digitalWrite(VOC_Enable, LOW);
      digitalWrite(VOC_2_Enable, HIGH);
      delay(200);
      read_small_5ppm_1();
      ICA_Smelly[0] = Temp_VOC;
    }
    else{
      digitalWrite(VOC_Enable, HIGH);
      digitalWrite(VOC_2_Enable, LOW);
      delay(200);
      read_small_5ppm_2();
      ICA_Smelly[1] = Temp_VOC_2;
    }  
  }
  
  if (soap_sensors == 1) {
    ICA_Soap[0] = sensor_soap(0);
  }
  else if (soap_sensors == 2) {
    ICA_Soap[0] = sensor_soap(0);
    ICA_Soap[1] = sensor_soap(1);
  }
  /*else if (soap_sensors == 3) {
    ICA_Soap[0] = sensor_soap(0);
    ICA_Soap[1] = sensor_soap(1);
    ICA_Soap[2] = sensor_soap(2);
  }*/
  if(Paper_Sensor != 0){
    for(uint8_t i = 0; i < Paper_Sensor; i++){
      ICA_Paper[i] = sensor_paper(i);
    }  
  }
  
}

//人流模組感測器讀取block,輪詢總時間3秒
void people_count(){
  if (PIR_sensors != 0) {
    uint8_t Pir1_Temp = 0;
    uint8_t Pir2_Temp = 0;
    uint8_t Pir3_Temp = 0;
    
    if(flag_PIR >= PIR_sensors){ flag_PIR = 0; }
    else{ flag_PIR = flag_PIR + 1; }
    
    /*if(flag_PIR == 2){
      Pir3_Temp = digitalRead(7);
      ICA_PIR[2] = ICA_PIR[2] + Pir3_Temp;
    }
    else */
    if(flag_PIR == 1){
      Pir2_Temp = digitalRead(DIG4);
      ICA_PIR[1] = ICA_PIR[1] + Pir2_Temp;
      }
    else if(flag_PIR == 0){
      Pir1_Temp = digitalRead(DIG3);
      ICA_PIR[0] = ICA_PIR[0] + Pir1_Temp;
    }
  }
}

void data_print() {
  // 氣味感測
  if (smelly_sensors != 0) {
    SerialUSB.print("NH3 Data(ppm): ");
    for (int i = 0; i < smelly_sensors; i++) {
      SerialUSB.print("NH3_" + String(i + 1) + ": " + String(ICA_Smelly[i]) + ", ");
    }
    
    SerialUSB.println();
  }

  if (soap_sensors != 0) {
    SerialUSB.print("Soap status: ");
    for (int i = 0; i < soap_sensors; i++) {
      SerialUSB.print("Soap_" + String(i + 1) + ": " + String(ICA_Soap[i]) + ", ");
    }
    SerialUSB.println();
  }

  if (PIR_sensors != 0) {
    SerialUSB.print("PIR Count: ");
    for (int i = 0; i < PIR_sensors; i++) {
      SerialUSB.print("PIR_" + String(i + 1) + ": " + String(ICA_PIR[i]) + ", ");
    }
    SerialUSB.println();
  }
  if (Paper_Sensor != 0) {
    SerialUSB.print("Paper Distance(cm): ");
    for (int i = 0; i < Paper_Sensor; i++) {
      SerialUSB.print("Paper_" + String(i + 1) + ": " + String(ICA_Paper[i]) + ", ");
    }
    SerialUSB.println();
  }

  SerialUSB.println();
  SerialUSB.println("************************************");
  SerialUSB.println();
}
