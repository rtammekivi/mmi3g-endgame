/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceAutoplayReqA __asm__("d_09cf8b80");
extern const CHBTraceInfo traceAutoplayReqB __asm__("d_09cf8b8c");
extern const char msgAutoplayReqA[] __asm__("s_095f5108");
extern const char nameAutoplayReqA[] __asm__("s_095f5160");
extern const char nameAutoplayReqB[] __asm__("s_095f5490");

struct CPIPodNameMapper {
    int request(const void *key, const int &value, const CHBString &name, int flag) __asm__("FUN_08454304");
    int request(const void *key, const long long &value, const CHBString &name, int flag) __asm__("FUN_0845422c");
};

struct CPIPodAutoplayInfo {
    char m_pad0[16];
    long long m_16;
    char m_pad24[88];
    int m_112;
};

struct CPIPodAutoplaySub {
    char m_pad0[8];
    CPIPodNameMapper *m_mapper;
    char m_pad12[4];
    CPIPodAutoplayInfo *m_info;
    int m_state;
};

struct CPIPodAutoplayReq {
    void requestA() __asm__("FUN_0878d494");
    void requestB() __asm__("FUN_0878d704");
    void requestC() __asm__("FUN_0878c3f8");

    char m_pad0[0x84];
    char m_key84[0x20];
    char m_keyA4[0x104 - 0xa4];
    char m_key104[0x17c - 0x104];
    CPIPodAutoplaySub m_sub;
    char m_list[4];
};

void autoplayListClear(void *list) __asm__("FUN_0878d2dc");

void CPIPodAutoplayReq::requestA()
{
    autoplayListClear(m_list);
    m_sub.m_state = 1;
    int value = m_sub.m_info->m_112;
    m_sub.m_mapper->request(m_key104, value, CHBString(nameAutoplayReqB), 0);
}

void CPIPodAutoplayReq::requestB()
{
    CHBTrace trace(&traceAutoplayReqB);
    autoplayListClear(m_list);
    m_sub.m_state = 1;
    long long value = m_sub.m_info->m_16;
    m_sub.m_mapper->request(m_key84, value, CHBString(nameAutoplayReqB), 0);
}

void CPIPodAutoplayReq::requestC()
{
    CHBTrace trace(&traceAutoplayReqA);
    m_sub.m_state = 2;
    trace.info(msgAutoplayReqA);
    long long value = m_sub.m_info->m_16;
    m_sub.m_mapper->request(m_keyA4, value, CHBString(nameAutoplayReqA), 0);
}
