/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace08792430 __asm__("d_09cf8c88");
extern const char fmtDebug08792430[] __asm__("s_095f8404");
extern const char fmtInfo08792430[] __asm__("s_095f844c");

struct Ent08792430 {
    int m_0;
    int m_4;
    char m_pad8[4];
    char m_c;
    char m_d;
    char m_pade[2];
    int m_10;
};

struct List08792430 {
    int m_count;
    Ent08792430 *at(int i) __asm__("FUN_083f39c0");
};

struct Info08792430 {
    int m_0;
    int m_4;
    int m_8;
    int m_c;
    int m_10;
};

const char *nameA08792430(int v) __asm__("FUN_0879e634");
const char *nameB08792430(int v) __asm__("FUN_0879e5a4");
const char *nameC08792430(int v) __asm__("FUN_0879e6c4");

struct Sink08792430 {
    void put(const Info08792430 &i) __asm__("FUN_08792414");
    void reset() __asm__("FUN_087922c0");
};

struct Owner08792430 {
    void post(unsigned id) __asm__("FUN_09183c24");
    void postElse(unsigned id) __asm__("FUN_091832a8");
};

struct Src08792430 {
    char m_pad[0x98];
    List08792430 m_98;
    char m_pad9c[0x114 - 0x98 - sizeof(List08792430)];
    int m_114;
};

struct Cls08792430 {
    void f() __asm__("FUN_08792430");

    char m_pad0[8];
    Owner08792430 *m_8;
    char m_pad0c[4];
    Src08792430 *m_10;
};

void Cls08792430::f()
{
    CHBTrace trace(&trace08792430);
    int state = m_10->m_114;
    List08792430 *list = &m_10->m_98;
    if (state == 2) {
        Sink08792430 *sink = (Sink08792430 *)((char *)m_8 + 0x1a8);
        sink->reset();
        for (int i = 0; i < list->m_count; i++) {
            Ent08792430 *e = list->at(i);
            if (trace.isEnabled(64))
                trace.debug(fmtDebug08792430, e->m_c, e->m_d, nameA08792430(e->m_4), nameB08792430(e->m_0),
                            nameC08792430(e->m_10));
            int kind = 0;
            switch (e->m_4) {
            case 0:
                kind = 1;
                break;
            case 1:
            case 2:
                kind = 2;
                break;
            case 3:
            case 4:
                kind = 3;
                break;
            case 5:
            case 6:
                kind = 4;
                break;
            case 7:
                kind = 5;
                break;
            case 8:
                kind = 5;
                break;
            }
            Info08792430 info;
            info.m_0 = *(unsigned short *)&e->m_c;
            info.m_4 = kind;
            info.m_8 = e->m_0;
            info.m_c = 1234;
            info.m_10 = e->m_10;
            sink->put(info);
        }
        m_8->post(0xc000000c);
    } else {
        trace.info(fmtInfo08792430);
        m_8->postElse(0xc000000c);
    }
}
