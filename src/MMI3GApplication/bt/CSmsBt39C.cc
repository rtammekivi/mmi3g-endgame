/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct List39C {
    int m_count;
    int m_4[3];
};

extern const CHBTraceInfo trace0898a068 __asm__("d_09d06a80");
extern const char msgA0898a068[] __asm__("s_096fd5a8");
extern const char msgB0898a068[] __asm__("s_096fd5b8");
List39C *getList39C(char *p) __asm__("FUN_089a27ea");
void listInit39C(List39C *l) __asm__("FUN_084be93c");
void listFree39C(List39C *l) __asm__("FUN_084bea9c");
void listAdd39C(List39C *l, const int *v) __asm__("FUN_084bf96c");
void listSet39C(char *dst, List39C *l) __asm__("FUN_089a283c");
int *at39C(List39C *l, int i) __asm__("FUN_08989198");
void reset39C(char *p) __asm__("FUN_08989b28");
void send39C(void *o, unsigned id) __asm__("FUN_091420a4");

class CSms39C {
public:
    virtual void p0();
    virtual void p1();
    virtual void p2();
    virtual void p3();
    virtual void p4();
    virtual void p5();
    virtual void p6();
    virtual void p7();
    virtual void p8();
    virtual void p9();
    virtual void p10();
    virtual void p11();
    virtual void p12(int v);
    void f0898a068(int *a) __asm__("FUN_0898a068");

private:
    char m_4[0x144];
    int m_148;
    char m_14c[0x58];
    char *m_1a4;
};

void CSms39C::f0898a068(int *a)
{
    CHBTrace trace(&trace0898a068);
    trace.info(msgA0898a068, *a);
    if (*(int *)((char *)this + 0x14c) != *a) {
        List39C *l = getList39C(m_1a4 + 0x6f8);
        List39C tmp;
        listInit39C(&tmp);
        reset39C((char *)this + 0x94);
        send39C(this, 0xc0000002);
        reset39C((char *)this + 0xdc);
        send39C(this, 0xc0000004);
        reset39C((char *)this + 0x124);
        send39C(this, 0xc0000005);
        for (int i = 0; i < l->m_count; i++) {
            switch (*at39C(l, i)) {
            case 2:
            case 3:
            case 4:
            case 6:
            case 7:
            case 8:
            case 9:
            case 15:
                listAdd39C(&tmp, at39C(l, i));
                break;
            default:
                trace.info(msgB0898a068, *at39C(l, i));
                break;
            }
        }
        listSet39C(m_1a4 + 0x6f8, &tmp);
        listFree39C(&tmp);
    }
    p12(*a);
}
