
#include "Genmitsu_OTA.h"

//HTTPClient http;

void checkAndUpdate(String update_url){

  HTTPClient http;
  
  // Get the firmware file from the server
   http.begin(update_url);
  int httpCode = http.GET();  
  if (httpCode == HTTP_CODE_OK) {
    int headers = http.headers();
    // Get the size of the firmware file
    int contentLength = http.getSize();
    // Perform the update
    bool canBegin = Update.begin(contentLength);
    if (canBegin) {
      WiFiClient *client_ota = http.getStreamPtr(); 
      Update.writeStream(*client_ota);
      if (Update.end()){
        ESP.restart();
      } 
    } 
  } 

  http.end();

}



