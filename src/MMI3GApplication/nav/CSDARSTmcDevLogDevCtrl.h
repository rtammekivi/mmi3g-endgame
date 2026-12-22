#ifndef CSDARSTMCDEVLOGDEVCTRL_H
#define CSDARSTMCDEVLOGDEVCTRL_H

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

class CSDARSTmcDevLogDevCtrl : public CMostDeviceBase {
public:
    CSDARSTmcDevLogDevCtrl();
    virtual ~CSDARSTmcDevLogDevCtrl();
    virtual void processEvent(const CSdarsEvent &event) __asm__("FUN_081b69fc");

private:
    int hasPriority(unsigned short address) __asm__("FUN_081b68b8");
    void setConnected(unsigned short address, int connected) __asm__("FUN_081b6914");

    CSDARSTunerFblock *m_first;
    CSDARSTunerFblock *m_second;
    CSDARSTmcEventBroker m_broker;
    int m_active;
    int m_firstConnected;
    int m_secondConnected;
    unsigned short m_secondAddress;
    unsigned short m_firstAddress;
    int m_priority;
};

#endif
