/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct ExtMed10DevB {
    char m_0[8];
};

class ExtMed10SinkB {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10(char *p, int z);
    virtual void v11(char *p, int z);
    virtual void v12(char *p, int z);
};

int probe09d03c(char *p) __asm__("FUN_0809d03c");

extern const CHBTraceInfo trace085d3b70 __asm__("d_09ce1a14");
ExtMed10DevB *get085d3b70(ExtMed10DevB *p) __asm__("FUN_0874fe9e");
extern const char s0085d3b70[] __asm__("s_0958d284");
extern const char s1085d3b70[] __asm__("s_0958d2a8");
extern const char s2085d3b70[] __asm__("s_0958d318");
extern const char s3085d3b70[] __asm__("s_0958d2f0");
extern const char s4085d3b70[] __asm__("s_0958d3e0");
extern const char s5085d3b70[] __asm__("s_0958d40c");
extern const char s6085d3b70[] __asm__("s_0958d2cc");
extern const char s7085d3b70[] __asm__("s_0958d434");
extern const char s8085d3b70[] __asm__("s_0958d33c");
extern const char s9085d3b70[] __asm__("s_0958d364");
extern const char s10085d3b70[] __asm__("s_0958d38c");
extern const char s11085d3b70[] __asm__("s_0958d3b4");
extern const char sw085d3b70[] __asm__("s_0958d458");

struct ExtMed10SubB085d3b70 {
    char m_0[36];
    int m_v;
};

class ExtMed10PlayerB085d3b70 {
public:
    void f085d3b70() __asm__("FUN_085d3b70");

private:
    char m_0[8];
    ExtMed10SinkB *m_8;
    char m_12[32];
    ExtMed10DevB *m_44;
    char m_48[16];
    ExtMed10SubB085d3b70 m_64;
};

void ExtMed10PlayerB085d3b70::f085d3b70()
{
    CHBTrace trace(&trace085d3b70);
    if (m_44) {
        switch (probe09d03c((char *)get085d3b70(m_44) + 0x1a8)) {
        case 0: trace.info(s0085d3b70); m_64.m_v = 1; break;
        case 1: trace.info(s1085d3b70); m_64.m_v = 2; break;
        case 6: trace.info(s6085d3b70); m_64.m_v = 7; break;
        case 3: trace.info(s3085d3b70); m_64.m_v = 4; break;
        case 2: trace.info(s2085d3b70); m_64.m_v = 3; break;
        case 8: trace.info(s8085d3b70); m_64.m_v = 9; break;
        case 9: trace.info(s9085d3b70); m_64.m_v = 10; break;
        case 10: trace.info(s10085d3b70); m_64.m_v = 11; break;
        case 11: trace.info(s11085d3b70); m_64.m_v = 12; break;
        case 4: trace.info(s4085d3b70); m_64.m_v = 5; break;
        case 5: trace.info(s5085d3b70); m_64.m_v = 6; break;
        case 7: trace.info(s7085d3b70); m_64.m_v = 8; break;
        default: trace.error(sw085d3b70); m_64.m_v = 0; break;
        }
        m_8->v12((char *)this + 100, 0);
    }
}

extern const CHBTraceInfo trace085d3cd8 __asm__("d_09ce1a08");
ExtMed10DevB *get085d3cd8(ExtMed10DevB *p) __asm__("FUN_0874fe8a");
extern const char s0085d3cd8[] __asm__("s_0958d470");
extern const char s2085d3cd8[] __asm__("s_0958d494");
extern const char s3085d3cd8[] __asm__("s_0958d4b8");
extern const char s4085d3cd8[] __asm__("s_0958d4e0");
extern const char s8085d3cd8[] __asm__("s_0958d50c");
extern const char s9085d3cd8[] __asm__("s_0958d534");
extern const char s10085d3cd8[] __asm__("s_0958d55c");
extern const char s11085d3cd8[] __asm__("s_0958d584");
extern const char sw085d3cd8[] __asm__("s_0958d5b0");

struct ExtMed10SubB085d3cd8 {
    char m_0[40];
    int m_v;
};

class ExtMed10PlayerB085d3cd8 {
public:
    void f085d3cd8() __asm__("FUN_085d3cd8");

private:
    char m_0[8];
    ExtMed10SinkB *m_8;
    char m_12[32];
    ExtMed10DevB *m_44;
    char m_48[16];
    ExtMed10SubB085d3cd8 m_64;
};

void ExtMed10PlayerB085d3cd8::f085d3cd8()
{
    CHBTrace trace(&trace085d3cd8);
    if (m_44) {
        switch (probe09d03c((char *)get085d3cd8(m_44) + 0x1a8)) {
        case 0: trace.info(s0085d3cd8); m_64.m_v = 1; break;
        case 2: trace.info(s2085d3cd8); m_64.m_v = 2; break;
        case 3: trace.info(s3085d3cd8); m_64.m_v = 3; break;
        case 4: trace.info(s4085d3cd8); m_64.m_v = 4; break;
        case 8: trace.info(s8085d3cd8); m_64.m_v = 5; break;
        case 9: trace.info(s9085d3cd8); m_64.m_v = 6; break;
        case 10: trace.info(s10085d3cd8); m_64.m_v = 7; break;
        case 11: trace.info(s11085d3cd8); m_64.m_v = 8; break;
        default: trace.error(sw085d3cd8); m_64.m_v = 0; break;
        }
        m_8->v10((char *)this + 104, 0);
    }
}

extern const CHBTraceInfo trace085d3e0c __asm__("d_09ce19fc");
ExtMed10DevB *get085d3e0c(ExtMed10DevB *p) __asm__("FUN_0874feb2");
extern const char s0085d3e0c[] __asm__("s_0958d5c8");
extern const char s2085d3e0c[] __asm__("s_0958d5e8");
extern const char s3085d3e0c[] __asm__("s_0958d608");
extern const char s4085d3e0c[] __asm__("s_0958d62c");
extern const char s8085d3e0c[] __asm__("s_0958d654");
extern const char s9085d3e0c[] __asm__("s_0958d678");
extern const char s10085d3e0c[] __asm__("s_0958d69c");
extern const char s11085d3e0c[] __asm__("s_0958d6c0");
extern const char sw085d3e0c[] __asm__("s_0958d6e8");

struct ExtMed10SubB085d3e0c {
    char m_0[44];
    int m_v;
};

class ExtMed10PlayerB085d3e0c {
public:
    void f085d3e0c() __asm__("FUN_085d3e0c");

private:
    char m_0[8];
    ExtMed10SinkB *m_8;
    char m_12[32];
    ExtMed10DevB *m_44;
    char m_48[16];
    ExtMed10SubB085d3e0c m_64;
};

void ExtMed10PlayerB085d3e0c::f085d3e0c()
{
    CHBTrace trace(&trace085d3e0c);
    if (m_44) {
        switch (probe09d03c((char *)get085d3e0c(m_44) + 0x1a8)) {
        case 0: trace.info(s0085d3e0c); m_64.m_v = 1; break;
        case 2: trace.info(s2085d3e0c); m_64.m_v = 2; break;
        case 3: trace.info(s3085d3e0c); m_64.m_v = 3; break;
        case 4: trace.info(s4085d3e0c); m_64.m_v = 4; break;
        case 8: trace.info(s8085d3e0c); m_64.m_v = 5; break;
        case 9: trace.info(s9085d3e0c); m_64.m_v = 6; break;
        case 10: trace.info(s10085d3e0c); m_64.m_v = 7; break;
        case 11: trace.info(s11085d3e0c); m_64.m_v = 8; break;
        default: trace.error(sw085d3e0c); m_64.m_v = 0; break;
        }
        m_8->v11((char *)this + 108, 0);
    }
}
