/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN10CStrList93C1Ev=0x080642b0 _ZN10CStrList93D1Ev=0x0804d4b0 */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo trace_3888 __asm__("d_09cdd180");
extern const char s_3888_oa[] __asm__("s_09524680");
extern const char s_3888_init[] __asm__("s_09524690");
extern const char s_3888_hash[] __asm__("s_09524694");
extern int g_cfg_3888 __asm__("d_09cdd138");
extern int g_ki0_3888 __asm__("d_09cdd128");
extern int g_ki1_3888 __asm__("d_09cdd118");
extern int g_ks0_3888 __asm__("d_09cdd108");
extern int g_ks1_3888 __asm__("d_09cdd0f8");
extern int g_ks2_3888 __asm__("d_09cdd0e8");
extern int g_ks3_3888 __asm__("d_09cdd0d8");
extern int g_ks4_3888 __asm__("d_09cdd0c8");
extern int g_ks5_3888 __asm__("d_09cdd0b8");
extern int g_ks6_3888 __asm__("d_09cdd0a8");
extern int g_ks7_3888 __asm__("d_09cdd098");
extern int g_ks8_3888 __asm__("d_09cdd088");
extern int g_ks9_3888 __asm__("d_09cdd078");
extern int g_cb_3888 __asm__("d_09cdd068");

struct CStrList93 {
    CStrList93();
    ~CStrList93();
    void push(const CHBString &) __asm__("FUN_08064d54");
    char m[16];
};

extern "C" void *F084c8784(const char *) __asm__("FUN_084c8784");
extern "C" void F0807c07c(void *, void *, int *) __asm__("FUN_0807c07c");
extern "C" void F0807c09c(void *, void *, CHBString *) __asm__("FUN_0807c09c");
extern "C" int F0813706c(const CHBString &, const CHBString &) __asm__("FUN_0813706c");
extern "C" int F084c90d8(void *, void *, const int &, const int &, const CStrList93 &) __asm__("FUN_084c90d8");
extern "C" void F084c87e0(const char *) __asm__("FUN_084c87e0");

static inline int notHash3888(const CHBString &a, const char *b)
{
    return F0813706c(a, CHBString(b));
}

extern "C" int FUN_08493888()
{
    CHBTrace trace(&trace_3888);
    void *oa = F084c8784(s_3888_oa);
    if (oa != 0) {
        int a0 = -1;
        int a1 = -1;
        CHBString s0;
        CHBString s1;
        CHBString s2;
        CHBString s3;
        CHBString s4;
        CHBString s5;
        CHBString s6;
        CHBString s7;
        CHBString s8;
        CHBString s9(s_3888_init);
        CStrList93 list;
        F0807c07c(&g_cfg_3888, &g_ki0_3888, &a0);
        F0807c07c(&g_cfg_3888, &g_ki1_3888, &a1);
        F0807c09c(&g_cfg_3888, &g_ks0_3888, &s0);
        if (notHash3888(s0, s_3888_hash)) {
            list.push(s0);
            F0807c09c(&g_cfg_3888, &g_ks1_3888, &s1);
            if (notHash3888(s1, s_3888_hash)) {
                list.push(s1);
                F0807c09c(&g_cfg_3888, &g_ks2_3888, &s2);
                if (notHash3888(s2, s_3888_hash)) {
                    list.push(s2);
                    F0807c09c(&g_cfg_3888, &g_ks3_3888, &s3);
                    if (notHash3888(s3, s_3888_hash)) {
                        list.push(s3);
                        F0807c09c(&g_cfg_3888, &g_ks4_3888, &s4);
                        if (__builtin_expect(notHash3888(s4, s_3888_hash), 1)) {
                            list.push(s4);
                            F0807c09c(&g_cfg_3888, &g_ks5_3888, &s5);
                            if (notHash3888(s5, s_3888_hash)) {
                                list.push(s5);
                                F0807c09c(&g_cfg_3888, &g_ks6_3888, &s6);
                                if (notHash3888(s6, s_3888_hash)) {
                                    list.push(s6);
                                    F0807c09c(&g_cfg_3888, &g_ks7_3888, &s7);
                                    if (notHash3888(s7, s_3888_hash)) {
                                        list.push(s7);
                                        F0807c09c(&g_cfg_3888, &g_ks8_3888, &s8);
                                        if (notHash3888(s8, s_3888_hash)) {
                                            list.push(s8);
                                            F0807c09c(&g_cfg_3888, &g_ks9_3888, &s9);
                                            if (notHash3888(s9, s_3888_hash)) {
                                                list.push(s9);
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        F084c90d8(oa, &g_cb_3888, a0, a1, list);
        F084c87e0(s_3888_oa);
    }
    return 0;
}
