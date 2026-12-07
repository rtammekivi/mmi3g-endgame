/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdlPv=0x0807e414 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void operator delete(void *);

extern char v0_0897ab7c[] __asm__("d_096f3204");
extern char v1_0897ab7c[] __asm__("d_096f3284");
extern char v2_0897ab7c[] __asm__("d_096f32e4");
extern char v3_0897ab7c[] __asm__("d_096f32fc");
extern char v4_0897ab7c[] __asm__("d_096f3310");
extern const CHBTraceInfo trace0897ab7c __asm__("d_09d05fe8");
extern const char msg0897ab7c[] __asm__("s_096f3458");
void g1_0897ab7c(char *, const int &) __asm__("FUN_091afe7c");
void g2_0897ab7c(char *) __asm__("FUN_08737b94");
void g3_0897ab7c(char *) __asm__("FUN_089c82d8");
void g4_0897ab7c(char *, char *) __asm__("FUN_0852bd58");
void g5_0897ab7c(char *) __asm__("FUN_0852bcd0");
void g6_0897ab7c(char *, char *) __asm__("FUN_089c97bc");
void g7_0897ab7c(char *) __asm__("FUN_089c9760");
void g8_0897ab7c(char *, int, int) __asm__("FUN_09086948");
void g9_0897ab7c(char *) __asm__("FUN_08094ab4");
void ga_0897ab7c(char *) __asm__("FUN_08077774");
void gb_0897ab7c(char *) __asm__("FUN_080857fc");
void gc_0897ab7c(char *) __asm__("FUN_087386cc");
void gd_0897ab7c(char *) __asm__("FUN_090867cc");
void ge_0897ab7c(char *) __asm__("FUN_080753b4");
void gf_0897ab7c(char *) __asm__("FUN_0852ceb8");
void gg_0897ab7c(char *) __asm__("FUN_089c9da0");
void gh_0897ab7c(char *) __asm__("FUN_091afac0");

void d0897ab7c(char *self) __asm__("FUN_0897ab7c");
void d0897ab7c(char *self)
{
    *(char **)self = v0_0897ab7c;
    char *p88 = self + 0x88;
    *(char **)p88 = v0_0897ab7c + 72;
    char *p98 = self + 0x98;
    *(char **)p98 = v0_0897ab7c + 92;
    char *pa8 = self + 0xa8;
    *(char **)pa8 = v0_0897ab7c + 112;
    char *pbc = self + 0xbc;
    *(char **)pbc = v1_0897ab7c;
    register int k __asm__("r0") = 0xcc;
    *(char **)(self + k) = v2_0897ab7c;
    char *pd8 = self + 0xd8;
    *(char **)pd8 = v3_0897ab7c;
    char *pe8 = self + 0xe8;
    *(char **)pe8 = v4_0897ab7c;
    {
    CHBTrace trace(&trace0897ab7c);
    char **q = (char **)(self + 0xfc);
    trace.info(msg0897ab7c);
    g1_0897ab7c(self, 0);
    g2_0897ab7c(q[0]);
    g3_0897ab7c(q[1]);
    g4_0897ab7c(q[2], p98);
    g5_0897ab7c(q[2]);
    g6_0897ab7c(((char **)pbc)[15], p88);
    g7_0897ab7c(((char **)pbc)[15]);
    g8_0897ab7c(pbc, 0x80000002, 0);
    }
    g9_0897ab7c(self + 0x114);
    ga_0897ab7c(self + 0x108);
    gb_0897ab7c(pe8);
    gc_0897ab7c(pd8);
    gd_0897ab7c(pbc);
    ge_0897ab7c(pa8);
    gf_0897ab7c(p98);
    gg_0897ab7c(p88);
    gh_0897ab7c(self);
    operator delete(self);
}
