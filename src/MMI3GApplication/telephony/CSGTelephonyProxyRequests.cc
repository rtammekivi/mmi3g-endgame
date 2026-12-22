/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBRequestProxy.h"
#include "CHBString.h"

class CTelephonyParams {
public:
    void setIndex(const int &index) { m_index = index; }
    void setName(const CHBString &name) { m_name = name; }
    void setNumber(const CHBString &number) { m_number = number; }
    void setPin(const CHBString &pin) { m_pin = pin; }

private:
    char m_0[12];
    int m_index;
    char m_16[4];
    CHBString m_name;
    CHBString m_number;
    char m_28[44];
    CHBString m_pin;
};

struct CTelephonyRequest : public CHBRequestMessage {
    CTelephonyParams m_params;
};

class CSGTelephonyProxy : public CHBRequestProxy {
public:
    int storeEntry(const void *owner, const int &index, const CHBString &name, const CHBString &number) __asm__("FUN_0846fb08");
    int enterPin(const void *owner, const CHBString &pin) __asm__("FUN_0846fc74");

private:
    CTelephonyRequest *newRequest(int code) __asm__("FUN_0846f988");
};

int CSGTelephonyProxy::storeEntry(const void *owner, const int &index, const CHBString &name, const CHBString &number)
{
    attach(0x8000000d, ++m_sequence, owner);
    CTelephonyRequest *request = newRequest(25);
    CTelephonyParams &params = request->m_params;
    params.setIndex(index);
    params.setName(name);
    params.setNumber(number);
    request->m_sequence = m_sequence;
    post(request);
    return m_sequence;
}

int CSGTelephonyProxy::enterPin(const void *owner, const CHBString &pin)
{
    attach(0x80000003, ++m_sequence, owner);
    CTelephonyRequest *request = newRequest(16);
    CTelephonyParams &params = request->m_params;
    params.setPin(pin);
    request->m_sequence = m_sequence;
    post(request);
    return m_sequence;
}
