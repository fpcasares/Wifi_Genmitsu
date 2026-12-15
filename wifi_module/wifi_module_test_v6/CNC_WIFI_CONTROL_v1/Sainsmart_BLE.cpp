/*
#include "Sainsmart_BLE.h"

BLEServer* pServer = NULL;
BLECharacteristic* pTxCharacteristic;
BLECharacteristic* pRxCharacteristic;
bool deviceConnected = false;
std::string latestMessage;
bool BLE_ISON=false;

void MyServerCallbacks::onConnect(BLEServer* pServer) {
     deviceConnected = true; // 
}

void MyServerCallbacks::onDisconnect(BLEServer* pServer) {
     deviceConnected = false; // 
}

void MyCallbacks::onWrite(BLECharacteristic *pCharacteristic) {
     latestMessage = pCharacteristic->getValue(); //
}

/*  
class MyServerCallbacks: public BLEServerCallbacks { 
    void onConnect(BLEServer* pServer) {
      deviceConnected = true;
    };

    void onDisconnect(BLEServer* pServer) {
      deviceConnected = false;
    }
};

class MyCallbacks: public BLECharacteristicCallbacks {
    void onWrite(BLECharacteristic *pCharacteristic) {
      latestMessage = pCharacteristic->getValue();
     
    }
};

*/
/*
void BLE_init(String BLE_NAME) {

  // Create the BLE Device

  BLEDevice::init(BLE_NAME.c_str());

  // Create the BLE Server
  pServer = BLEDevice::createServer();
  pServer->setCallbacks(new MyServerCallbacks());

  // Create the BLE Service
  BLEService *pService = pServer->createService(SERVICE_UUID);

  // Create a BLE Characteristic for TX
  pTxCharacteristic = pService->createCharacteristic(
                      TX_CHARACTERISTIC_UUID,
                      BLECharacteristic::PROPERTY_READ   |
                      BLECharacteristic::PROPERTY_NOTIFY
                    );
                    
  pTxCharacteristic->addDescriptor(new BLE2902());

  // Create a BLE Characteristic for RX
  pRxCharacteristic = pService->createCharacteristic(
                      RX_CHARACTERISTIC_UUID,
                      BLECharacteristic::PROPERTY_WRITE
                    );

  pRxCharacteristic->setCallbacks(new MyCallbacks());

  // Start the service
  pService->start();

  // Start advertising
  pServer->getAdvertising()->start();
 
 }
*/