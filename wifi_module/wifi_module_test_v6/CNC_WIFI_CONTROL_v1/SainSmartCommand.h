#ifndef SAINSMART_COMMAND_H
#define SAINSMART_COMMAND_H

#include <WiFi.h>
#include <Esp.h>
#include <ArduinoJson.h> // JSON 
#include "AsyncUDP.h"
#include "GFile.h"
#include "Genmitsu_OTA.h"
#include "BTNManager.h"
#include "Genmitsu_OTA.h"
#include <Preferences.h>

//***G码运行状态： 
#define stop_run 0   
#define run 1
#define suspend 2
#define continue 3

//***JSON协议命令集：
static const char* wifi_select="cn";
static const char* list_wifi="ls";
static const char* file_transmission="ft";
static const char* file_transmission_end="fe";
static const char* begin_run="be";
static const char* end_run="ed";
static const char* run_pause="rp";
static const char* run_continue="rc";
static const char* ota_update="ota";
static const char* run_record="rr";
static const char* rs_state="rs";
static const char* firmware_version_cmd="vs";
static const char* firmware_vs="{\"cmd\":\"vs\",\"firmware\":\"Genmitsu_v1.0.5\"}";
static const char* light_on="lgo";
static const char* light_off="lgf";
static const char* get_the_prog="po";
static const char* clear_file="cf";
//static const char* clear_wifi_nvs="cw";//清空
static const char* write_feed_perc="wf";
static const char* read_feed_perc="rf";
static const char* record_remote_server="sr";
static const char* all_files_record="ar";
static const char* rename_hotspot="hs";

extern StaticJsonDocument<256>  response;
extern WiFiClient client;
extern char json_flag;
extern char file_flag;
extern bool run_end_flag;
extern int run_state;
extern AsyncUDP udp;
extern unsigned long start_time;
extern unsigned long run_time_record;
extern unsigned int progress_count;
extern unsigned int total_gsize;
extern bool success;
extern String grbl_msg;
extern unsigned int data_recevied;
extern unsigned int predict_time;
extern String fname; 
extern bool lan_conn;
extern String file_size;
extern unsigned char client_search;
extern bool wifi_connect_processing;
extern bool network_settings;
extern String host_ip;// 本机被路由器分配的ip
extern String wifi_list;
extern bool sd_card; 
extern String machine_name;
extern bool pc_running_code;
extern bool app_gcode_sent;
//extern  unsigned int progress_bytes;
//extern String  remote_ip;
//extern int remote_port;
//extern String code;
//extern bool cloud_mode;


void lan_wifi_conn(WiFiEvent_t event); //联网成功中断处理
void lan_wifi_disconn(WiFiEvent_t event); //网络断开中断处理
void tcp_disconnect(WiFiEvent_t event);
void network_setting(WiFiEvent_t event);
void command_process(String message); // JSON协议处理
String millis_to_seconds(unsigned long value); // 微秒转秒
bool wait4sta_connected(unsigned long timeout);

bool do_wifi_connect(JsonDocument& command); // 联网操作
String do_list(); //扫描附近wifi
void send_list(); //返回wifi列表
bool do_file_transmission(JsonDocument& command);  //启动文件传输
void end_file_transmission(); //终止文件传输
void do_begin_run(String filename);   //启动G码文件执行
void do_end_run();    // 终止G码文件执行
void do_run_pause();  // G码文件暂停执行
void do_run_continue();  //G码文件继续执行  
void fail_return(); // 失败信息返回
void return_run_state(); //返回G码运行状态
void do_ota(JsonDocument& command);

void turn_light_on();  // 亮灯操作 
void turn_light_off(); // 熄灯操作
void send_run_record(); // 发送G码运行历史记录
void execute_gfile();// 执行G码文件过程函数
void device_info_udp(); // 发送udp信息


void return_progress();
String get_grbl_msg();  // 获取上一行G码执行结果
void set_grbl_msg(String message); //保存上一行G码执行结果
void return_firmware_vs(); //返回固件型号
char gfile_from_client(); // G码文件接收过程函数
void get_last(); //获取最后一次G码运行进度
void pending_file_commit(); 
void connect_stored_wifi(unsigned long timeout);//等待连接wifi网络
void connected_return(); //连接成功返回客户端
bool pc_usb_connect(); // 检测是否有来自PC端的GRBL查询命令发出
//void do_clear_gfile(); // 删除SD卡中文件
void do_clear_gfile(String filename); // 删除SD卡中文件
void read_wifi_profit();  // 从NVS中获取wifi
void write_wifi_profit(String ssid,String psw);
//void clear_wifi_record();
void udp_cmd(AsyncUDPPacket packet);
void f_info_store(String msg);
void f_info_send();
void send_file_list();
String read_hotspot_info();
void hotspot_rename(String ap_ssid_n);
void checkUpdated();
void check_PC_RunningCode();
//void write_remote_server_info(String ip,String port,String code);
//void rs_cmd_handle(JsonDocument& command);
//void device_info_udp_rm();
#endif