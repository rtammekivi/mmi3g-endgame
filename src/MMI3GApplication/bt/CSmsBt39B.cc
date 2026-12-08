/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct Sess39B {
    char m_0[24];
    int m_18;
    char m_1c[12];
    int m_28;
};

struct List39B {
    int m_count;
    int m_4[3];
};

extern const CHBTraceInfo trace089715cc __asm__("d_09d05dcc");
extern const char msg089715cc[] __asm__("s_096f0be8");
Sess39B *getSess39B(void *self) __asm__("FUN_089704f0");
void *getSrc39B(int p) __asm__("FUN_0896807a");
void listCopy39B(List39B *l, void *src) __asm__("FUN_0831b288");
void listFree39B(List39B *l) __asm__("FUN_080728e0");
int *at39B(List39B *l, int i) __asm__("FUN_08073230");
void *getObj39B(int p) __asm__("FUN_08968066");
int *rd39B(void *o, int i) __asm__("FUN_0896dfc0");
void *getHdl39B(int p) __asm__("FUN_08968024");
int send39B(void *o, int a, int *r, int n) __asm__("FUN_089700c0");
void *getObj39C(int p) __asm__("FUN_08968034");
void setErr39C(void *o, int e) __asm__("FUN_08976c64");

class CSms39B {
public:
    void f089715cc() __asm__("FUN_089715cc");

private:
    char m_0[8];
    int m_8;
};

void CSms39B::f089715cc()
{
    CHBTrace trace(&trace089715cc);
    Sess39B *s = getSess39B(this);
    if (s) {
        int want = s->m_18;
        int i = 0;
        List39B l;
        listCopy39B(&l, getSrc39B(m_8));
        int r = 3;
        while (i < l.m_count) {
            if (*at39B(&l, 0) == want)
                r = *rd39B(getObj39B(m_8), 0);
            if (r != 3)
                break;
        }
        if (r != 3) {
            send39B(getHdl39B(m_8), s->m_28, &r, 1);
        } else {
            trace.warning(msg089715cc);
            setErr39C(getObj39C(m_8), 5);
        }
        listFree39B(&l);
    }
}
