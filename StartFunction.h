#define smelly_sensors      2       //氣味模組數量
#define soap_sensors        2       //洗手乳模組數量
#define PIR_sensors         2       //人流模組數量
#define Paper_Sensor        5       //廁紙模組數量
#define CO2_Sensor          1       //二氧化碳模組數量

#define Smelly_ID           50       //氣味模組ID
#define Soap_ID             12       //洗手乳模組ID
#define Pir_ID              21       //人流模組ID
#define Paper_ID            18       //廁紙模組ID
#define CO2_ID              4       //二氧化碳模組ID

#define VOC_Enable 4                //正確
#define VOC_2_Enable 5              //正確

#define DIG1 7  //Port9   (Soap1)   //正確
#define DIG2 6  //Port10  (Soap2)   //正確
#define DIG3 10 //Port11  (PIR1)    //正確
#define DIG4 8  //Port12  (PIR2)    //正確

#define ADC1 A4 //Port4   (Paper1)
#define ADC2 A3 //Port5   (Paper2)
#define ADC3 A0 //Port6   (Paper3)
#define ADC4 A2 //Port7   (Paper4)
#define ADC5 A1 //Port8   (Paper5)

String data = "";
int flag_PIR = 0;
int sensor_type_count = 0;

//************腳位設定宣告************
void SetPinMode(void){
  pinMode(VOC_Enable, OUTPUT);
  pinMode(VOC_2_Enable, OUTPUT);
  //數位腳位功能
  pinMode(DIG1, INPUT);
  pinMode(DIG2, INPUT);
  pinMode(DIG3, INPUT);
  pinMode(DIG4, INPUT);
  //類比腳位功能
  pinMode(ADC2, INPUT);
  pinMode(ADC3, INPUT);
  pinMode(ADC4, INPUT);
  pinMode(ADC5, INPUT);

  digitalWrite(VOC_Enable, HIGH); // Close NH3 Uart
  digitalWrite(VOC_2_Enable, HIGH); // Close VOC Uart
}
