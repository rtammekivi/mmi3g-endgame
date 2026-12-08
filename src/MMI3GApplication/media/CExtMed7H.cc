/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 */
#include "CHBTrace.h"

struct ExtMed7Sub {
    char m_0[36];
    int m_36;
};

extern int glob085ddd88 __asm__("d_09a38380");
extern const CHBTraceInfo trace085ddd88 __asm__("d_09ce1cf0");
extern const char textA085ddd88[] __asm__("s_095927a8");
extern const char textB085ddd88[] __asm__("s_095927c0");
int open085ddd88(int a, int b) __asm__("FUN_0804cc5c");
void init085ddd88(void *p) __asm__("FUN_085dd3a0");
int attach085ddd88(void *p, const char *s) __asm__("FUN_085ddd60");
void init2085ddd88(void *p) __asm__("FUN_085dd3bc");
void post085ddd88(void *self, unsigned id) __asm__("FUN_085f866c");

class ExtMed7Dev {
public:
    int f085ddd88() __asm__("FUN_085ddd88");
};

int ExtMed7Dev::f085ddd88()
{
    CHBTrace trace(&trace085ddd88);
    char *self = (char *)this;
    ExtMed7Sub *sub = (ExtMed7Sub *)(self + 188);
    sub->m_36 = open085ddd88(glob085ddd88, 2);
    if (sub->m_36 != -1) {
        trace.info(textA085ddd88, glob085ddd88);
        init085ddd88(self + 192);
        *(short *)(self + 228) = attach085ddd88(self + 224, textB085ddd88);
        init2085ddd88(self + 208);
        void (*post)(void *, unsigned) = post085ddd88;
        post(self, 0xc0000000);
        post(self, 0xc0000001);
        return 1;
    }
    return 0;
}

struct ExtMed7Sub2 {
    char m_0[40];
    void *m_40;
};

extern const CHBTraceInfo trace085dde6c __asm__("d_09ce1ce4");
extern const char textA085dde6c[] __asm__("s_095927e0");
extern const char textB085dde6c[] __asm__("s_09592804");
void use085dde6c(void *p) __asm__("FUN_08094a38");
void fini085dde6c(void *p) __asm__("FUN_08094ab4");
void post2085dde6c(void *self, unsigned id, int *v) __asm__("FUN_085f80f8");

class ExtMed7Dev2 {
public:
    void f085dde6c() __asm__("FUN_085dde6c");
};

void ExtMed7Dev2::f085dde6c()
{
    CHBTrace trace(&trace085dde6c);
    char *self = (char *)this;
    trace.info(textA085dde6c);
    short *count = (short *)(self + 288);
    ++*count;
    ExtMed7Dev *dev = (ExtMed7Dev *)this;
    if (dev->f085ddd88() || (unsigned)*count > 40) {
        trace.info(textB085dde6c, (unsigned short)*count);
        ExtMed7Sub2 *sub = (ExtMed7Sub2 *)(self + 252);
        use085dde6c(sub->m_40);
        void *o = sub->m_40;
        if (o) {
            fini085dde6c(o);
            ::operator delete(o);
        }
        sub->m_40 = 0;
    }
    if ((unsigned)*(short *)(self + 288) > 40) {
        void (*post)(void *, unsigned, int *) = post2085dde6c;
        int a = 3;
        post(self, 0xc0000000, &a);
        int b = 3;
        post(self, 0xc0000001, &b);
    }
}
