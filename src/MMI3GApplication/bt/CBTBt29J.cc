/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

class CBthsHmiCtrl29J {
public:
    int bthsId() const __asm__("FUN_08825314");
};

class CBthsPhonebook29J {
public:
    int f088382d8(int a) __asm__("FUN_088382d8");
    void f08834b3c() __asm__("FUN_08834b3c");

private:
    char m_0[0x14];
    char m_14[0x30 - 0x14];
    char m_30[0x40 - 0x30];
    char m_40[12];
    CBthsHmiCtrl29J *m_hmi40;
    char m_50[0x300 - 0x50];
    CBthsHmiCtrl29J *m_hmi;
};

extern const CHBTraceInfo trace088382d8 __asm__("d_09cfd64c");
extern const char msg088382d8[] __asm__("s_09663a50");
int sub8836478(char *o) __asm__("FUN_08836478");
int sub8836438(char *o, int a, int b) __asm__("FUN_08836438");

int CBthsPhonebook29J::f088382d8(int a)
{
    CHBTrace trace(&trace088382d8);
    if (trace.isEnabled(64))
        trace.debug(msg088382d8, m_hmi->bthsId());
    if (a == 0)
        sub8836478((char *)this + 56);
    else
        sub8836438((char *)this + 56, a, 0);
    return 1;
}

extern const CHBTraceInfo trace08834b3c __asm__("d_09cfd19c");
extern const char msg08834b3c[] __asm__("s_09661d1c");
void sub8833f1c(char *o) __asm__("FUN_08833f1c");
int *sub8834b18(char *o) __asm__("FUN_08834b18");
int sub8832168(char *o, int v) __asm__("FUN_08832168");

void CBthsPhonebook29J::f08834b3c()
{
    CHBTrace trace(&trace08834b3c);
    if (trace.isEnabled(64))
        trace.debug(msg08834b3c, m_hmi40->bthsId());
    char *list = (char *)this + 108;
    sub8833f1c(list);
    if (*(int *)list > 0) {
        char *d = (char *)this + 124;
        int v = *sub8834b18(list);
        *(int *)(d + 16) = v;
        sub8832168((char *)this + 20, v);
    }
}
