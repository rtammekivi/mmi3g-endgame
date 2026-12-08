/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo ti08600914 __asm__("d_09ce2d74");
extern const char fmt1_08600914[] __asm__("s_0959e470");
extern const char fmt2_08600914[] __asm__("s_0959e460");
int recv08600914(char *, char *, int, int) __asm__("FUN_0808008c");
int errno08600914(char *) __asm__("FUN_08082e10");
int open08600914(char *) __asm__("FUN_08082e38");
void hbAssert08600914(int, const char *) __asm__("FUN_08084cfc");

struct V08600914 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
};
V08600914 *get08600914(char *) __asm__("FUN_086008dc");

int f08600914(char *self) __asm__("FUN_08600914");
int f08600914(char *self)
{
    char *s = self + 44;
    int ret = 0;
    CHBTrace t(&ti08600914);
    char buf[20];
    int n = recv08600914(s, buf, 20, 2000);
    if (t.isEnabled(8) && t.isEnabled(64))
        t.debug(fmt1_08600914, n, 20, errno08600914(s));
    if (errno08600914(s) != 1) {
        if (n == 20)
            get08600914(buf)->v3();
        else if (errno08600914(s) == 2)
            ret = 2000;
        else {
            t.error(fmt1_08600914, n, 20, errno08600914(s));
            if (errno08600914(s) > 2)
                hbAssert08600914(89, fmt2_08600914);
            if (!open08600914(s))
                ret = -1;
        }
    }
    return ret;
}
