#ifndef CNAVEXDEVICEPOSITIONING_H
#define CNAVEXDEVICEPOSITIONING_H

#pragma interface

#include "CNavExDeviceFunctions.h"

class CNavExDevicePositioningClient {
public:
    CNavExDevicePositioningClient();
    virtual ~CNavExDevicePositioningClient();

private:
    int m_4[40];
};

class CNavExDevicePositioning {
public:
    CNavExDevicePositioning(int instance);
    virtual ~CNavExDevicePositioning();
    int setPos_Position(CNavPosition &position) __asm__("FUN_08e24184");

private:
    void registerClients() __asm__("FUN_08e24454");

    CNavExDevicePositioningClient m_client;
    unsigned char m_instance;
    CNavExRemoteDevice *m_device;
    CNavDataBuffer m_buffer;
};

#endif
