#ifndef BTN_MANAGER_H
#define BTN_MANAGER_H

#define LED_WIFI 0     // WIFI 指示灯
#define LED_CONNECT 2 // 连接指示灯
#define BTN_RST 4   // 复位按键

void initBTN();
void setWIFILED(bool isON);
void setConnectLED(bool isON);
bool checkRSTLongPress();

void flashWIFILED(int interval); // 闪烁WI-FI灯
void flashConnectLED(int interval); // 闪烁连接灯

#endif