#ifndef G_FILE_H
#define G_FILE_H


#include <SPI.h>
#include <SD.h>
#include <FS.h>

extern File dataFile;
extern String dir;   
extern unsigned int run_bytes;
bool check_ok(String str); //检测G码是否执行成功
bool check_reset(String str); //检测GRBL是否发送重启请求
bool check_limits(String str); //检测限位
bool check_PgmEnd(String str); //检测G码程序结束代码
bool check_err(String str);  // 检测GRBL语法错误报错
bool check_err9(String str);  // 检测error 9
bool get_line2(); //从G码文件中获取一行代码
void writeJson(String json); //从sd卡写入G码运行历史记录
String readJson(); //从sd卡读取G码运行历史记录
void write_Wifi_List(String json); //写入wifi列表到sd卡
String read_Wifi_List();//从SD卡读取wifi列表
void writePendingJson(String json);
void PendingJsonCommit();
void renameFile(fs::FS &fs, const char * path1, const char * path2);
void deleteFile(fs::FS &fs, const char * path);

unsigned int getFileLineCount(File dataFile); 
#endif