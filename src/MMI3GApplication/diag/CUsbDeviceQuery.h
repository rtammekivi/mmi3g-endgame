#ifndef CUSBDEVICEQUERY_H
#define CUSBDEVICEQUERY_H

#pragma interface

#include "CHBString.h"
#include "CHBTrace.h"

struct CUsbDevice {
    CUsbDevice();
    ~CUsbDevice();

    unsigned char m_address;
    unsigned char m_class;
    unsigned char m_bus;
};

class CUsbDeviceList {
public:
    CUsbDeviceList();
    ~CUsbDeviceList();
    void append(const CUsbDevice &device) __asm__("FUN_085e030c");

private:
    int m_0[4];
};

struct CUsbDeviceDetails {
    CUsbDeviceDetails();
    ~CUsbDeviceDetails();

    unsigned char m_address;
    unsigned char m_class;
    unsigned char m_subClass;
    unsigned char m_upstreamPort;
    unsigned char m_upstreamAddress;
    unsigned short m_vendor;
    unsigned short m_product;
    unsigned char m_protocol;
    unsigned char m_speed;
    unsigned char m_configurations;
    unsigned char m_interfaces;
    unsigned char m_attributes;
    unsigned short m_maxPower;
    CHBString m_className;
    CHBString m_manufacturer;
    CHBString m_productName;
    CHBString m_serialNumber;
    unsigned char m_bus;
};

enum EUsbError {
    USB_NO_ERROR,
    USB_NO_DEVICE,
    USB_CONNECT_FAILED,
    USB_ATTACH_FAILED = 4,
    USB_DETACH_FAILED,
    USB_TOPOLOGY_FAILED,
    USB_NO_DEVICE_DESCRIPTOR,
    USB_NO_CONFIGURATION_DESCRIPTOR,
    USB_NO_INTERFACE_DESCRIPTOR
};

class CUsbDeviceQuery {
public:
    virtual ~CUsbDeviceQuery();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void responseDevices(const CUsbDeviceList &devices, const int &error);
    virtual void responseDeviceDetails(const CUsbDeviceDetails &details, const int &error);

    void requestDevices() __asm__("FUN_085e0328");
    void requestDeviceDetails(const CUsbDevice &device) __asm__("FUN_085dfaf0");
};

#endif
