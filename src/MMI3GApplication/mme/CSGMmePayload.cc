/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN14CMmeAttribute0C1Ev=0x083e4530 _ZN13CSGMmePayloadC1ERKS_=0x08466ddc memcpy=0x08049910 __movstrSI12_i4=0x0804d180 */
#include "CHBString.h"

struct CMmeAttribute0 {
    CMmeAttribute0();
    CMmeAttribute0 &operator=(const CMmeAttribute0 &v) __asm__("FUN_08464d0c");
    char m_0[36];
};

struct CMmeResponse1Value5 {
    char m_0[28];
};

class CSGMmePayload {
public:
    CSGMmePayload(const CSGMmePayload &payload);

private:
    int m_attribute1;
    CMmeAttribute0 m_attribute0;
    int m_attribute4;
    CHBString m_attribute2;
    int m_attribute3;
    int m_response1_0;
    long long m_response1_1;
    int m_response1_2;
    int m_response1_3;
    int m_response1_4;
    CMmeResponse1Value5 m_response1_5;
    int m_response0_0;
    int m_response0_1;
    long long m_response0_2;
    long long m_response2;
    int m_response4_0;
    long long m_response4_2;
    int m_response4_3;
    int m_response4_4;
    int m_response4_5;
};

CSGMmePayload::CSGMmePayload(const CSGMmePayload &payload)
{
    m_attribute1 = payload.m_attribute1;
    m_attribute0 = payload.m_attribute0;
    m_attribute4 = payload.m_attribute4;
    m_attribute2 = payload.m_attribute2;
    m_attribute3 = payload.m_attribute3;
    m_response1_0 = payload.m_response1_0;
    m_response1_1 = payload.m_response1_1;
    m_response1_2 = payload.m_response1_2;
    m_response1_3 = payload.m_response1_3;
    m_response1_4 = payload.m_response1_4;
    m_response1_5 = payload.m_response1_5;
    m_response0_0 = payload.m_response0_0;
    m_response0_1 = payload.m_response0_1;
    m_response0_2 = payload.m_response0_2;
    m_response2 = payload.m_response2;
    m_response4_0 = payload.m_response4_0;
    m_response4_2 = payload.m_response4_2;
    m_response4_3 = payload.m_response4_3;
    m_response4_4 = payload.m_response4_4;
    m_response4_5 = payload.m_response4_5;
}
