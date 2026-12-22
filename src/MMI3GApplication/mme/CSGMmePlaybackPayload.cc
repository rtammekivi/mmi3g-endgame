/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN22CMmePlaybackAttribute3C1Ev=0x0845fb6c _ZN22CMmePlaybackAttribute0C1Ev=0x0845fbe8 _ZN22CMmePlaybackAttribute6C1Ev=0x0845fcb0 _ZN10CVideoInfoC1Ev=0x083f6544 _ZN23CMmePlaybackAttribute13C1Ev=0x083f652c _ZN23CMmePlaybackAttribute11C1Ev=0x0845fd56 _ZN21CMmePlaybackResponse6C1Ev=0x083f97a4 _ZN27CMmePlaybackResponse5Value0C1Ev=0x083faaa8 _ZN21CSGMmePlaybackPayloadC1ERKS_=0x08463ec0 memcpy=0x08049910 __movstrSI12_i4=0x0804d180 */
struct CMmePlaybackAttribute3 {
    CMmePlaybackAttribute3();
    CMmePlaybackAttribute3 &operator=(const CMmePlaybackAttribute3 &v) __asm__("FUN_0845fb82");
    char m_0[8];
};

struct CMmePlaybackAttribute0 {
    CMmePlaybackAttribute0();
    CMmePlaybackAttribute0 &operator=(const CMmePlaybackAttribute0 &v) __asm__("FUN_0845fc0c");
    char m_0[32];
};

struct CMmePlaybackAttribute6 {
    CMmePlaybackAttribute6();
    CMmePlaybackAttribute6 &operator=(const CMmePlaybackAttribute6 &v) __asm__("FUN_0845fcd0");
    char m_0[24];
};

struct CVideoInfo {
    CVideoInfo();
    CVideoInfo &operator=(const CVideoInfo &v) __asm__("FUN_08f75f20");
    char m_0[20];
};

struct CMmePlaybackAttribute13 {
    CMmePlaybackAttribute13();
    CMmePlaybackAttribute13 &operator=(const CMmePlaybackAttribute13 &v) __asm__("FUN_08f75db8");
    char m_0[24];
};

struct CMmePlaybackAttribute11 {
    CMmePlaybackAttribute11();
    CMmePlaybackAttribute11 &operator=(const CMmePlaybackAttribute11 &v) __asm__("FUN_0845fd72");
    char m_0[16];
};

struct CMmePlaybackAttribute12 {
    char m_0[20];
};

struct CMmePlaybackResponse6 {
    CMmePlaybackResponse6();
    CMmePlaybackResponse6 &operator=(const CMmePlaybackResponse6 &v) __asm__("FUN_084607c8");
    char m_0[20];
};

struct CMmePlaybackResponse5Value0 {
    CMmePlaybackResponse5Value0();
    CMmePlaybackResponse5Value0 &operator=(const CMmePlaybackResponse5Value0 &v) __asm__("FUN_08461880");
    char m_0[48];
};

class CSGMmePlaybackPayload {
public:
    CSGMmePlaybackPayload(const CSGMmePlaybackPayload &payload);

private:
    int m_attribute7;
    CMmePlaybackAttribute3 m_attribute3;
    int m_attribute9;
    CMmePlaybackAttribute0 m_attribute0;
    int m_attribute1;
    int m_attribute2;
    int m_attribute4;
    CMmePlaybackAttribute6 m_attribute6;
    long long m_attribute5;
    long long m_attribute8;
    CVideoInfo m_attribute10;
    CMmePlaybackAttribute13 m_attribute13;
    CMmePlaybackAttribute11 m_attribute11;
    CMmePlaybackAttribute12 m_attribute12;
    int m_response0_0;
    int m_response0_1;
    long long m_response0_2;
    int m_response1_0;
    long long m_response1_1;
    long long m_response1_2;
    long long m_response2;
    long long m_response3;
    int m_response4_0;
    long long m_response4_1;
    CMmePlaybackResponse6 m_response6;
    CMmePlaybackResponse5Value0 m_response5_0;
    int m_response5_1;
};

CSGMmePlaybackPayload::CSGMmePlaybackPayload(const CSGMmePlaybackPayload &payload)
{
    m_attribute7 = payload.m_attribute7;
    m_attribute3 = payload.m_attribute3;
    m_attribute9 = payload.m_attribute9;
    m_attribute0 = payload.m_attribute0;
    m_attribute1 = payload.m_attribute1;
    m_attribute2 = payload.m_attribute2;
    m_attribute4 = payload.m_attribute4;
    m_attribute6 = payload.m_attribute6;
    m_attribute5 = payload.m_attribute5;
    m_attribute8 = payload.m_attribute8;
    m_attribute10 = payload.m_attribute10;
    m_attribute13 = payload.m_attribute13;
    m_attribute11 = payload.m_attribute11;
    m_attribute12 = payload.m_attribute12;
    m_response0_0 = payload.m_response0_0;
    m_response0_1 = payload.m_response0_1;
    m_response0_2 = payload.m_response0_2;
    m_response1_0 = payload.m_response1_0;
    m_response1_1 = payload.m_response1_1;
    m_response1_2 = payload.m_response1_2;
    m_response2 = payload.m_response2;
    m_response3 = payload.m_response3;
    m_response4_0 = payload.m_response4_0;
    m_response4_1 = payload.m_response4_1;
    m_response6 = payload.m_response6;
    m_response5_0 = payload.m_response5_0;
    m_response5_1 = payload.m_response5_1;
}
