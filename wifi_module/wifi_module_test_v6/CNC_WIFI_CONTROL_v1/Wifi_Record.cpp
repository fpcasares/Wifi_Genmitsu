/*
#include "Wifi_Record.h"


// write the string into eeprom start from the address 0 to 35 
void writeSSID(String ssid) {
  //set all the bytes to 0
  for (int i = 0; i < 35; i++) {
    EEPROM.write(i, 0);
  }
  EEPROM.writeBytes(0, ssid.c_str(), ssid.length());
  EEPROM.commit();
}


// write the string into eeprom start from the address 50
void writePassword(String password) {
  //set all the bytes to 0
  for (int i = 50; i < 85; i++) {
    EEPROM.write(i, 0);
  }
  EEPROM.writeBytes(50, password.c_str(), password.length());
  EEPROM.commit();
}


//read the string from eeprom start from the address 0 to 35
String readSSID() {
  char ssid[35];
  int i = 0;
  while (true) {
    char c = EEPROM.read(i);
    if (c == 255 || i >= 35) {
      break;
    }
    ssid[i] = c;
    i++;
  }
  return String(ssid);
}


//read the string from eeprom start from the address 50 to 85
String readPassword() {
  char password[35];
  EEPROM.readBytes(50, password, 35);
  return String(password);
}



// read string from eeprom and match it with a string variable 
bool isSSIDMatch(String ssid) {
  return readSSID() == ssid;
}
*/

// function of writing json string into eeprom, with input parameter of address and json string
/*
void writeJson(String json) {

   for (int i = 99; i < 512; i++) {
    EEPROM.write(i, 0);
  }
  
  EEPROM.writeBytes(99, json.c_str(), json.length());
  EEPROM.commit();

}
*/
/*
void clearJson(){

   for (int i = 99; i < 412; i++) {
    EEPROM.write(i, 0);
  }
  
  EEPROM.commit();
}*/


/*
String readJson(){

  String json;
  int i = 0;
  while (true) {
    char c = EEPROM.read(99 + i);
    if (c == 255 || c == ' ' || i >= 412 || c == 0) {
      break;
    }

    json +=c;
    i++;
  }
  
  return  json;
}



void write_Wifi_List(String json){

 if(!json.isEmpty()){

  for (int i = 512; i < 1024; i++) { //1024
    EEPROM.write(i, 0);
  }
  
  EEPROM.writeBytes(512, json.c_str(), json.length());
  EEPROM.commit();

  } 

}


String read_Wifi_List(){


  String json;
  int i = 0;
  while (true) {
    char c = EEPROM.read(512 + i);
    if (c == 255 || c == 0 ||  i >= 512 ) {
      break;
    }

    json +=c;
    i++;
  }
  
  return  json;

}
*/
