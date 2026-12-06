/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN16CPIPodTrackInfoAC2Ev=0x087875c4 _ZN16CPIPodTrackInfoBC2Ev=0x0878f5bc _ZN16CPIPodTrackInfoCC2Ev=0x087b7858 _ZN9CHBStringaSERKS_=0x080641d0 */
#include "CHBString.h"

struct CPIPodTrackInfoA {
    CPIPodTrackInfoA();
    int m_0[2];
    CHBString m_title;
    int m_12;
    CHBString m_artist;
    int m_20[4];
    CHBString m_36;
    CHBString m_40;
    CHBString m_44;
    CHBString m_48;
    CHBString m_52;
    CHBString m_56;
    CHBString m_60;
};

struct CPIPodTrackInfoB {
    CPIPodTrackInfoB();
    int m_0[2];
    CHBString m_title;
    int m_12;
    CHBString m_artist;
    int m_20[4];
    CHBString m_36;
    CHBString m_40;
    CHBString m_44;
    CHBString m_48;
    CHBString m_52;
    CHBString m_56;
    CHBString m_60;
};

struct CPIPodTrackInfoC {
    CPIPodTrackInfoC();
    int m_0[2];
    CHBString m_title;
    int m_12;
    CHBString m_artist;
    int m_20[4];
    CHBString m_36;
    CHBString m_40;
    CHBString m_44;
    CHBString m_48;
    CHBString m_52;
    CHBString m_56;
    CHBString m_60;
};

CPIPodTrackInfoA::CPIPodTrackInfoA() {}
CPIPodTrackInfoB::CPIPodTrackInfoB() {}
CPIPodTrackInfoC::CPIPodTrackInfoC() {}

extern const char fmtMediaKey[] __asm__("s_095f44e0");
extern const char fmtId[] __asm__("s_095f4ef4");

struct CPIPodPair2 {
    int m_0;
    int m_4;
};

struct CPIPodNamed {
    CHBString mediaKey() __asm__("FUN_0878a75c");
    void formatId(CHBString &out) __asm__("FUN_0878bdc0");

    char m_pad0[68];
    CPIPodPair2 m_key;
};

CHBString CPIPodNamed::mediaKey()
{
    CHBString s;
    const CPIPodPair2 &k = m_key;
    s.format(fmtMediaKey, k);
    return s;
}

void CPIPodNamed::formatId(CHBString &out)
{
    out.format(fmtId, *(unsigned *)this & 0xffffff);
}

struct CPIPodNameSource {
    void fill(CHBString &out) __asm__("FUN_0878f378");
    CHBString name() __asm__("FUN_0878c570");
};

CHBString CPIPodNameSource::name()
{
    CHBString s;
    fill(s);
    return s;
}

struct CPIPodCountdown2 {
    void decrement() __asm__("FUN_087b5aa0");
    int m_value;
};

void CPIPodCountdown2::decrement()
{
    int v = m_value;
    if (v > 0)
        v--;
    else
        v = 0;
    m_value = v;
}

void ipodReset(int a, int b) __asm__("FUN_087b13b8");
void ipodTrace(const void *info, int x) __asm__("FUN_080765f8");
extern char ipodTraceInfo[] __asm__("d_09cf9c20");

void ipodResetDefault() __asm__("FUN_087b186c");
void ipodTraceDefault(int x) __asm__("FUN_087b18c0");

void ipodResetDefault()
{
    ipodReset(0, 0xffff);
}

void ipodTraceDefault(int x)
{
    ipodTrace(ipodTraceInfo, x);
}

struct CPIPodSelection {
    CPIPodPair2 m_ab;
    CHBString m_name;
};

extern const CHBString ipodEmptyName2 __asm__("d_09a6b4c0");

struct CPIPodFolderSelect {
    void set(const CPIPodSelection &s) __asm__("FUN_087b78e8");
    void clear() __asm__("FUN_087b7914");

    char m_pad[0x3a8];
    int m_flag;
    CPIPodPair2 m_ab;
    CHBString m_name;
};

void CPIPodFolderSelect::set(const CPIPodSelection &s)
{
    m_flag = 1;
    m_ab = s.m_ab;
    m_name = s.m_name;
}

void CPIPodFolderSelect::clear()
{
    m_flag = 0;
    CPIPodPair2 zero = { 0, 0 };
    m_ab = zero;
    m_name = ipodEmptyName2;
}

struct CPIPodKeyList {
    int find(const unsigned long long &key) __asm__("FUN_0878801a");

    int m_count;
    int m_capacity;
    unsigned long long *m_data;
};

int CPIPodKeyList::find(const unsigned long long &key)
{
    int i = -1;
    if (m_count > 0) {
        i = m_count;
        while (--i != -1 && !(key == m_data[i]))
            ;
    }
    return i;
}

struct CPIPodKeyList2 {
    int find(const unsigned long long &key) __asm__("FUN_087b96b4");

    int m_count;
    int m_capacity;
    unsigned long long *m_data;
};

int CPIPodKeyList2::find(const unsigned long long &key)
{
    int i = -1;
    if (m_count > 0) {
        i = m_count;
        while (--i != -1 && !(key == m_data[i]))
            ;
    }
    return i;
}

struct CPIPodKeyCompare {
    int compare(const unsigned long long &a, const unsigned long long &b) __asm__("FUN_087bd150");
};

int CPIPodKeyCompare::compare(const unsigned long long &a, const unsigned long long &b)
{
    if (a > b)
        return -1;
    return b > a;
}
