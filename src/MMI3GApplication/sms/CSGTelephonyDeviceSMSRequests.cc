/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:  */
#pragma interface

#include "CHBString.h"
#include "CHBRequestProxy.h"

struct CSGTelephonyDeviceSMSRequest : CHBRequestMessage {
    struct SData {
        char m_56[20];
        int m_value76;
        int m_value80;
        int m_value84;
        int m_value88;
        int m_value92;
        CHBString m_value96;
        int m_value100;
    } m_data;
};

class CSGTelephonyDeviceSMSRequests : public CHBRequestProxy {
public:
    int request9(const void *owner, int value80, const int &value84, int value88) __asm__("FUN_08fdfed8");
    int request10(const void *owner, int value76, const int &value92) __asm__("FUN_08fdff3c");
    int request12(const void *owner, const CHBString &value96, int value100) __asm__("FUN_08fdffe4");

private:
    CSGTelephonyDeviceSMSRequest *createRequest(int id) __asm__("FUN_08fdfd98");
};

int CSGTelephonyDeviceSMSRequests::request9(const void *owner, int value80, const int &value84, int value88)
{
    attach(0x80000009, ++m_sequence, owner);
    CSGTelephonyDeviceSMSRequest *request = createRequest(9);
    CSGTelephonyDeviceSMSRequest::SData &data = request->m_data;
    data.m_value80 = value80;
    data.m_value84 = value84;
    data.m_value88 = value88;
    request->m_sequence = m_sequence;
    post(request);
    return m_sequence;
}

int CSGTelephonyDeviceSMSRequests::request10(const void *owner, int value76, const int &value92)
{
    attach(0x8000000b, ++m_sequence, owner);
    CSGTelephonyDeviceSMSRequest *request = createRequest(10);
    CSGTelephonyDeviceSMSRequest::SData &data = request->m_data;
    data.m_value76 = value76;
    data.m_value92 = value92;
    request->m_sequence = m_sequence;
    post(request);
    return m_sequence;
}

int CSGTelephonyDeviceSMSRequests::request12(const void *owner, const CHBString &value96, int value100)
{
    attach(0x8000000d, ++m_sequence, owner);
    CSGTelephonyDeviceSMSRequest *request = createRequest(12);
    CSGTelephonyDeviceSMSRequest::SData &data = request->m_data;
    data.m_value96 = value96;
    data.m_value100 = value100;
    request->m_sequence = m_sequence;
    post(request);
    return m_sequence;
}
