#ifndef CBTDEVICEADDRESS_H
#define CBTDEVICEADDRESS_H

#pragma interface

#include "CMostProperty.h"

class CBTByteList {
public:
    CBTByteList();
    ~CBTByteList();
    CBTByteList &operator=(const CBTByteList &other) __asm__("FUN_08086194");
    const unsigned char &operator[](int i) const __asm__("FUN_08085ec0");
    void resize(int n, const unsigned char &fill) __asm__("FUN_08066840");
    void append(const unsigned char &value) __asm__("FUN_08066ae0");
    int count() const { return m_count; }

private:
    int m_count;
    int m_capacity;
    unsigned char *m_data;
    unsigned char m_default;
};

class CBTDeviceAddress {
public:
    CBTDeviceAddress();
    CBTDeviceAddress(const CHBString &text);
    CBTDeviceAddress(const CMostPayload &payload);
    CBTDeviceAddress(const CBTDeviceAddress &other);
    virtual ~CBTDeviceAddress();
    CBTDeviceAddress &operator=(const CBTDeviceAddress &other) __asm__("FUN_08f6e78c");
    CBTDeviceAddress &operator=(const CMostPayload &payload) __asm__("FUN_08f6e8fc");
    CMostPayload payload() const __asm__("FUN_08f6e7f0");
    CHBString toString() const __asm__("FUN_08f6e854");
    int length() const { return m_bytes.count(); }

private:
    CBTByteList m_bytes;
};

class CBTDeviceClass {
public:
    CMostPayload payload() const __asm__("FUN_08f6ee84");
    unsigned value() const __asm__("FUN_08f6ee72");

private:
    unsigned m_value;
};

class CBTServiceUuid {
public:
    CMostPayload payload() const __asm__("FUN_08f6eefc");
    unsigned short value() const { return m_value; }

private:
    unsigned short m_value;
};

#endif
