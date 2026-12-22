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

class CtemicbluetoothDeviceInfo : public CtemicMostDeviceInfo {
public:
    CtemicbluetoothDeviceInfo();
    CtemicbluetoothDeviceInfo(const CMostMessage *msg);
    virtual CtemicMostDeviceInfo *data();
    virtual ~CtemicbluetoothDeviceInfo();
    virtual CtemicMostDeviceInfo *clone(CtemicMostDeviceInfo *info) __asm__("FUN_089d5d34");
    virtual void setDeviceClass(const CBluetoothDeviceClass &deviceClass) __asm__("FUN_089d5df4");
    virtual void getDeviceClass(CBluetoothDeviceClass &deviceClass) __asm__("FUN_089d5e0c");
    virtual void setName(const CHBString &name) __asm__("FUN_089d5e28");
    virtual void getName(CHBString &name) __asm__("FUN_089d5e40");
    virtual void setVisibility(int visibility) __asm__("FUN_089d5e5c");
    virtual int visibility() __asm__("FUN_089d5e6c");
    virtual void setAccessibility(int accessibility) __asm__("FUN_089d5e7c");
    virtual int accessibility() __asm__("FUN_089d5e8c");
    virtual void setSupported(CBluetoothDeviceFlags supported) __asm__("FUN_089d5e9c");
    virtual CBluetoothDeviceFlags supported() __asm__("FUN_089d5eac");
    virtual void setActive(CBluetoothDeviceFlags active) __asm__("FUN_089d5ebc");
    virtual CBluetoothDeviceFlags active() __asm__("FUN_089d5ecc");
    virtual void setPower(int power) __asm__("FUN_089d5edc");
    virtual int power() __asm__("FUN_089d5eec");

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
