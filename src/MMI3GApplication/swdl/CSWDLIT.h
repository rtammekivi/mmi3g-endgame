#ifndef CSWDLIT_H
#define CSWDLIT_H

#pragma interface

#include "CSPHTelephonyClientBase.h"
#include "CSWDLDevice.h"

class CSGTelephonyDevicePhoneNotificationEvent;
class CSGTelephonyDevicePhoneProxy;
class CSWDLITClient;

class CSGTelephonyDevicePhoneListener {
public:
    CSGTelephonyDevicePhoneListener();
    virtual ~CSGTelephonyDevicePhoneListener();
    virtual void processEvent(const CSGTelephonyDevicePhoneNotificationEvent &event) = 0;

private:
    int m_4[3];
};

class CSWDLIT : public CHBServiceBase,
                public CSPSwdlClientStub,
                public CSGTelephonyDevicePhoneListener,
                public CSPHTelephonyClientBase,
                public CASWDLTimerListener {
public:
    CSWDLIT();
    virtual ~CSWDLIT();
    virtual void onRequest() __asm__("FUN_086af274");
    virtual void processEvent(const CSGTelephonyDevicePhoneNotificationEvent &event) __asm__("FUN_086af570");
    virtual void onHandsFreeModeUpdate() __asm__("FUN_086af330");
    virtual void onTimer(const CSWTimer *timer) __asm__("FUN_086af294");

private:
    void saveDetected(int state) __asm__("FUN_086af340");
    void onHardwareStatusUpdate(const int &state, const int &result) __asm__("FUN_086af420");

    CSWDLITClient *m_client;
    CSGTelephonyDevicePhoneProxy *m_phone;
    CSWTimer m_timer;
    int m_isDetected;
    int m_isConnected;
};

#endif
