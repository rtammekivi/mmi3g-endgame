#ifndef CNAVEXLOGDEV_H
#define CNAVEXLOGDEV_H

#pragma interface

#include "CNavExDevice.h"

class CNavExLogdevParameter {
public:
    int value() const __asm__("FUN_0809d03c");
    int longValue() const __asm__("FUN_0809d630");
    unsigned shortValue() const __asm__("FUN_0809d2a8");
    short signedShortValue() const __asm__("FUN_0809d3e4");
    signed char signedValue() const __asm__("FUN_0809d178");
    const CMostPayload &payload() const __asm__("FUN_0809baa4");
    const CHBString &text() const __asm__("FUN_08c57118");
};

class CNavExLogdevFunction {
public:
    int sendRequest() __asm__("FUN_08c6d43a");
    unsigned createSession() __asm__("FUN_08c68b04");
    int sendAck(unsigned session) __asm__("FUN_08c68130");
    void removeSession(unsigned session) __asm__("FUN_08c68c40");

protected:
    const CNavExLogdevParameter &parameter(int offset) const { return *(const CNavExLogdevParameter *)(m_0 + offset); }

private:
    char m_0[424];
};

#endif
