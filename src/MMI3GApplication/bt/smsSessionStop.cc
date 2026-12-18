/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace08981878 __asm__("d_09d061b8");
extern const char m1_08981878[] __asm__("s_096f701c");
extern const char m2_08981878[] __asm__("s_096f7044");
extern const char m3_08981878[] __asm__("s_096f7064");
void clear08981878(char *l) __asm__("FUN_089806bc");
void reset08981878(char *p) __asm__("FUN_08981848");
void notify08981878(void *self, unsigned id) __asm__("FUN_091b39c0");
void stop08981878(char *t) __asm__("FUN_08094a38");
void send08981878(char *p, int v) __asm__("FUN_08988694");

struct St08981878 {
    int m_0;
    int m_4;
};
class S08981878 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void setA(const int &v);
    virtual void setB(const int &v);
    void stop() __asm__("FUN_08981878");
};

void S08981878::stop()
{
    CHBTrace trace(&trace08981878);
    char *self = (char *)this;
    char *p = self + 0x108;
    char *l = self + 0xdc;
    if (*(int *)l > 0) {
        clear08981878(l);
        reset08981878(p);
        notify08981878(this, 0xc0000007);
        notify08981878(this, 0xc0000008);
    }
    stop08981878(self + 0xee4);
    trace.info(m1_08981878);
    setA(0);
    trace.info(m2_08981878);
    setB(1);
    St08981878 *st = (St08981878 *)(self + 108);
    __asm__("" : "+r"(st));
    if (st->m_4 != 4) {
        trace.info(m3_08981878);
        send08981878(self + 0xd04, 1);
    }
}
