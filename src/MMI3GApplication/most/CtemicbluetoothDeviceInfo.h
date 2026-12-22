#ifndef CTEMICBLUETOOTHDEVICEINFO_H
#define CTEMICBLUETOOTHDEVICEINFO_H

#pragma interface

#include "CBluetoothAddress.h"

typedef __SIZE_TYPE__ size_t;
void *operator new(size_t size) throw();

class CtemicMostDeviceInfo {
public:
    CtemicMostDeviceInfo();
    CtemicMostDeviceInfo(const CMostMessage *msg);
    virtual CtemicMostDeviceInfo *data();
    virtual CtemicMostDeviceInfo *clone(CtemicMostDeviceInfo *info);
    virtual ~CtemicMostDeviceInfo();
    virtual const CMostMessage *message();

private:
    void *m_message;
};

struct CBluetoothDeviceFlags {
    unsigned a : 1;
    unsigned b : 1;
    unsigned c : 1;
    unsigned d : 1;
    unsigned e : 28;
};

class CtemicbluetoothDeviceInfo : public CtemicMostDeviceInfo {
public:
    CtemicbluetoothDeviceInfo();
    CtemicbluetoothDeviceInfo(const CMostMessage *msg);
    virtual CtemicMostDeviceInfo *data();
    virtual CtemicMostDeviceInfo *clone(CtemicMostDeviceInfo *info) __asm__("FUN_089d5d34");

private:
    CBluetoothDeviceClass m_class;
    CHBString m_name;
    int m_16;
    int m_20;
    CBluetoothDeviceFlags m_24;
    CBluetoothDeviceFlags m_28;
    int m_32;
    int m_36;
};

#endif
