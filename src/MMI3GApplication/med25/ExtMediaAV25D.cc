/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBClientBase.h"
#include "CHBTrace.h"

struct E08426d88 {
    unsigned char a;
    unsigned char b;
    unsigned char c[10];
};

struct T08426d88 {
    unsigned char a;
    unsigned char b;
    char c;
};

extern const char vt08426d88[] __asm__("d_095100a0");
extern const CHBTraceInfo ti08426d88 __asm__("d_09cdb948");
extern const char f0_08426d88[] __asm__("s_09510324");
extern const char f1_08426d88[] __asm__("s_09510364");
extern const char sd_08426d88[] __asm__("s_0951043c");
extern const char s0_08426d88[] __asm__("s_095103d0");
extern const char s1_08426d88[] __asm__("s_095103dc");
extern const char s2_08426d88[] __asm__("s_095103c4");
extern const char s3_08426d88[] __asm__("s_095103e8");
extern const char s4_08426d88[] __asm__("s_095103f4");
extern const char s5_08426d88[] __asm__("s_095103b8");
extern const char s6_08426d88[] __asm__("s_0951040c");
extern const char s7_08426d88[] __asm__("s_09510418");
extern const char s8_08426d88[] __asm__("s_09510400");
extern const char s9_08426d88[] __asm__("s_09510424");
extern const char s255_08426d88[] __asm__("s_09510430");
extern const char f2_08426d88[] __asm__("s_09510450");
extern const char f3_08426d88[] __asm__("s_09510458");
extern const char f4_08426d88[] __asm__("s_0951045c");
extern const char f5_08426d88[] __asm__("s_095104bc");
extern const char file_08426d88[] __asm__("s_0951050c");
extern const unsigned char cntA_08426d88 __asm__("d_095d00a8");
extern const unsigned char cntB_08426d88 __asm__("d_095d00a0");
extern const E08426d88 tabE_08426d88[] __asm__("d_09cf5a5c");
extern const T08426d88 tabT_08426d88[] __asm__("d_095d0070");
int chk_08426d88(char *) __asm__("FUN_08426bf0");

void f08426d88(char *self) __asm__("FUN_08426d88");
void f08426d88(char *self)
{
    *(const char **)self = vt08426d88;
    CHBTrace t(&ti08426d88);
    t.info(f0_08426d88);
    for (unsigned char i = 0; i < cntA_08426d88; i++) {
        t.info(f1_08426d88, i, tabE_08426d88[i].a);
        for (unsigned char j = 0; j < 10; j++) {
            const char *s;
            switch (tabE_08426d88[i].c[j]) {
            case 5: s = s5_08426d88; break;
            case 2: s = s2_08426d88; break;
            case 0: s = s0_08426d88; break;
            case 1: s = s1_08426d88; break;
            case 3: s = s3_08426d88; break;
            case 4: s = s4_08426d88; break;
            case 8: s = s8_08426d88; break;
            case 6: s = s6_08426d88; break;
            case 7: s = s7_08426d88; break;
            case 9: s = s9_08426d88; break;
            case 255: s = s255_08426d88; break;
            default: s = sd_08426d88; break;
            }
            t.info(f2_08426d88, s);
        }
        t.info(f3_08426d88);
    }
    for (unsigned char i = 0; i < cntB_08426d88; i++)
        t.info(f4_08426d88, i, tabT_08426d88[i].a, tabT_08426d88[i].b, tabT_08426d88[i].c);
    if (!chk_08426d88(self)) {
        t.error(f5_08426d88);
        hbAssertFailed(62, file_08426d88);
    }
}
