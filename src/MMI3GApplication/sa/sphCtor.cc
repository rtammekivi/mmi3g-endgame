/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace0905be3c __asm__("d_09d7df10");
extern const char str10905be3c[] __asm__("s_0998a45c");
extern const char str20905be3c[] __asm__("s_0998a468");
extern const char msg0905be3c[] __asm__("s_0998a470");
extern char vt00905be3c[] __asm__("d_09989878");
extern char vt10905be3c[] __asm__("d_099898fc");

void base0905be3c(char *self, int kind, int a, const char *s2, const char *s1, int b, int c) __asm__("FUN_086fdd74");
void init940905be3c(char *p) __asm__("FUN_0906bf1c");
void inita40905be3c(char *p) __asm__("FUN_0905be18");
int name0905be3c(char *self) __asm__("FUN_086fcfd8");

void ctor0905be3c(char *self, int a, int b, int c) __asm__("FUN_0905be3c");

void ctor0905be3c(char *self, int a, int b, int c)
{
    base0905be3c(self, 45, a, str20905be3c, str10905be3c, b, c);
    char *p9 = self + 0x94;
    init940905be3c(p9);
    char *p8 = self + 0xa4;
    inita40905be3c(p8);
    *(int *)self = (int)vt00905be3c;
    *(int *)(self + 4) = (int)vt00905be3c + 92;
    *(int *)p9 = (int)vt00905be3c + 112;
    *(int *)p8 = (int)vt10905be3c;
    *(int *)(self + 124 + 56) = 0;
    CHBTrace trace(&trace0905be3c);
    trace.info(msg0905be3c, name0905be3c(self));
}

extern const CHBTraceInfo trace0905d8a0 __asm__("d_09d7dfb0");
extern const char str10905d8a0[] __asm__("s_0998ada0");
extern const char str20905d8a0[] __asm__("s_0998adac");
extern const char msg0905d8a0[] __asm__("s_0998adbc");
extern char vt00905d8a0[] __asm__("d_0998a760");
extern char vt10905d8a0[] __asm__("d_0998a7e4");

void base0905d8a0(char *self, int kind, int a, const char *s2, const char *s1, int b, int c) __asm__("FUN_086fdd74");
void init940905d8a0(char *p) __asm__("FUN_0906f530");
void inita40905d8a0(char *p) __asm__("FUN_0905d87c");
int name0905d8a0(char *self) __asm__("FUN_086fcfd8");

void ctor0905d8a0(char *self, int a, int b, int c) __asm__("FUN_0905d8a0");

void ctor0905d8a0(char *self, int a, int b, int c)
{
    base0905d8a0(self, 27, a, str20905d8a0, str10905d8a0, b, c);
    char *p9 = self + 0x94;
    init940905d8a0(p9);
    char *p8 = self + 0xa4;
    inita40905d8a0(p8);
    *(int *)self = (int)vt00905d8a0;
    *(int *)(self + 4) = (int)vt00905d8a0 + 92;
    *(int *)p9 = (int)vt00905d8a0 + 112;
    *(int *)p8 = (int)vt10905d8a0;
    *(int *)(self + 124 + 56) = 0;
    CHBTrace trace(&trace0905d8a0);
    trace.info(msg0905d8a0, name0905d8a0(self));
}

