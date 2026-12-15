#include "BTNManager.h"
#include <Esp.h>

unsigned long lastBtnTime;
uint8_t rstPress;
unsigned long lastWIFILED = 0;
unsigned long lastConnectLED = 0;
void btnCallBack(void)
{

    unsigned long curTime = millis();

    int lv = digitalRead(BTN_RST); // 读取加载到IO12上的电平

    if (lv == 1)
    { // 如果按键按下
        lastBtnTime = curTime;
    }
    rstPress = lv;
}

void initBTN()
{
    pinMode(LED_WIFI, OUTPUT);
    pinMode(LED_CONNECT, OUTPUT);
    pinMode(BTN_RST, INPUT_PULLDOWN);

    attachInterrupt(BTN_RST, btnCallBack, CHANGE); // 使能中断
    digitalWrite(LED_WIFI, LOW);
    digitalWrite(LED_CONNECT, LOW);
}

void setWIFILED(bool isON)
{
    digitalWrite(LED_WIFI, isON);
}
void setConnectLED(bool isON)
{
    digitalWrite(LED_CONNECT, isON);
}

bool checkRSTLongPress()
{
    unsigned long curTime = millis();
    
    if (rstPress == 1 && curTime - lastBtnTime >= 2000)
    {
       // Serial.print("长按");
        for (int k = 0; k < 5; k++)
        {
           // Serial.print("闪灯");
            digitalWrite(LED_WIFI, LOW);
            digitalWrite(LED_CONNECT, LOW);
            delay(200);
            digitalWrite(LED_WIFI, HIGH);
            digitalWrite(LED_CONNECT, HIGH);
            delay(200);
        }
        return true;
    }
    return false;
}

void flashWIFILED(int interval)
{
    unsigned long curTime = millis();
    if (curTime - lastWIFILED > interval)
    {
        digitalWrite(LED_WIFI, !digitalRead(LED_WIFI));
        lastWIFILED = curTime;
    }
}

void flashConnectLED(int interval) // 闪烁连接灯
{
    unsigned long curTime = millis();
    if (curTime - lastConnectLED > interval)
    {
        digitalWrite(LED_CONNECT, !digitalRead(LED_CONNECT));
        lastConnectLED = curTime;
    }
}