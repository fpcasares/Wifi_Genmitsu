#include "GFile.h"

File dataFile;
String dir="";
unsigned int run_bytes=0;

bool check_ok(String str) { 
  if (str.indexOf("ok") != -1) {
    return true;
  }if(str.indexOf("k") != -1){
    return true;    
  }else {
    return false;
  }
}

bool check_reset(String str) {  
  if (str.indexOf("[MSG:Reset to continue]") != -1) {
    return true;
  } else {
    return false;
  }
}


bool check_limits(String str) {
  if (str.indexOf("[MSG:Check Limits]") != -1) {
    return true;
  } else {
    return false;
  }
}

/*
bool check_alarm(String str){
  
  if (str.indexOf("ALARM") != -1) {
    return true;
  } else {
    return false;
  }

  
}*/


bool check_PgmEnd(String str) {
  if (str.indexOf("[MSG:Pgm End]") != -1) {
    return true;
  } else {
    return false;
  }
}


bool check_err(String str) {
  if (str.indexOf("error") != -1) {
    return true;
  } else {
    return false;
  }
}


bool check_err9(String str) {
  if (str.indexOf("error:9") != -1) {
    return true;
  } else {
    return false;
  }
}



bool get_line2() {
  
  String data;
  run_bytes=0;
  if (dataFile) {
  
    if(dataFile.available()) {

        data = dataFile.readStringUntil('\n');
        run_bytes=data.length()+1;
        data.replace("\r", "");
        Serial2.print(data.c_str());
        Serial2.print('\n');
        return true;

    }else{

    return false;

    }
    
  } else {
    
    return false;
  }
  return false;
}


/*
unsigned int get_line3() {
  
  String data;

  if (dataFile) {
  
    if(dataFile.available()) {

        data = dataFile.readStringUntil('\n');
        data.replace("\r", "");
        delay(1);
        Serial2.print(data.c_str());
        Serial2.print('\n');
        return true;

    }else{

    return 0;

    }
    
  } else {
    
    return false;
  }
  return false;
}
*/
// 

unsigned int getFileLineCount(File dataFile) {

  if(!dataFile){

    return -1;
    
  }


  int lineCount = 0;
  char buffer[128];
  while (dataFile.available()) {
    dataFile.readBytesUntil('\n', buffer, 128);
    lineCount++;
  }

  return lineCount;
}






// function of writing json string into eeprom, with input parameter of address and json string

void writeJson(String json) {

  
 // if(!dataFile){   
    dataFile = SD.open(dir + "/run_record",FILE_WRITE);
     
  //  }  

  if (dataFile) {

    //dataFile.flush(); 
    dataFile.write((const uint8_t*) json.c_str(), json.length());
    dataFile.close();

    
  } 

}


void writePendingJson(String json){

    dataFile = SD.open(dir + "/pending_run_record",FILE_WRITE);  
 
  if (dataFile) {

    dataFile.write((const uint8_t*) json.c_str(), json.length());
    dataFile.close();

    
  } 

}

void PendingJsonCommit(){

  deleteFile(SD, "/run_record");

  renameFile(SD, "/pending_run_record", "/run_record");

}

String readJson(){

  String json;
  
    dataFile = SD.open(dir + "/run_record",FILE_READ); 

  if (dataFile) {
  
    if(dataFile.available()) {
        json = dataFile.readStringUntil('\n');
        json.replace("\n", "");
        dataFile.close();
    }
  }

  return  json;
}

void write_Wifi_List(String json){


  if(!dataFile){   
    dataFile = SD.open(dir + "/wifi_list",FILE_WRITE);
    }  

   if(dataFile) {

    dataFile.write((const uint8_t*) json.c_str(), json.length());
    dataFile.close();

   } 


 } 




String read_Wifi_List(){


  String json;

  if(!dataFile){   
    dataFile = SD.open(dir + "/wifi_list",FILE_READ);
  }  

  if (dataFile) {
  
    if(dataFile.available()) {
        json = dataFile.readStringUntil('\n');
        json.replace("\n", "");
    
    }
  dataFile.close();
  }
  return  json;

}


void renameFile(fs::FS &fs, const char * path1, const char * path2){
 
   fs.rename(path1, path2);

}



void deleteFile(fs::FS &fs, const char * path){

  fs.remove(path);

}



