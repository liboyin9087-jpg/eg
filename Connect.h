const char PIN[] = "";//SIM卡密碼(若無則空白)
const char APN[] = ""; //讓模組自行找尋APN
const char server[] = "68.183.176.88";
const int port = 80;
const String api = "/Testzone/";
//const String api = "/Enpa/";
//const String path = "/Testzone/Smelly.php?id=48&at=1&data=";


NB nbAccess(true);
GPRS gprs;
NBClient client;
HttpClient http(client, server, port);

unsigned int flag_update_count;
bool connected;
void Send_data_to_Server(String path) {
  if (!client.connected()) {
    client.stop(); // 重置連線狀態
  }
  http.get(path);

  int statusCode = http.responseStatusCode();
  String response = http.responseBody();

  SerialUSB.print("狀態碼: ");
  SerialUSB.println(statusCode);
  SerialUSB.print("回應內容: ");
  SerialUSB.println(response);
  client.stop();
}

void SARA_Enable(){
  pinMode(SARA_PWR_ON, OUTPUT);
  digitalWrite(SARA_PWR_ON, HIGH);
  delay(200);
  digitalWrite(SARA_PWR_ON, LOW);
  delay(1500);
}

void Online_Registration(){
  connected = false;
  while (!connected) {
    SerialUSB.println("連線中...");
    if (nbAccess.begin(PIN, APN) == NB_READY && gprs.attachGPRS() == GPRS_READY) {
      connected = true;
    } else {
      delay(3000);
    }
  }
  connected = true;
  SerialUSB.println("已成功註網");
}

void data_update(String local, int id, float data[], int mount) {
  char buffer[256];
  snprintf(buffer, sizeof(buffer), "%s%s.php?&id=%d&at=%d&data=", api.c_str(), local.c_str(), id, mount);

  for (int i = 0; i < mount; i++) {
    char numBuf[12];
    dtostrf(data[i], 6, 2, numBuf);  // 會產生有前導空白的字串
    char* trimmed = numBuf;
    while (*trimmed == ' ') trimmed++;  // 去除前導空格
    strcat(buffer, trimmed);
    if (i != mount - 1) strcat(buffer, "/");
  }

  SerialUSB.println(buffer);
  Send_data_to_Server(buffer);
}

void data_update_CO2(String local, int id, float data, int mount) {
  char buffer[256];
  snprintf(buffer, sizeof(buffer), "%s%s.php?&id=%d&at=%d&data=", api.c_str(), local.c_str(), id, mount);

  SerialUSB.println(buffer);
  Send_data_to_Server(buffer);
}

void data_update_Soap(String local, int id, int data[], int mount) {
  char buffer[256];
  snprintf(buffer, sizeof(buffer), "%s%s.php?&id=%d&at=%d&data=", api.c_str(), local.c_str(), id, mount);

  for (int i = 0; i < mount; i++) {
    char numBuf[8];
    itoa(data[i], numBuf, 10);
    strcat(buffer, numBuf);
    if (i != mount - 1) strcat(buffer, "/");
  }

  SerialUSB.println(buffer);
  Send_data_to_Server(buffer);
}


void data_update_PIR(String local, int id, int data) {
  char buffer[128];
  snprintf(buffer, sizeof(buffer), "%s%s.php?&id=%d&data=%d", api.c_str(), local.c_str(), id, data);

  SerialUSB.println(buffer);
  Send_data_to_Server(buffer);
}
