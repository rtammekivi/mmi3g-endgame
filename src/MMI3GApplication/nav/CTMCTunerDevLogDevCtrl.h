#ifndef CTMCTUNERDEVLOGDEVCTRL_H
#define CTMCTUNERDEVLOGDEVCTRL_H

#pragma interface

#include "CSDARSTmcEventBroker.h"

class CMostDeviceBase {
public:
    CMostDeviceBase();
    virtual ~CMostDeviceBase();
    virtual void processEvent(const CSdarsEvent &event);

private:
    int m_4[3];
};

class CTMCTunerDevLogDevCtrl : public CMostDeviceBase {
public:
    CTMCTunerDevLogDevCtrl();
    virtual ~CTMCTunerDevLogDevCtrl();
    virtual void processEvent(const CSdarsEvent &event) __asm__("FUN_081b0cec");

private:
    int hasPriority(unsigned short address) __asm__("FUN_081b0ba8");
    void setConnected(unsigned short address, int connected) __asm__("FUN_081b0c04");

    CTMCTunerFblock *m_first;
    CTMCTunerFblock *m_second;
    CTMCTunerEventBroker m_broker;
    int m_312;
    int m_active;
    int m_firstConnected;
    int m_secondConnected;
    unsigned short m_secondAddress;
    unsigned short m_firstAddress;
    int m_priority;
};

#endif
