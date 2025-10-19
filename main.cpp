//Add thư viện
#include <WiFi.h>
#include <Firebase_ESP_Client.h>
#include "addons/TokenHelper.h"
#include "addons/RTDBHelper.h"

//Cấu hình WiFi
#define WIFI_SSID "Thanh"
#define WIFI_PASSWORD "password"

//Cấu hình Firebase
#define DATABASE_URL "https://demo2-58e1a-default-rtdb.firebaseio.com/"
#define DATABASE_SECRET "Sc8dKBcrRQNHoaKj4pLQtg743ffNOCOKJldMk1Zj"

//Khai báo biến Firebase
FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig config;

//Setup
void setup(){
  Serial.begin(9600);

  //Kết nối WiFi
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Đang kết nối WiFi");
  while(WiFi.status() != WL_CONNECTED){
    Serial.print(".");
    delay(300);
  }
  Serial.println();
  Serial.print("Đã kết nối với IP: ");
  Serial.println(WiFi.localIP());

  //Cấu hình Firebase
  config.database_url = DATABASE_URL;
  config.signer.tokens.legacy_token = DATABASE_SECRET;
  Firebase.reconnectNetwork(true);
  Firebase.begin(&config, &auth);
  Serial.println("Firebase connected!");

  //Ghi dữ liệu lên Firebase theo các kiểu dữ liệU
  Firebase.RTDB.setString(&fbdo, "/DangKySinhVien/sv1/ten","Truong Van Minh");//ghi chuỗi
  Firebase.RTDB.setInt(&fbdo, "/DangKySinhVien/sv1/mssv",22138060);
  Firebase.RTDB.setFloat(&fbdo,"/DangKySinhVien/sv1/GPA",3.0);
  Firebase.RTDB.setDouble(&fbdo,"/DangKySinhVien/sv1/diem_trung_binh",8.0);
  Firebase.RTDB.setBool(&fbdo,"/DangKySinhVien/sv1/Ban_la_Nam",true);
  
  //Ghi dữ liệu lên Firebase dạng JSON
  FirebaseJson json;
  json.set("ten","Phạm Bá Lê Gia Bảo");
  json.set("mssv",22138008);
  json.set("GPA",3.0);
  json.set("diem_trung_binh",8.0);
  json.set("Ban_la_Nam",true);
  Firebase.RTDB.setJSON(&fbdo,"/DangKySinhVien/sv2",&json);
}
void loop(){

}
