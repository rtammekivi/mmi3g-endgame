/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct ExtMed10DevD {
    char m_0[8];
};

class ExtMed10TargetD {
public:
    int test085d3360(int v) __asm__("FUN_085d2054");
    int test085d34f4(int v) __asm__("FUN_085d2104");
    int test085d3688(int v) __asm__("FUN_085d20ac");
};

bool probe0809e23c(char *p) __asm__("FUN_0809e23c");
int check8c6d43a(ExtMed10TargetD *p) __asm__("FUN_08c6d43a");

extern const CHBTraceInfo trace085d3360 __asm__("d_09ce1b28");
ExtMed10TargetD *get085d3360(ExtMed10DevD *p) __asm__("FUN_0874fe8a");
extern const char sA085d3360[] __asm__("s_0958cccc");
extern const char sB085d3360[] __asm__("s_0958ccf4");
extern const char sE085d3360[] __asm__("s_0958ce08");
extern const char sF085d3360[] __asm__("s_0958ce48");
extern const char s0085d3360[] __asm__("s_0958cd10");
extern const char s1085d3360[] __asm__("s_0958cd30");
extern const char s2085d3360[] __asm__("s_0958cd50");
extern const char s3085d3360[] __asm__("s_0958cd74");
extern const char s4085d3360[] __asm__("s_0958cd9c");
extern const char s5085d3360[] __asm__("s_0958cdbc");
extern const char s7085d3360[] __asm__("s_0958cde0");

struct ExtMed10SubD085d3360 {
    char m_0[40];
    int m_v;
};

class ExtMed10PlayerD085d3360 {
public:
    int f085d3360(const int *req) __asm__("FUN_085d3360");

private:
    char m_0[44];
    ExtMed10DevD *m_44;
    char m_48[16];
    ExtMed10SubD085d3360 m_64;
};

int ExtMed10PlayerD085d3360::f085d3360(const int *req)
{
    CHBTrace trace(&trace085d3360);
    trace.info(sA085d3360);
    if (m_44) {
    if (*req == m_64.m_v) {
        if (probe0809e23c((char *)get085d3360(m_44) + 0x1a8)) {
            trace.info(sB085d3360, m_64.m_v);
            return 0;
        }
    }
    int v;
    switch (*req) {
    case 1: trace.info(s0085d3360); v = 0; break;
    case 2: trace.info(s1085d3360); v = 2; break;
    case 3: trace.info(s2085d3360); v = 3; break;
    case 4: trace.info(s3085d3360); v = 4; break;
    case 5: trace.info(s4085d3360); v = 8; break;
    case 6: trace.info(s5085d3360); v = 9; break;
    case 7: trace.info(s5085d3360); v = 10; break;
    case 8: trace.info(s7085d3360); v = 11; break;
    default:
        trace.error(sE085d3360, *req);
        return 70;
    }
    if (!get085d3360(m_44)->test085d3360(v) || !check8c6d43a(get085d3360(m_44))) {
        trace.error(sF085d3360);
        return 70;
    }
    return 0;
    }
    return 70;
}

extern const CHBTraceInfo trace085d34f4 __asm__("d_09ce1b1c");
ExtMed10TargetD *get085d34f4(ExtMed10DevD *p) __asm__("FUN_0874feb2");
extern const char sA085d34f4[] __asm__("s_0958ce6c");
extern const char sB085d34f4[] __asm__("s_0958ce90");
extern const char sE085d34f4[] __asm__("s_0958ceac");
extern const char sF085d34f4[] __asm__("s_0958ce48");
extern const char s0085d34f4[] __asm__("s_0958cd10");
extern const char s1085d34f4[] __asm__("s_0958cd30");
extern const char s2085d34f4[] __asm__("s_0958cd50");
extern const char s3085d34f4[] __asm__("s_0958cd74");
extern const char s4085d34f4[] __asm__("s_0958cd9c");
extern const char s5085d34f4[] __asm__("s_0958cdbc");
extern const char s7085d34f4[] __asm__("s_0958cde0");

struct ExtMed10SubD085d34f4 {
    char m_0[44];
    int m_v;
};

class ExtMed10PlayerD085d34f4 {
public:
    int f085d34f4(const int *req) __asm__("FUN_085d34f4");

private:
    char m_0[44];
    ExtMed10DevD *m_44;
    char m_48[16];
    ExtMed10SubD085d34f4 m_64;
};

int ExtMed10PlayerD085d34f4::f085d34f4(const int *req)
{
    CHBTrace trace(&trace085d34f4);
    trace.info(sA085d34f4);
    if (m_44) {
    if (*req == m_64.m_v) {
        if (probe0809e23c((char *)get085d34f4(m_44) + 0x1a8)) {
            trace.info(sB085d34f4, m_64.m_v);
            return 0;
        }
    }
    int v;
    switch (*req) {
    case 1: trace.info(s0085d34f4); v = 0; break;
    case 2: trace.info(s1085d34f4); v = 2; break;
    case 3: trace.info(s2085d34f4); v = 3; break;
    case 4: trace.info(s3085d34f4); v = 4; break;
    case 5: trace.info(s4085d34f4); v = 8; break;
    case 6: trace.info(s5085d34f4); v = 9; break;
    case 7: trace.info(s5085d34f4); v = 10; break;
    case 8: trace.info(s7085d34f4); v = 11; break;
    default:
        trace.error(sE085d34f4, *req);
        return 70;
    }
    if (!get085d34f4(m_44)->test085d34f4(v) || !check8c6d43a(get085d34f4(m_44))) {
        trace.error(sF085d34f4);
        return 70;
    }
    return 0;
    }
    return 70;
}

extern const CHBTraceInfo trace085d3688 __asm__("d_09ce1b10");
ExtMed10TargetD *get085d3688(ExtMed10DevD *p) __asm__("FUN_0874fe9e");
extern const char sA085d3688[] __asm__("s_0958cee8");
extern const char sB085d3688[] __asm__("s_0958cf10");
extern const char sE085d3688[] __asm__("s_0958d0ec");
extern const char sF085d3688[] __asm__("s_0958d12c");
extern const char s0085d3688[] __asm__("s_0958cf2c");
extern const char s1085d3688[] __asm__("s_0958cf50");
extern const char s2085d3688[] __asm__("s_0958cfcc");
extern const char s3085d3688[] __asm__("s_0958cfa0");
extern const char s4085d3688[] __asm__("s_0958d084");
extern const char s5085d3688[] __asm__("s_0958d0ac");
extern const char s6085d3688[] __asm__("s_0958cf78");
extern const char s7085d3688[] __asm__("s_0958d0d0");
extern const char s8085d3688[] __asm__("s_0958cff4");
extern const char s9085d3688[] __asm__("s_0958d014");
extern const char s10085d3688[] __asm__("s_0958d038");
extern const char s11085d3688[] __asm__("s_0958d05c");

struct ExtMed10SubD085d3688 {
    char m_0[36];
    int m_v;
};

class ExtMed10PlayerD085d3688 {
public:
    int f085d3688(const int *req) __asm__("FUN_085d3688");

private:
    char m_0[44];
    ExtMed10DevD *m_44;
    char m_48[16];
    ExtMed10SubD085d3688 m_64;
};

int ExtMed10PlayerD085d3688::f085d3688(const int *req)
{
    CHBTrace trace(&trace085d3688);
    trace.info(sA085d3688);
    if (m_44) {
    if (*req == m_64.m_v) {
        if (probe0809e23c((char *)get085d3688(m_44) + 0x1a8)) {
            trace.info(sB085d3688, m_64.m_v);
            return 0;
        }
    }
    int v;
    switch (*req) {
    case 1: trace.info(s0085d3688); v = 0; break;
    case 2: trace.info(s1085d3688); v = 1; break;
    case 7: trace.info(s6085d3688); v = 6; break;
    case 4: trace.info(s3085d3688); v = 3; break;
    case 3: trace.info(s2085d3688); v = 2; break;
    case 9: trace.info(s8085d3688); v = 8; break;
    case 10: trace.info(s9085d3688); v = 9; break;
    case 11: trace.info(s10085d3688); v = 10; break;
    case 12: trace.info(s11085d3688); v = 11; break;
    case 5: trace.info(s4085d3688); v = 4; break;
    case 6: trace.info(s5085d3688); v = 5; break;
    case 8: trace.info(s7085d3688); v = 7; break;
    default:
        trace.error(sE085d3688, *req);
        return 70;
    }
    if (!get085d3688(m_44)->test085d3688(v) || !check8c6d43a(get085d3688(m_44))) {
        trace.error(sF085d3688);
        return 70;
    }
    return 0;
    }
    return 70;
}
