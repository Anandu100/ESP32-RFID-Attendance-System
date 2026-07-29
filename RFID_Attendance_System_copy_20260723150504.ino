#include <WiFi.h>
#include <WebServer.h>
#include <SPI.h>
#include <MFRC522.h>
#include <LittleFS.h>
#include "secrets.h"
#include "webpage.h"
#define SS_PIN 5
#define RST_PIN 22

MFRC522 rfid(SS_PIN, RST_PIN);
WebServer server(80);

String currentName="";
String currentID="";
String currentDepartment="";
String currentDesignation="";
String currentPhoto="";
String currentStatus="Waiting for RFID Card...";

unsigned long lastScanTime=0;
bool employeeVisible=false;

struct Employee{
  String uid;
  String empID;
  String name;
  String department;
  String designation;
  String photo;
};

Employee employees[]={
  {"B9 84 40 99","EMP001","Anandu","AI Department","AI Intern","/emp001.jpg"},
  {"09 50 55 B8","EMP002","Kevin","Robotics","Engineer","/emp002.jpg"}
};

const int employeeCount=sizeof(employees)/sizeof(employees[0]);

Employee* findEmployee(String uid){
  for(int i=0;i<employeeCount;i++){
    if(employees[i].uid==uid) return &employees[i];
  }
  return nullptr;
}

void handleRoot(){
  server.send_P(200,"text/html",webpage);
}

void handleEmployee(){
  String json="{";
  json+="\"name\":\""+currentName+"\",";
  json+="\"id\":\""+currentID+"\",";
  json+="\"department\":\""+currentDepartment+"\",";
  json+="\"designation\":\""+currentDesignation+"\",";
  json+="\"photo\":\""+currentPhoto+"\",";
  json+="\"status\":\""+currentStatus+"\"}";
  server.send(200,"application/json",json);
}

void setup(){
  Serial.begin(115200);
  SPI.begin();
  rfid.PCD_Init();
if (!LittleFS.begin(true)) {
        Serial.println("LittleFS Mount Failed");
        return;
    }

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid,password);
  while(WiFi.status()!=WL_CONNECTED){
    delay(500);
  }

  server.on("/",handleRoot);
  server.on("/employee",handleEmployee);
  server.on("/files", HTTP_GET, []() {
  File root = LittleFS.open("/");

  if (!root || !root.isDirectory()) {
    server.send(200, "text/plain", "Root error");
    return;
  }

  String output = "";
  File file = root.openNextFile();

  while (file) {
    output += file.name();
    output += "\n";
    file = root.openNextFile();
  }

  if (output == "")
    output = "No files found";

  server.send(200, "text/plain", output);
});
  server.on("/files", HTTP_GET, []() {

  File root = LittleFS.open("/");
  File file = root.openNextFile();

  String output = "";

  while (file) {
    output += file.name();
    output += "\n";
    file = root.openNextFile();
  }

  server.send(200, "text/plain", output);

});
  server.serveStatic("/", LittleFS, "/");
  server.begin();
}

void loop(){
  server.handleClient();

  if(employeeVisible && millis()-lastScanTime>=4000){
    currentName="";
    currentID="";
    currentDepartment="";
    currentDesignation="";
    currentPhoto="";
    currentStatus="Waiting for RFID Card...";
    employeeVisible=false;
  }

  if(!rfid.PICC_IsNewCardPresent()) return;
  if(!rfid.PICC_ReadCardSerial()) return;

  String uid="";
  for(byte i=0;i<rfid.uid.size;i++){
    if(rfid.uid.uidByte[i]<0x10) uid+="0";
    uid+=String(rfid.uid.uidByte[i],HEX);
    if(i<rfid.uid.size-1) uid+=" ";
  }
  uid.toUpperCase();

  Employee *emp=findEmployee(uid);

  if(emp){
    currentName=emp->name;
    currentID=emp->empID;
    currentDepartment=emp->department;
    currentDesignation=emp->designation;
    currentPhoto=emp->photo;
    currentStatus="Attendance Marked";
  }else{
    currentName="Unknown Card";
    currentID="-";
    currentDepartment="-";
    currentDesignation="-";
    currentPhoto="";
    currentStatus="Access Denied";
  }

  employeeVisible=true;
  lastScanTime=millis();

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
  delay(300);
}
