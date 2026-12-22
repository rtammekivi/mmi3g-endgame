/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN10CMmeRipJobC1Ev=0x0845d0d4 _ZN12CMmeRipNamesC1Ev=0x0845d0ec _ZN16CSGMmeRipPayloadC1ERKS_=0x0845d158 memcpy=0x08049910 __movstrSI12_i4=0x0804d180 */
#include "CHBString.h"

struct CMmeRipAttribute0 {
    char m_0[52];
};

struct CMmeRipResponse0Value1 {
    char m_0[24];
};

struct CMmeRipResponse1Value2 {
    char m_0[32];
};

struct CMmeRipJob {
    CMmeRipJob();
    CMmeRipJob &operator=(const CMmeRipJob &job) __asm__("FUN_0845d064");
    long long m_0;
    long long m_8;
    CHBString m_16;
    int m_20;
};

struct CMmeRipNames {
    CMmeRipNames();
    CMmeRipNames &operator=(const CMmeRipNames &names) __asm__("FUN_0845d0a0");
    CHBString m_0;
    CHBString m_4;
};

class CSGMmeRipPayload {
public:
    CSGMmeRipPayload(const CSGMmeRipPayload &payload);

private:
    CMmeRipAttribute0 m_attribute0;
    CMmeRipJob m_job;
    long long m_attribute2;
    int m_attribute3;
    int m_attribute4;
    CMmeRipNames m_names;
    int m_response0_0;
    CMmeRipResponse0Value1 m_response0_1;
    int m_response1_0;
    int m_response1_1;
    CMmeRipResponse1Value2 m_response1_2;
    int m_response2_0;
};

CSGMmeRipPayload::CSGMmeRipPayload(const CSGMmeRipPayload &payload)
{
    m_attribute0 = payload.m_attribute0;
    m_job = payload.m_job;
    m_attribute2 = payload.m_attribute2;
    m_attribute3 = payload.m_attribute3;
    m_attribute4 = payload.m_attribute4;
    m_names = payload.m_names;
    m_response0_0 = payload.m_response0_0;
    m_response0_1 = payload.m_response0_1;
    m_response1_0 = payload.m_response1_0;
    m_response1_1 = payload.m_response1_1;
    m_response1_2 = payload.m_response1_2;
    m_response2_0 = payload.m_response2_0;
}
