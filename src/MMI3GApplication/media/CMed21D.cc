/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mme */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#pragma interface
#include "CHBTrace.h"
#include "CPMediaPlayerPresCtrlDefaultImpl.h"

extern const CHBTraceInfo t087a6a40 __asm__("d_09cf9798");
extern const char m087a6a40[] __asm__("s_0960425c");
const char *name087a6a40(int v) __asm__("FUN_09077b74");

struct E087a6a40 {
    unsigned long long m_id;
    int m_8;
    int m_12;
};

struct List087a6a40 {
    int m_count;
    E087a6a40 *at(int i) __asm__("FUN_087a6390");
};

struct Peer087a6a40 {
    char m_pad[0xd0];
    int m_d0;
    char m_pad2[0xe0 - 0xd4];
    CPFolderPath m_e0;
    void update(int *flag) __asm__("FUN_0877510c");
};

struct Cls087a6a40 {
    void f(int *a, int *b) __asm__("FUN_087a6a40");
    char m_pad[4];
    Peer087a6a40 *m_4;
    char m_pad8[104 - 8];
    int m_104;
    List087a6a40 m_108;
};

void Cls087a6a40::f(int *a, int *b)
{
    CHBTrace trace(&t087a6a40);
    if (m_4->m_d0) {
        trace.info(m087a6a40, name087a6a40(m_104), *b, *a);
        if (m_104) {
            CPFolderPath &path = m_4->m_e0;
            if (path.m_count > 1) {
                List087a6a40 &list = m_108;
                for (int i = 0; i < list.m_count; i++) {
                    if (path[1].m_id == list.at(i)->m_id) {
                        list.at(i)->m_12 = *b;
                        break;
                    }
                }
            }
        }
    }
    int flag = *a == 1;
    m_4->update(&flag);
}
