/*
#ifndef SAINSMART_BLE_H
#define SAINSMART_BLE_H

#include <BLEDevice.h>    
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>
#include <Esp.h>

#define SERVICE_UUID        "4fafc201-1fb5-459e-8fcc-c5c9c331914b"
#define TX_CHARACTERISTIC_UUID "beb5483e-36e1-4688-b7f5-ea07361b26a8" 
#define RX_CHARACTERISTIC_UUID "6e400003-b5a3-f393-e0a9-e50e24dcca9e"



extern BLEServer* pServer ;
extern BLECharacteristic* pTxCharacteristic;
extern BLECharacteristic* pRxCharacteristic;
extern bool deviceConnected; //= false;
extern std::string latestMessage;
extern bool BLE_ISON;


void BLE_init(String BLE_NAME);

class MyServerCallbacks: public BLEServerCallbacks {
public:
    void onConnect(BLEServer* pServer) override;
    void onDisconnect(BLEServer* pServer) override;
};


class MyCallbacks: public BLECharacteristicCallbacks {
public:
    void onWrite(BLECharacteristic *pCharacteristic) override;
};
  
#endif
*/