/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN28CSPHUsbDeviceInfoStubMessagenwEj=0x0807e738 _ZN28CSPHUsbDeviceInfoStubMessageC1ERKiij=0x085fa36c */
#include "CHBString.h"

struct CUsbDeviceInfo {
    CUsbDeviceInfo &operator=(const CUsbDeviceInfo &info) __asm__("FUN_085f9878");

    signed char m_0;
    signed char m_1;
    signed char m_2;
    signed char m_3;
    signed char m_4;
    short m_6;
    short m_8;
    signed char m_10;
    signed char m_11;
    signed char m_12;
    signed char m_13;
    signed char m_14;
    short m_16;
    CHBString m_20;
    CHBString m_24;
    CHBString m_28;
    CHBString m_32;
    bool m_36;
};

struct CUsbDeviceResponse {
    int m_0[4];
    int m_result;
    CUsbDeviceInfo m_info;
};

struct CSPHUsbDeviceInfoStubMessage {
    CSPHUsbDeviceInfoStubMessage(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();

    int m_0[14];
    CUsbDeviceResponse m_response;
};

struct CUsbStubClient {
    int m_0[2];
    int m_address;
};

struct CUsbStubClientList {
    CUsbStubClient &at(int index) __asm__("FUN_08060c80");
    int m_0;
};

class CSPHUsbDeviceInfoStub {
public:
    void responseDeviceInfo(const CUsbDeviceInfo &info, const int &result) __asm__("FUN_085f9e0c");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, CSPHUsbDeviceInfoStubMessage *message) __asm__("FUN_0806f404");

    int m_0[4];
    CUsbStubClientList m_clients;
};

CUsbDeviceInfo &CUsbDeviceInfo::operator=(const CUsbDeviceInfo &info)
{
    if (&info != this) {
        m_0 = info.m_0;
        m_1 = info.m_1;
        m_2 = info.m_2;
        m_3 = info.m_3;
        m_4 = info.m_4;
        m_6 = info.m_6;
        m_8 = info.m_8;
        m_10 = info.m_10;
        m_11 = info.m_11;
        m_12 = info.m_12;
        m_13 = info.m_13;
        m_14 = info.m_14;
        m_16 = info.m_16;
        m_20 = info.m_20;
        m_24 = info.m_24;
        m_28 = info.m_28;
        m_32 = info.m_32;
        m_36 = info.m_36;
    }
    return *this;
}

void CSPHUsbDeviceInfoStub::responseDeviceInfo(const CUsbDeviceInfo &info, const int &result)
{
    int client = findClient(0x80000000);
    if (client >= 0) {
        CSPHUsbDeviceInfoStubMessage *message = new CSPHUsbDeviceInfoStubMessage(m_clients.at(client).m_address, 0x200, 0x80000000);
        CUsbDeviceResponse &response = message->m_response;
        response.m_info = info;
        response.m_result = result;
        send(client, message);
    }
}
