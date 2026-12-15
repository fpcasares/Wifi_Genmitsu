#include "SainSmartCommand.h"
#include "GFile.h"
//#include <ESPmDNS.h>  // 针对Eero 6 类型路由器

int upd_counter=0;    //用于UDP计数，计数超过4000发送一次ip信息UDP
unsigned long timeout;   // 计算连接超时

WiFiServer server(10086);//10086   

void setup() {  

 checkUpdated();
 initBTN(); // LED灯对象初始化
 setConnectLED(false);
 setWIFILED(true);

const char* ap_ssid = "Gmt_Grbl_";   //配网热点前缀,旧前缀:GRBL_NetworkSetting
const char* ap_password = "";                  //配网热点密码设置为空


//SD.begin(5);//初始化SD卡读取功能,优先选择默认SPI速率
SD.begin(5,SPI, 12000000);   
 
  if(SD.cardType()!=CARD_NONE){
      sd_card=true;
    }

if (!SD.exists(dir)) { SD.mkdir(dir); }


    if(!dataFile){   
    
    if(!SD.exists(dir + "/run_record")){//sd卡中创建run_record存储G码文件属性信息和历史运行记录
    
    dataFile = SD.open(dir + "/run_record", FILE_WRITE);
    delay(10);
    dataFile.close();

    }    

  
    if(!SD.exists(dir + "/wifi_list")){//sd卡中创建wifi_list存储wifi列表
    
    dataFile = SD.open(dir + "/wifi_list", FILE_WRITE);
    delay(10);
    dataFile.close();

    }    

    }

// 启动STA模式，扫码附近wifi,并记录在SD卡中
WiFi.mode(WIFI_STA); 
wifi_list=do_list();
if(wifi_list!=""){
write_Wifi_List(wifi_list);
}

// 启动AP+STA模式
WiFi.mode(WIFI_MODE_APSTA);  

//使用mac最后4位作为wifi名称尾缀
String mac = WiFi.macAddress();  
String mac_short = mac.substring(12, 17);
mac_short.replace(":", "");
String ap_name="";
String hotspot_cus=read_hotspot_info();

if(hotspot_cus.length()>0){

  ap_name=hotspot_cus;
  machine_name=ap_name; 
  
}else{

  ap_name=ap_ssid+mac_short;
  machine_name=ap_name; 

}
//String ap_name=ap_ssid+mac_short;
//machine_name=ap_name; // udp发送该名称

read_wifi_profit();

wifi_connect_processing=true;//标识MCU是否由于配网操作而断开WIFI
WiFi.onEvent(lan_wifi_conn,WiFiEvent_t::ARDUINO_EVENT_WIFI_STA_GOT_IP);

//从NVS中获取ssid和密码信息，并尝试进行连接
connect_stored_wifi(6000);
WiFi.onEvent(lan_wifi_disconn,WiFiEvent_t::ARDUINO_EVENT_WIFI_STA_LOST_IP);
WiFi.onEvent(tcp_disconnect,WiFiEvent_t::ARDUINO_EVENT_WIFI_AP_STADISCONNECTED);
WiFi.onEvent(network_setting,WiFiEvent_t::ARDUINO_EVENT_WIFI_AP_STACONNECTED);


// 启动TCP服务端
server.begin();

// 开启板子热点
WiFi.softAP(ap_name,ap_password);

// 开启串口
Serial2.begin(115200);  //设置波特率 
//MDNS.begin(ap_name);


}



void loop(){


  if(!lan_conn){  flashWIFILED(300); } // 若没有连上局域网，则Wifi灯闪烁

    String message="";  // message字符串变量用于记录完整的一行信息或一个完整的json
    String grbl_message="";  // message字符串变量用于记录完整的一行信息或一个完整的json

    char c=NULL;

   // if((server.hasClient())||(client.connected())){   // 检测是否有客户端请求tcp连接
   if(server.hasClient()){  
     //  if(!client.connected()){
       client = server.available();  // 建立tcp连接         
     // }

       timeout = millis();           // 连接计时
       if(!sd_card){  // 没有SD卡的情况，提示客户端
         client.println("{\"cmd\":\"rr\",\"rst\":\"no_sd\"}");
         }  

                          
       while(client.connected()){    // 进入tcp连接循环

         if(millis() - timeout  > 24000L){ // used to be 12 s before 2024.04.29
          
            if(!network_settings){
              client.stop();
              break;
              }
          
            }  

          
         
        while(client.available()){ 
          
          if((file_flag!=1)||(json_flag==1)){  // APP此时发送JSON或WIFI模块此时没有在接收G码文件

          if(c==NULL){  c = client.read();   } 
                    
            if(c=='{'){  // 检测到接收字符为json的开头 
             message="";  // message字符串变量清空，开始记录json
             json_flag=1; // 立flag, 用于程序识别当下正处于循环记录余下json字符的状态
            }

          }        

          if(json_flag==1){   //立flag, 用于程序识别当下正处于循环记录余下json字符的状态
             
              message+=c;      
              
               if((c=='}')){    // 识别json是否已经完整获取，将json输入到命令处理函数中
               json_flag=0;                        // 去flag，用于程序识别当下不处于需要循环记录余下json字符的状态
               command_process(message);           // 将json输入到命令处理函数中
               message="";                         // message清空                    

              }
        
               c=NULL;

           }else if(file_flag==1){  //  识别是否处于接收g码文件的状态中，file_flag为识别标志

              c=0;
              c=gfile_from_client();
              
           }else if(file_flag==0){   // 其余情况如APP直接发送的方向按键操作和grbl命令，则将客户端发送的信息，直接透传到grbl板子
                    
                    if(!pc_running_code){

                     Serial2.write(c);  //非JSON命令写入GRBL

                    if((c==36)||(c==24)){ // 判断是否从客户端输入了$字眼
     
                       if(client_search<3){
                         client_search++;
                       }
                                   
                      }

                      if((c==88)||(c==89)||(c==90)){  // 改成XYZ
                      app_gcode_sent=true;
                      }

                    c=NULL;       
                     }else{

                 c=NULL;

                     }
               }
            timeout=millis();

       }  

        // 获取grbl返回信息

          while(Serial2.available()){  // 判断串口是否有写入
            
            char c =Serial2.read();      // 将写入信息保存message变量   
            grbl_msg+=c;  


          }

             
          if(grbl_msg.length()>1){  // 判断grbl是否有信息返回
              
            if(client.print(grbl_msg.c_str())==0){
            
              if(client.connected()){         // 若tcp实际已经断开，但esp32底层未识别
                client.stop();                // 则主动断开连接
                } 
          
              }
             check_PC_RunningCode(); 
             execute_gfile();     // 检测是否需要后台执行g码文件，并执行g码文件
           }
              
        }
 
      }
 
      
  //***************** 用户在使用过程中，app断开连接，则wifi模块在后台继续进行如下运作
    
    setConnectLED(false);

    if(file_flag==1){
     
     command_process("{\"cmd\":\"fe\"}"); 

    }
    //获取grbl返回信息 
         while(Serial2.available()){   // 判断串口是否有写入
          char c =Serial2.read();  // 将写入信息保存message变量
          grbl_msg+=c;   
          }
          
         if(grbl_msg.length()>1){
            check_PC_RunningCode();  
            execute_gfile();  // 检测是否需要后台执行g码文件，并执行g码文件
          }
         
              
 

   // tcp连接断开后，每隔2秒发送含IP地址等信息的udp 
   if(lan_conn){

    if(upd_counter>41000){      
        upd_counter=0;
        device_info_udp();

// 云端模式
       /*   if(cloud_mode){
            
            if(client.connect(remote_ip.c_str(), remote_port)){
            
              client.println("{\"code\":\""+code+"\"}");
             
            }
            }
*/
          
            
      }

   } 
     
//if(wifi_connect_processing&&(!lan_conn)){

  
//}

     upd_counter++;
  
}
