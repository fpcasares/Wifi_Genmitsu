#include "SainSmartCommand.h"


 String wifi_list; 
 StaticJsonDocument<128> command_mssag;
 StaticJsonDocument<256>  response;
 WiFiClient client;
 char json_flag=0;
 char file_flag=0;
 bool run_end_flag=1;
 int run_state=stop_run;
 AsyncUDP udp;
 unsigned long start_time;  
 unsigned long run_time_record=0;
 unsigned int progress_count=0;
 unsigned int total_gsize=0;
 bool success=false;
 String grbl_msg;
 unsigned int data_recevied=0;
 unsigned int predict_time=0;
 String fname;
 String last_return;
 String file_trans_rst;
 bool lan_conn=false;
 String file_size;
 unsigned int file_bytes=0;
 unsigned char client_search=0;
 bool wifi_connect_processing=false;
 bool network_settings=false;
 String host_ip;
 String host_mac;
 String run_record_json; 
 String sta_ssid;
 String sta_password;
 bool sd_card=false; 
 String h_mac_short;
 String machine_name;
 String feed_percentage;
 bool app_send_file=false;
 unsigned int progress_bytes=0;
 bool pc_running_code=false;
 bool app_gcode_sent=false;
 //bool cloud_mode=false;
 //S tring  remote_ip;
 //int remote_port;
 //String  code;

 Preferences preferences;



 void turn_light_on(){   
  
 setConnectLED(true);
 client.println("{\"cmd\":\"lgo\",\"rst\":\"success\"}");

 }

 void turn_light_off(){

 setConnectLED(false);
 client.println("{\"cmd\":\"lgf\",\"rst\":\"success\"}");

 }

//******** 针对113 NO ROUTE报错无法解决的问题，接收UDP命令，重新连接路由器以缓解该问题

void udp_cmd(AsyncUDPPacket packet){
  
       String dataStr((char*)packet.data());
         
        if(dataStr.indexOf(host_ip) != -1){

           if (dataStr.indexOf("wa") != -1) {
             
             WiFi.disconnect();
             connect_stored_wifi(3000);

             if(!lan_conn){
              connect_stored_wifi(3000);
               }

           }/*else if(dataStr.indexOf("sr") != -1){
               
              command_process(dataStr);

           }*/

        }
      
}


// 重连局域网wifi 
void connect_stored_wifi(unsigned long timeout){

  if(sta_ssid==""){
    read_wifi_profit();
  }

  if(sta_ssid!=""){
    WiFi.begin(sta_ssid.c_str(), sta_password.c_str());
    wifi_connect_processing=true;
    wait4sta_connected(timeout);
  }

}



//****************** 发起wifi连接后等待
bool wait4sta_connected(unsigned long timeout){

unsigned long currentMillis = millis();

    while(WiFi.status()!=WL_CONNECTED){

      if((millis()-currentMillis)>timeout){
         break;
        }

      }      
    
    if(WiFi.status()!=WL_CONNECTED){
        WiFi.disconnect();
        return false;
      }
      

    setWIFILED(HIGH);
    lan_conn=true;
    wifi_connect_processing=false;
    return true;

}


//******** G码文件接收过程函数 ，每次调用，将tcp buffer中所有数据写入SD卡，由LOOP循环调动*********//
 char gfile_from_client(){  

 char c=client.read();
  
   if(c=='{'){  // 识别buffer中首个字符串是否为json开头，若是则暂停接收文件，进入LOOP获取完整JSON并执行
   json_flag=1;
   return c; 
   }
  
  // 读取BUFFER中的数据，若包含'{'，则仅获取{之前的数据
  int size= client.available();
  uint8_t data[size+1]= {0};
  //uint8_t* data = new uint8_t[size+1]();
  data[0]=c;  
  size = client.readBytesUntil('{', data+1, size);
  //size = client.readBytes(data+1, size);

  size = size+1;
  //  数据写入SD卡并向APP返回接收进度
 if(size>0){
 dataFile.write((const uint8_t*) data,size);

 data_recevied=data_recevied+size;
 if(client.println("{\"cmd\":\"ft\",\"prog\":"+String(data_recevied)+"}\n")==0){

 if(client.connected()){
    dataFile.close();
    client.stop();
  }
 }
 
 }
 //delete[] data;
 return NULL;

}

/*
void pending_file_commit(){

  deleteFile(SD, "/gcode");
  String path1="/"+fname;
  renameFile(SD, path1.c_str(), "/gcode");

}*/


void pending_file_commit(){

String pending_file_path=dir +"/pending_"+fname;

String file_path="/"+fname;

  if(!SD.exists(file_path.c_str())){
    
   // deleteFile(SD,file_path.c_str());
    renameFile(SD,pending_file_path.c_str(), file_path.c_str());
    
  }else{

    deleteFile(SD,file_path.c_str());
    renameFile(SD,pending_file_path.c_str(), file_path.c_str());
    //deleteFile(SD,file_path.c_str());
  
  }


}

void return_firmware_vs(){

client.print(firmware_vs);

}

void get_last(){

if(last_return!=""){

    client.println(last_return);

}

}


void tcp_disconnect(WiFiEvent_t event){

  network_settings=false; 
  if(client.connected()){
    client.stop();
  }
  
}


void network_setting(WiFiEvent_t event){

  network_settings=true; 
 // client.stop();
  
}

//********** 联网成功中断操作，联网成功后将IP地址作为UDP信息广播************//
void lan_wifi_conn(WiFiEvent_t event){ 

  lan_conn=true;
  host_ip=WiFi.localIP().toString();
  host_mac=WiFi.macAddress(); 
  wifi_connect_processing=false;
  setWIFILED(HIGH); 
  udp.close();
  udp.listen(1233);//1234  
  udp.onPacket(udp_cmd); // 使用UDP命令wifi板进行终止文件操作/重连wifi网络

}


void connected_return(){
  
  char rst[120];
  response["cmd"] = "cn";
  response["rst"]="success";
  response["ip"] = WiFi.localIP().toString(); //WiFi.localIP().toString(); 
  response["port"] = "10086"; 
  response["wifi"]= WiFi.SSID();  
  serializeJson(response,rst); 
  client.write(rst,strlen(rst));
  response.clear();

}


//********** 网络断开中断操作，wifi灯闪烁************//
void lan_wifi_disconn(WiFiEvent_t event){
  
  lan_conn=false;

  if(!wifi_connect_processing){
  
   connect_stored_wifi(3500);

  }else{

    wifi_connect_processing=false;
  }
   udp.close();

}



String millis_to_seconds(unsigned long value) {
  char buf[10];
  sprintf(buf, "%d", value / 1000);
  return String(buf);
}

//**********保存上一行G码执行结果,在LOOP中循环调用*************//
void set_grbl_msg(String message){

     if(message.length()!= 0){
          grbl_msg=message;
         }

}

String get_grbl_msg(){

String rst=grbl_msg;
grbl_msg="";
return rst;

}


//***********机器ip信息进行UDP广播*************//
void device_info_udp(){

char udp_pack[100];

  if(WiFi.status()==WL_CONNECTED){

    response["ip"] = host_ip;//WiFi.localIP().toString(); 
    response["port"] =  "10086"; 
    response["name"]= machine_name;//"grbl";// machine_name;//"grbl_";
    response["uuid"] = host_mac;//WiFi.macAddress();
    
    serializeJson(response,udp_pack);  

    //udp.broadcast(udp_pack);
    udp.writeTo((uint8_t*) udp_pack, strlen(udp_pack), IPAddress(255,255,255,255), 1234);
    memset(udp_pack,'\0',100);
    response.clear();  

    }

}

/*
void device_info_udp_rm(){

    char udp_pack[100];
    IPAddress ip;
    
    if(remote_ip.length()>0){

    response["code"] =  code; 
    response["name"]= machine_name;//"grbl";// machine_name;//"grbl_";
    response["uuid"] = host_mac;//WiFi.macAddress();
    
    serializeJson(response,udp_pack);    
    udp.writeTo((uint8_t*)udp_pack, strlen(udp_pack), ip.fromString(remote_ip), remote_port);
    response.clear();

    }

}*/

//*********** 返回G码执行进度 ***********//
/*
void return_progress(unsigned int progress_c,unsigned int total_gsize){

  run_time_record = run_time_record + millis()- start_time; 
  start_time=millis();

  if(client.connected()){
    
  String progress_json ="{\"cmd\":\"be\",\"fname\":\""+fname+"\",\"progress\":\""+String(progress_c)+"\",\"total\":\""+String(total_gsize)+"\",\"time\":\""+String(millis_to_seconds(run_time_record))+"\",\"prt\":"+String(predict_time)+",\"size\":\""+file_size+"\"}";
  client.println(progress_json);

  }

 last_return="{\"cmd\":\"po\",\"fname\":\""+fname+"\",\"progress\":\""+String(progress_c)+"\",\"total\":\""+String(total_gsize)+"\",\"time\":\""+String(millis_to_seconds(run_time_record))+"\",\"prt\":"+String(predict_time)+",\"size\":\""+file_size+"\"}";


}
*/
//*********** 返回G码执行进度 ***********// 20240430

void return_progress(){

  run_time_record = run_time_record + millis()- start_time; 
  start_time=millis();
  //unsigned int progress_c=0;
  String progress_json;

  if(total_gsize!=NULL){

   progress_json ="{\"cmd\":\"be\",\"fname\":\""+fname+"\",\"progress\":\""+String(progress_count)+"\",\"total\":\""+String(total_gsize)+"\",\"time\":\""+String(millis_to_seconds(run_time_record))+"\",\"prt\":"+String(predict_time)+",\"bytes\":\""+file_size+"\"}";
   last_return="{\"cmd\":\"po\",\"fname\":\""+fname+"\",\"progress\":\""+String(progress_count)+"\",\"total\":\""+String(total_gsize)+"\",\"time\":\""+String(millis_to_seconds(run_time_record))+"\",\"prt\":"+String(predict_time)+",\"bytes\":\""+file_size+"\"}";

    
  }else{

   progress_json ="{\"cmd\":\"be\",\"fname\":\""+fname+"\",\"progress\":\""+String(progress_count)+"\",\"total\":\"\",\"time\":\""+String(millis_to_seconds(run_time_record))+"\",\"prt\":0,\"bytes\":\""+file_size+"\"}";
   last_return="{\"cmd\":\"po\",\"fname\":\""+fname+"\",\"progress\":\""+String(progress_count)+"\",\"total\":\"\",\"time\":\""+String(millis_to_seconds(run_time_record))+"\",\"prt\":0,\"bytes\":\""+file_size+"\"}";

  }

  if(client.connected()){
  client.println(progress_json);
  }



}



//****************** 联网操作******************//
bool do_wifi_connect(JsonDocument& command){   
  
                      int count=0;
                      String ssid  = command["ssid"]; // 获取wifi名称
                      String password =  command["pwd"]; //获取wifi密码
                      Serial.println(ssid);
                      Serial.println(password);
                      command.clear();
                      wifi_connect_processing=true;
                      WiFi.disconnect();
                      WiFi.begin(ssid.c_str(), password.c_str()); 

                      wifi_connect_processing=true;
                      bool rst=wait4sta_connected(7000);

                      if(rst){
                      sta_ssid=ssid ;
                      sta_password=password;

                     // if(run_end_flag){

                      write_wifi_profit(ssid,password);  // 使用NVS保存wifi密码
                      
                      //writeSSID(ssid);//将wifi名称记录在sd卡
                      //writePassword(password);//将wifi密码记录在sd卡

                     // }

                      
                      return true;
                      }

                      wifi_connect_processing=true;
                      connect_stored_wifi(3000);
                      return false;

           }


//扫描附近wifi
String do_list(){

  int n = WiFi.scanNetworks();
  int ct=0;
     
  while(n == 0){
    delay(15);
    n = WiFi.scanNetworks();
    ct++;
    if(ct>10){
     break;      
    }
    }
    
    if(n==0){return String("");}
    if(n>16){n=16;}
    wifi_list = "{\"cmd\":\"ls\",\"wifi_list\":\"";

   
    for (int i = 0; i < n; ++i) { 
      if (i != 0) {
        wifi_list += ",";
      }
      wifi_list += WiFi.SSID(i);
    }
    wifi_list += "\"}\n";

   return wifi_list;

}


//发送wifi列表
void send_list(){

  if(wifi_list==""){

   wifi_list=read_Wifi_List();
  
  }

    client.println(wifi_list);

}



bool do_file_transmission(JsonDocument& command){

data_recevied=0;    // 变量初始化，用于记录已接收字节数
file_flag=1;        // 文件传输状态flag
String json;        // 
String file_name=command["fname"];
fname=file_name;
command["cmd"]="rr"; // json对象的cmd key设为rr，用于后续APP查询
unsigned int t_bytes=command["bytes"];  // 获取json对象中的bytes key，文件字节大小
file_bytes=t_bytes;  // file_bytes变量，用于对比接收文件是否完整
serializeJson(command, json); //将json内容转换为字符串

// SD卡重新初始化，用于模拟热插拔
SD.end();
if(!SD.begin(5)){
  client.println("{\"cmd\":\"ft\",\"rst\":\"failure\"}");
  return false;
  }
  
sd_card=true;  

delay(15);
client.println("{\"cmd\":\"ft\",\"rst\":\"success\"}"); // 返回成功信息
writePendingJson(json);

if (!dataFile) {  //启动文件流

dataFile = SD.open(dir +"/pending_"+fname, FILE_WRITE);
//dataFile = SD.open(dir +"/gcode", FILE_WRITE);

}

return true;

}



void end_file_transmission(){ 


if(file_flag){
dataFile.close(); // 关闭文件流
}


if(!file_flag){

if(file_trans_rst==""){

  file_trans_rst="{\"cmd\":\"fe\",\"rst\":\"success\"}";

}

client.println(file_trans_rst);
file_trans_rst="";
return;

}

if((data_recevied==file_bytes)&&(data_recevied)){  //校验已接收文件大小与APP发送的文件发小


pending_file_commit();
PendingJsonCommit();
file_flag=0;     // 文件传输状态flag
file_trans_rst="{\"cmd\":\"fe\",\"rst\":\"success\"}"; 
client.println(file_trans_rst);
run_record_json="";
  
}else{
  
file_flag=0;     // 文件传输状态flag
String File2Delete="/"+fname;
deleteFile(SD,File2Delete.c_str());
file_trans_rst="{\"cmd\":\"fe\",\"rst\":\"failure\"}";


client.println(file_trans_rst);


if(client.available()){

int buffer_size= client.available();
char buffer[buffer_size];
client.readBytes(buffer, buffer_size);

}

}

}


void do_end_run(){

run_state=stop_run; // G码执行状态设为停止运行
run_end_flag=1;     // 状态标识设为G码已结束运行
success=false;      // 停止向GRBL写入G码文件余下内容
dataFile.close();   // 关闭文件流

//progress_count=1;  // G码运行counting参数初始化
progress_count=0;  // G码运行counting参数初始化
total_gsize=0;     // G码运行目标行数初始化
Serial2.write(24); // grbl重启命令
Serial2.write(126); 

String result = "{\"cmd\":\"ed\",\"rst\":\"success\"}";
//last_return=result;   
grbl_msg="";
client.println(result); //返回成功结束运行信息
run_record_json="";


}


void do_begin_run(String filename){ // 开始执行G码

//StaticJsonDocument<768> record_doc;  // JSON对象
//DynamicJsonDocument record_doc(2048);
DynamicJsonDocument record_doc(2048);

start_time=millis(); // 运行计时
run_state=run;       // 当前状态改为run
run_end_flag=0;      // 标识是否处于执行G码的状态
//progress_count=1;    // G码运行counting参数初始化
run_time_record=0;   // 累计运行时间初始化
run_record_json = readJson(); // 读取文件属性信息
deserializeJson(record_doc, run_record_json); //字符串转为JSON对象
//run_record_json.clear();

String name=record_doc["fname"];     //获取文件名 
String result="{\"cmd\":\"be\",\"rst\":\"failure\"}";
if(filename==name){

app_send_file=true;
fname=name; 
total_gsize = record_doc["lines"];   // 获取目标行数
predict_time = record_doc["prt"];    // 获取预估运行时间
String size_str=record_doc["size"];  // 获取文件大小(kb,mb)
file_size=size_str; 
//progress_count=1;    // G码运行counting参数初始化
progress_count=0;
result="{\"cmd\":\"be\",\"rst\":\"success\"}";

}else{
  
if(dataFile){ dataFile.close();}
 

  dataFile = SD.open(dir +"/"+filename,FILE_READ);

  if(dataFile){  fname=filename; 
  
   result="{\"cmd\":\"be\",\"rst\":\"success\"}";
  
  }


if(dataFile.size()<655360){

progress_count=0; 
total_gsize = getFileLineCount(dataFile);
  
}else{

total_gsize =NULL;
progress_count=0;    // G码运行counting参数初始化
}

file_size=String(dataFile.size());
predict_time = NULL;    // 获取预估运行时间


dataFile.close();

}
  
//String result = "{\"cmd\":\"be\",\"rst\":\"success\"}";
client.println(result);  // 返回启动执行成功信息


if(dataFile){ dataFile.close();}
delay(10);

dataFile = SD.open(dir +"/"+fname,FILE_READ);
client_search=0;
execute_gfile();

}
  

void do_run_pause(){  

run_state=2;        // 状态改为''
Serial2.write(33);  // 向grbl发送 '!' 命令，进入hold状态
String result = "{\"cmd\":\"rp\",\"rst\":\"success\"}";//
client.println(result);

} 


void do_run_continue(){

run_state=3;          // 状态改为'继续' 
Serial2.write(126);   // grbl '~' 命令，跳出hold状态，继续运行GRBL缓存中的G码
String result = "{\"cmd\":\"rc\",\"rst\":\"success\"}";  
client.println(result);   //返回命令成功信息
start_time=millis();      //时间刷新 

} 




void fail_return(){

String result = "{\"cmd\":\"cn\",\"rst\":\"failure\"}";
client.println(result);

}



void send_run_record(){

if((run_record_json=="")&&(run_state==stop_run)){

 if(!sd_card){

 SD.end();

 if(SD.begin(5)){
  
  run_record_json = readJson(); // 从SD卡中读取G码运行历史记录
  sd_card=true;
 
  }

 }else{ run_record_json = readJson(); }

  
 
}


if(run_record_json.length()>0){ 


if(SD.cardType() == CARD_NONE){ // 判断SD卡是否连接成功

client.println("{\"cmd\":\"rr\",\"rst\":\"no_sd\"}");
  
}else{

client.println(run_record_json); // 发送G码运行历史记录

}

}else{

//String result = "{\"cmd\":\"rr\",\"rst\":\"failure\"}";
client.println("{\"cmd\":\"rr\",\"rst\":\"failure\"}");

}


}


//*************  返回G码运行状态 ********//
void return_run_state(){

//if(!pc_running_code){ 

  switch (run_state) {
    case stop_run:
      client.print("{\"cmd\":\"rs\",\"state\":\"stop\"}\n");
      break;
    case run:
      client.print("{\"cmd\":\"rs\",\"state\":\"run\"}\n");
      break;
    case suspend:
      client.print("{\"cmd\":\"rs\",\"state\":\"pause\"}\n");
      break;
    case continue:
      client.print("{\"cmd\":\"rs\",\"state\":\"continue\"}\n");
      break;
  }

//}else{

    //  client.print("{\"cmd\":\"rs\",\"state\":\"run\"}\n");
  
//}


}
//************** ***************//
void check_PC_RunningCode(){

 if(run_end_flag){

   if(app_gcode_sent){
   
   pc_running_code=false;

   if(grbl_msg.indexOf("Idle")!=-1){

   app_gcode_sent=false;
   
   }

   return ;
        
   }

   if(grbl_msg.indexOf("<")!=-1){

     if(grbl_msg.indexOf("Run")!=-1){

      pc_running_code=true;

      }else{

       pc_running_code=false;

       }

   }else{

    if(grbl_msg.indexOf("[PRB")!=-1){

       pc_running_code=false;
       delay(2000);

       }else if(grbl_msg.indexOf("ALARM")!=-1){

       pc_running_code=false;

       }else if(grbl_msg.indexOf("error")!=-1){

       pc_running_code=false;

       }

      

    }

   }
}


//************** 执行G码文件过程函数，每次调用执行一行代码，由LOOP调动****************//
void execute_gfile(){
    
        if(!run_end_flag){   //判断APP是否请求执行G码文件

        //*****  判断是否Candle或gSender接入
          if((pc_usb_connect())){  // 判断是否有疑似PC Candle或gSender触发的信息从GRBL返回
         
              if(client_search==0){ //判断该信息是否由PC触发的
              
                if(run_state!=suspend){
                     do_end_run();  //若是PC触发，则终止G码运行
                }

                client.println("{\"cmd\":\"be\",\"warn\":\"pc_con\"}");

              }

              if(client_search>0){

                  client_search--;
                  
                }

          }


          if((run_state == run )||(run_state == continue)) { // 判断G码文件执行状态
             

             if(millis()- start_time>=1000){ // 每个1s返回执行进度
             
             // return_progress((progress_count-1),total_gsize);
              return_progress();
 

              }
              
              //***G码文件开头或用户点击继续运行G码时
              //***检测G码文件流是否开启
              //***按顺序读取一条G码，发送GRBL
              
               if((progress_count==1)||(progress_count==0)||(run_state==continue)){  
              
               run_state = run;
               success  =  get_line2();

               if(total_gsize!=NULL){

                progress_count++;
               
               }else{

                progress_count=progress_count+run_bytes;
                 
               }
            

               }
               
               if(!success){ // 若G码文件内容读取完，终止G码文件执行

                  return_progress();
                  do_end_run();                  

                }else{     // 若G码文件内容未读取完，获取GRBL信息确认上一行G码是否执行成功
     
                if(grbl_msg.length()>1){

                 //if(check_ok(grbl_ms)||check_err1(grbl_ms)){ // 如果上一个行G码执行成功或返回语法错误，读取G码发送GRBL执行
                  if(check_PgmEnd(grbl_msg)){

                    //progress_count=total_gsize+1;

                      if(total_gsize!=NULL){

                       progress_count=total_gsize;//+1;
               
                         }else{

                       progress_count=dataFile.size();//file_size;
                 
                       }

                    return_progress();
                   // return_progress(total_gsize,total_gsize);
                 //   do_end_run();
                  
                  }else if(check_reset(grbl_msg)||check_limits(grbl_msg)||check_err9(grbl_msg)){//限位或err9，GRBL RESET请求，终止G码运行
    
                      do_end_run();

                  }else if(check_ok(grbl_msg)||check_err(grbl_msg)){
                      
                    success= get_line2();
                  
                    if(success){ // 若G码文件内容未读取完，计数进入下一轮
                      
                    //  progress_count++;

                      if(total_gsize!=NULL){

                       progress_count++;
               
                        }else{

                         progress_count=progress_count+run_bytes;
                 
                         }
                      
                      
                      }else{// 若G码文件内容读取完，终止G码运行
                      
                      return_progress();
                      do_end_run();

                      }
          
                   }
                  
                 grbl_msg="";
                }
                
                }
               
            } else if(run_state == suspend){  // G码运行状态为暂停
             
                 
                 start_time=millis();   // 保存运行时间，用于继续运行时累计
                 grbl_msg="";

            } 

        }else{
          
          grbl_msg="";

        }
          

}


//***************OTA 更新****************//

void do_ota(JsonDocument& command){

String update_url  =command["url"];
client.println("{\"cmd\":\"ota\",\"rst\":\"ing\"}");
client.stop();
checkAndUpdate(update_url);
  
}

//********JSON协议处理 *******//
void command_process(String message) { 

  //message.replace(" ", "");
  
  
  if(message.length()<64){  // 除ft命令外，均使用小体积json对象

  DeserializationError err= deserializeJson(command_mssag, message);
  
  if(err){ //client.println("failed");
          return ;}

  String cmd = command_mssag["cmd"];
  
  if (strcmp(cmd.c_str(), wifi_select) == 0) {
     
    
    bool rst= do_wifi_connect(command_mssag);  
    if(!rst){ 
      
       delay(10);
      fail_return(); 
      fail_return(); 

    }else{
       delay(10);
      connected_return();
      connected_return();
      }

    command_mssag.clear();


  }  else if (strcmp(cmd.c_str(), begin_run) == 0) {
     String tmp=command_mssag["fname"];

     do_begin_run(tmp);
  
  } else if (strcmp(cmd.c_str(), end_run) == 0){
  
     do_end_run();
  
  }else if(strcmp(cmd.c_str(),light_on)==0){

   turn_light_on();

  }else if(strcmp(cmd.c_str(),light_off)==0){

   turn_light_off();

  }else if(strcmp(cmd.c_str(), run_pause) == 0) {
  
     do_run_pause();
  
  }else if(strcmp(cmd.c_str(), run_continue) == 0) {
  
     do_run_continue();   
  
  }else if(strcmp(cmd.c_str(), file_transmission_end) == 0){

  end_file_transmission();

  }else if(strcmp(cmd.c_str(), list_wifi)==0){
  
   if(!pc_running_code){
   do_list();
   send_list();   
   }

  }else if(strcmp(cmd.c_str(), rs_state)==0){

   return_run_state();

  }else if(strcmp(cmd.c_str(), run_record)==0){

  if(!pc_running_code){

   send_run_record();

  }
     
   
  }else if(strcmp(cmd.c_str(),firmware_version_cmd)==0){

   return_firmware_vs();
  
  }else if(strcmp(cmd.c_str(),get_the_prog)==0){

    get_last();
  
  }else if (strcmp(cmd.c_str(), clear_file) == 0) {
  
     String tmp=command_mssag["fname"];
     do_clear_gfile(tmp);
     client.println("{\"cmd\":\"cf\",\"rst\":\"success\",\"fname\":\""+tmp+"\"}");
     run_record_json="";

  }else if(strcmp(cmd.c_str(), write_feed_perc) == 0){
    
   String f_value=command_mssag["fo"];
   f_info_store(f_value);

  }else if(strcmp(cmd.c_str(), read_feed_perc) == 0){

   f_info_send();

  }else if(strcmp(cmd.c_str(), all_files_record) == 0){
  
  send_file_list();

  }else if(strcmp(cmd.c_str(), rename_hotspot)==0){

   String tmp = command_mssag["name"];
   command_mssag.clear();
   hotspot_rename(tmp);
   client.println("{\"cmd\":\"hs\",\"rst\":\"success\"}");
   client.flush();
   
   machine_name=tmp;
   WiFi.softAPdisconnect(true);
   WiFi.softAP(tmp.c_str(),"");
   delay(5);
   

  }  
  
  
  
  
  /*else if(strcmp(cmd.c_str(), clear_wifi_nvs) == 0){

    clear_wifi_record();
    client.println("{\"cmd\":\"cw\",\"rst\":\"success\"}");

  }*/
  
  }else{  // ft 命令使用512字节json对象
  
    DynamicJsonDocument command_mssag640(2048);
   // DynamicJsonDocument command_mssag640(1024);
    DeserializationError err= deserializeJson(command_mssag640, message);
  

  if(err){ client.println("failed");return ;}

   String cmd = command_mssag640["cmd"];
   //Serial.println(cmd);
   
   if (strcmp(cmd.c_str(), file_transmission) == 0) {
    
    do_file_transmission(command_mssag640);  

  }else if (strcmp(cmd.c_str(), ota_update) == 0) {

   do_ota(command_mssag640);
  
   }else if(strcmp(cmd.c_str(), wifi_select) == 0) {
     
    
    bool rst= do_wifi_connect(command_mssag640);  
    if(!rst){ 
      
      delay(10);
      fail_return(); 
      fail_return(); 

    }else{

      delay(10);
      connected_return();
      connected_return();
      
      }

    command_mssag640.clear();


  }else if(strcmp(cmd.c_str(), rename_hotspot)==0){
   
   String tmp = command_mssag640["name"];
   command_mssag640.clear();
   hotspot_rename(tmp);
   client.println("{\"cmd\":\"hs\",\"rst\":\"success\"}");
   client.flush();
   
   machine_name=tmp;
   WiFi.softAPdisconnect(true);
   WiFi.softAP(tmp.c_str(),"");
   delay(5);
  }else if (strcmp(cmd.c_str(), clear_file) == 0) {
  
     String tmp=command_mssag640["fname"];
     do_clear_gfile(tmp);
     client.println("{\"cmd\":\"cf\",\"rst\":\"success\",\"fname\":\""+tmp+"\"}");
     run_record_json="";

  } else if (strcmp(cmd.c_str(), begin_run) == 0) {
     String tmp=command_mssag640["fname"];

     do_begin_run(tmp);
  
  }
   
   
   //else if(strcmp(cmd.c_str(), record_remote_server) == 0){

   //rs_cmd_handle(command_mssag640);

  //}

  }
  


   
}


bool pc_usb_connect(){

 if (grbl_msg.indexOf("Grbl") != -1) {
    client_search=0;
    return true;
  } else if(grbl_msg.indexOf('$')!=-1){
    return true;
  } else if(grbl_msg.indexOf("G54")!=-1){
    return true;
  } else if(grbl_msg.indexOf("[GC")!=-1){
    return true;
  } 
    return false;
}



void do_clear_gfile(String filename){

String file_path="/"+filename;
deleteFile(SD, file_path.c_str());
deleteFile(SD, "/run_record");
  
}




void read_wifi_profit(){


preferences.begin("genmitsu", false);
sta_ssid = preferences.getString("ssid", ""); // Second parameter is default value
sta_password = preferences.getString("psw", "");
preferences.end();


}

void write_wifi_profit(String ssid,String psw){

  preferences.begin("genmitsu", false);
  //preferences.clear();

  // Put a string to Preferences
  
  preferences.putString("ssid", ssid);
  preferences.putString("psw", psw);
  preferences.end();
  
}

void hotspot_rename(String ap_ssid_n){



  
  preferences.begin("genmitsu", false);
  //preferences.clear();
  // Put a string to Preferences
  preferences.putString("ap_ssid", ap_ssid_n);

  preferences.end();
  
  delay(1);
  //ESP.restart(); 

}


String read_hotspot_info(){


preferences.begin("genmitsu", false);
String ap_ssid = preferences.getString("ap_ssid", ""); // Second parameter is default value
//sta_password = preferences.getString("ap_password", "");
preferences.end();
return ap_ssid;

}



//  the first 

void checkUpdated(){


preferences.begin("genmitsu", false);
String status_str = preferences.getString("status", ""); // Second parameter is default value

if(status_str.length()==0){

 preferences.clear();
 preferences.putString("status", "1");
 
}

preferences.end();


}

/*

void write_remote_server_info(String ip,int port,String code){
  
  preferences.begin("genmitsu", false);
  //preferences.clear();

  // Put a string to Preferences

  preferences.putString("remote_ip", ip);
  preferences.putUInt("remote_port", port); 
  preferences.putString("code", code);
  preferences.end();


}*/

/*
void clear_wifi_record(){

  preferences.begin("genmitsu", false);
  preferences.clear();
  preferences.end();

}
*/

/*
void rs_cmd_handle(JsonDocument& command){

 String remote_ip_in= command["remote_ip"];
 int remote_port_in= command["port"];
 String code_in= command["code"];
 bool cloud_mode_flag_in= command["cm"];
 write_remote_server_info(remote_ip_in,remote_port_in,code_in);
remote_ip=remote_ip_in;
remote_port=remote_port_in;
code=code_in;
cloud_mode=cloud_mode_flag_in;
client.print(String(cloud_mode_flag_in));
client.print(String(cloud_mode));
client.print("{\"cmd\":\"sr\",\"rst\":\"success\"}\n");
}
*/
void f_info_store(String msg){

  feed_percentage=msg;

}


void f_info_send(){

client.println("{\"cmd\":\"rf\",\"fo\":\""+feed_percentage+"\"}");

}






// get file 
//void listDir(fs::FS &fs, const char * dirname, uint8_t levels) {
 // Serial.printf("Listing directory: %s\n", dirname);
void send_file_list() {

  short ct=0;
  int not_sysfile_flag=0 ;
  int not_macos_add_flag=0;
  
  String filename;
  String json_ar="{\"cmd\":\"ar\",\"file_list\":[";
 // File root = fs.open(dirname);

  
  if(dataFile){
    dataFile.close();
  }
  
  File root=SD.open("/");
 
  if (!root) {

    sd_card=false;
    run_record_json="";
    client.println("{\"cmd\":\"ar\",\"rst\":\"failture\"}");
    return;

  }


  File file = root.openNextFile();
  while (file) {
    if (file.isDirectory()) {

   //   if (levels) {
   //     listDir(fs, file.name(), levels - 1); // 递归? 
   //   }

    } else {
      
    filename=file.name();
    not_sysfile_flag=filename.indexOf(".");
    not_macos_add_flag=filename.indexOf("._");
    if((ct==0)&&(not_sysfile_flag!=-1)){
      
      if(not_macos_add_flag==-1){

      json_ar=json_ar+"{\"fname\":\""+filename+"\",\"bytes\":"+file.size()+"}";
      ct++;

      }
    
    }else if((ct!=0)&&(not_sysfile_flag!=-1)){

      if(not_macos_add_flag==-1){  

      json_ar=json_ar+",{\"fname\":\""+filename+"\",\"bytes\":"+file.size()+"}";

      ct++;   
        
      }
   
    }

    }
    file = root.openNextFile();
  }

json_ar=json_ar+"]}";
root.close();
client.println(json_ar);
}


