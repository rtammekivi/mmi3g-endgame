/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace0908e5f4 __asm__("d_09d7e670");
extern const char str10908e5f4[] __asm__("s_099913d4");
extern const char str20908e5f4[] __asm__("s_099913e4");
extern const char msg0908e5f4[] __asm__("s_099913f4");
extern char vt00908e5f4[] __asm__("d_0998f3cc");
extern char vt10908e5f4[] __asm__("d_0998f450");

void base0908e5f4(char *self, int kind, int a, const char *s2, const char *s1, int b, int c) __asm__("FUN_086fdd74");
void init940908e5f4(char *p) __asm__("FUN_09126d78");
void inita40908e5f4(char *p) __asm__("FUN_0908e5d0");
int name0908e5f4(char *self) __asm__("FUN_086fcfd8");

void ctor0908e5f4(char *self, int a, int b, int c) __asm__("FUN_0908e5f4");

void ctor0908e5f4(char *self, int a, int b, int c)
{
    base0908e5f4(self, 23, a, str20908e5f4, str10908e5f4, b, c);
    char *p9 = self + 0x94;
    init940908e5f4(p9);
    char *p8 = self + 0xa4;
    inita40908e5f4(p8);
    *(int *)self = (int)vt00908e5f4;
    *(int *)(self + 4) = (int)vt00908e5f4 + 92;
    *(int *)p9 = (int)vt00908e5f4 + 112;
    *(int *)p8 = (int)vt10908e5f4;
    *(int *)(self + 124 + 56) = 0;
    CHBTrace trace(&trace0908e5f4);
    trace.info(msg0908e5f4, name0908e5f4(self));
}

extern const CHBTraceInfo trace09091b10 __asm__("d_09d7e710");
extern const char str109091b10[] __asm__("s_09992474");
extern const char str209091b10[] __asm__("s_09992480");
extern const char msg09091b10[] __asm__("s_09992490");
extern char vt009091b10[] __asm__("d_09991754");
extern char vt109091b10[] __asm__("d_099917d8");

void base09091b10(char *self, int kind, int a, const char *s2, const char *s1, int b, int c) __asm__("FUN_086fdd74");
void init9409091b10(char *p) __asm__("FUN_0912c7d8");
void inita409091b10(char *p) __asm__("FUN_09091aec");
int name09091b10(char *self) __asm__("FUN_086fcfd8");

void ctor09091b10(char *self, int a, int b, int c) __asm__("FUN_09091b10");

void ctor09091b10(char *self, int a, int b, int c)
{
    base09091b10(self, 3, a, str209091b10, str109091b10, b, c);
    char *p9 = self + 0x94;
    init9409091b10(p9);
    char *p8 = self + 0xa4;
    inita409091b10(p8);
    *(int *)self = (int)vt009091b10;
    *(int *)(self + 4) = (int)vt009091b10 + 92;
    *(int *)p9 = (int)vt009091b10 + 112;
    *(int *)p8 = (int)vt109091b10;
    *(int *)(self + 124 + 56) = 0;
    CHBTrace trace(&trace09091b10);
    trace.info(msg09091b10, name09091b10(self));
}

extern const CHBTraceInfo trace09094538 __asm__("d_09d7e7b0");
extern const char str109094538[] __asm__("s_09993814");
extern const char str209094538[] __asm__("s_09993820");
extern const char msg09094538[] __asm__("s_09993834");
extern char vt009094538[] __asm__("d_09992c1c");
extern char vt109094538[] __asm__("d_09992ca0");

void base09094538(char *self, int kind, int a, const char *s2, const char *s1, int b, int c) __asm__("FUN_086fdd74");
void init9409094538(char *p) __asm__("FUN_091324d0");
void inita409094538(char *p) __asm__("FUN_09094514");
int name09094538(char *self) __asm__("FUN_086fcfd8");

void ctor09094538(char *self, int a, int b, int c) __asm__("FUN_09094538");

void ctor09094538(char *self, int a, int b, int c)
{
    base09094538(self, 4, a, str209094538, str109094538, b, c);
    char *p9 = self + 0x94;
    init9409094538(p9);
    char *p8 = self + 0xa4;
    inita409094538(p8);
    *(int *)self = (int)vt009094538;
    *(int *)(self + 4) = (int)vt009094538 + 92;
    *(int *)p9 = (int)vt009094538 + 112;
    *(int *)p8 = (int)vt109094538;
    *(int *)(self + 124 + 56) = 0;
    CHBTrace trace(&trace09094538);
    trace.info(msg09094538, name09094538(self));
}

extern const CHBTraceInfo trace090972f8 __asm__("d_09d7e850");
extern const char str1090972f8[] __asm__("s_09994e68");
extern const char str2090972f8[] __asm__("s_09994e74");
extern const char msg090972f8[] __asm__("s_09994e84");
extern char vt0090972f8[] __asm__("d_09993bcc");
extern char vt1090972f8[] __asm__("d_09993c50");

void base090972f8(char *self, int kind, int a, const char *s2, const char *s1, int b, int c) __asm__("FUN_086fdd74");
void init94090972f8(char *p) __asm__("FUN_09136e8c");
void inita4090972f8(char *p) __asm__("FUN_090972d4");
int name090972f8(char *self) __asm__("FUN_086fcfd8");

void ctor090972f8(char *self, int a, int b, int c) __asm__("FUN_090972f8");

void ctor090972f8(char *self, int a, int b, int c)
{
    base090972f8(self, 18, a, str2090972f8, str1090972f8, b, c);
    char *p9 = self + 0x94;
    init94090972f8(p9);
    char *p8 = self + 0xa4;
    inita4090972f8(p8);
    *(int *)self = (int)vt0090972f8;
    *(int *)(self + 4) = (int)vt0090972f8 + 92;
    *(int *)p9 = (int)vt0090972f8 + 112;
    *(int *)p8 = (int)vt1090972f8;
    *(int *)(self + 124 + 56) = 0;
    CHBTrace trace(&trace090972f8);
    trace.info(msg090972f8, name090972f8(self));
}

extern const CHBTraceInfo trace0909a9d4 __asm__("d_09d7e8f0");
extern const char str10909a9d4[] __asm__("s_0999661c");
extern const char str20909a9d4[] __asm__("s_09996628");
extern const char msg0909a9d4[] __asm__("s_09996634");
extern char vt00909a9d4[] __asm__("d_09995840");
extern char vt10909a9d4[] __asm__("d_099958c4");

void base0909a9d4(char *self, int kind, int a, const char *s2, const char *s1, int b, int c) __asm__("FUN_086fdd74");
void init940909a9d4(char *p) __asm__("FUN_0913eb08");
void inita40909a9d4(char *p) __asm__("FUN_0909a9b0");
int name0909a9d4(char *self) __asm__("FUN_086fcfd8");

void ctor0909a9d4(char *self, int a, int b, int c) __asm__("FUN_0909a9d4");

void ctor0909a9d4(char *self, int a, int b, int c)
{
    base0909a9d4(self, 13, a, str20909a9d4, str10909a9d4, b, c);
    char *p9 = self + 0x94;
    init940909a9d4(p9);
    char *p8 = self + 0xa4;
    inita40909a9d4(p8);
    *(int *)self = (int)vt00909a9d4;
    *(int *)(self + 4) = (int)vt00909a9d4 + 92;
    *(int *)p9 = (int)vt00909a9d4 + 112;
    *(int *)p8 = (int)vt10909a9d4;
    *(int *)(self + 124 + 56) = 0;
    CHBTrace trace(&trace0909a9d4);
    trace.info(msg0909a9d4, name0909a9d4(self));
}

extern const CHBTraceInfo trace0909cc48 __asm__("d_09d7e990");
extern const char str10909cc48[] __asm__("s_09997400");
extern const char str20909cc48[] __asm__("s_0999740c");
extern const char msg0909cc48[] __asm__("s_0999741c");
extern char vt00909cc48[] __asm__("d_09996bb4");
extern char vt10909cc48[] __asm__("d_09996c38");

void base0909cc48(char *self, int kind, int a, const char *s2, const char *s1, int b, int c) __asm__("FUN_086fdd74");
void init940909cc48(char *p) __asm__("FUN_091433f0");
void inita40909cc48(char *p) __asm__("FUN_0909cc24");
int name0909cc48(char *self) __asm__("FUN_086fcfd8");

void ctor0909cc48(char *self, int a, int b, int c) __asm__("FUN_0909cc48");

void ctor0909cc48(char *self, int a, int b, int c)
{
    base0909cc48(self, 36, a, str20909cc48, str10909cc48, b, c);
    char *p9 = self + 0x94;
    init940909cc48(p9);
    char *p8 = self + 0xa4;
    inita40909cc48(p8);
    *(int *)self = (int)vt00909cc48;
    *(int *)(self + 4) = (int)vt00909cc48 + 92;
    *(int *)p9 = (int)vt00909cc48 + 112;
    *(int *)p8 = (int)vt10909cc48;
    *(int *)(self + 124 + 56) = 0;
    CHBTrace trace(&trace0909cc48);
    trace.info(msg0909cc48, name0909cc48(self));
}

extern const CHBTraceInfo trace090a344c __asm__("d_09d7ea30");
extern const char str1090a344c[] __asm__("s_0999aa98");
extern const char str2090a344c[] __asm__("s_0999aaa4");
extern const char msg090a344c[] __asm__("s_0999aab4");
extern char vt0090a344c[] __asm__("d_099979b4");
extern char vt1090a344c[] __asm__("d_09997a38");

void base090a344c(char *self, int kind, int a, const char *s2, const char *s1, int b, int c) __asm__("FUN_086fdd74");
void init94090a344c(char *p) __asm__("FUN_0914991c");
void inita4090a344c(char *p) __asm__("FUN_090a3428");
int name090a344c(char *self) __asm__("FUN_086fcfd8");

void ctor090a344c(char *self, int a, int b, int c) __asm__("FUN_090a344c");

void ctor090a344c(char *self, int a, int b, int c)
{
    base090a344c(self, 30, a, str2090a344c, str1090a344c, b, c);
    char *p9 = self + 0x94;
    init94090a344c(p9);
    char *p8 = self + 0xa4;
    inita4090a344c(p8);
    *(int *)self = (int)vt0090a344c;
    *(int *)(self + 4) = (int)vt0090a344c + 92;
    *(int *)p9 = (int)vt0090a344c + 112;
    *(int *)p8 = (int)vt1090a344c;
    *(int *)(self + 124 + 56) = 0;
    CHBTrace trace(&trace090a344c);
    trace.info(msg090a344c, name090a344c(self));
}

extern const CHBTraceInfo trace090a90dc __asm__("d_09d7ead0");
extern const char str1090a90dc[] __asm__("s_0999d55c");
extern const char str2090a90dc[] __asm__("s_0999d568");
extern const char msg090a90dc[] __asm__("s_0999d578");
extern char vt0090a90dc[] __asm__("d_0999ae14");
extern char vt1090a90dc[] __asm__("d_0999ae98");

void base090a90dc(char *self, int kind, int a, const char *s2, const char *s1, int b, int c) __asm__("FUN_086fdd74");
void init94090a90dc(char *p) __asm__("FUN_0914fba4");
void inita4090a90dc(char *p) __asm__("FUN_090a90b8");
int name090a90dc(char *self) __asm__("FUN_086fcfd8");

void ctor090a90dc(char *self, int a, int b, int c) __asm__("FUN_090a90dc");

void ctor090a90dc(char *self, int a, int b, int c)
{
    base090a90dc(self, 31, a, str2090a90dc, str1090a90dc, b, c);
    char *p9 = self + 0x94;
    init94090a90dc(p9);
    char *p8 = self + 0xa4;
    inita4090a90dc(p8);
    *(int *)self = (int)vt0090a90dc;
    *(int *)(self + 4) = (int)vt0090a90dc + 92;
    *(int *)p9 = (int)vt0090a90dc + 112;
    *(int *)p8 = (int)vt1090a90dc;
    *(int *)(self + 124 + 56) = 0;
    CHBTrace trace(&trace090a90dc);
    trace.info(msg090a90dc, name090a90dc(self));
}

extern const CHBTraceInfo trace090ac57c __asm__("d_09d7eb70");
extern const char str1090ac57c[] __asm__("s_0999f090");
extern const char str2090ac57c[] __asm__("s_0999f09c");
extern const char msg090ac57c[] __asm__("s_0999f0b4");
extern char vt0090ac57c[] __asm__("d_0999d8d8");
extern char vt1090ac57c[] __asm__("d_0999d95c");

void base090ac57c(char *self, int kind, int a, const char *s2, const char *s1, int b, int c) __asm__("FUN_086fdd74");
void init94090ac57c(char *p) __asm__("FUN_091531e8");
void inita4090ac57c(char *p) __asm__("FUN_090ac558");
int name090ac57c(char *self) __asm__("FUN_086fcfd8");

void ctor090ac57c(char *self, int a, int b, int c) __asm__("FUN_090ac57c");

void ctor090ac57c(char *self, int a, int b, int c)
{
    base090ac57c(self, 53, a, str2090ac57c, str1090ac57c, b, c);
    char *p9 = self + 0x94;
    init94090ac57c(p9);
    char *p8 = self + 0xa4;
    inita4090ac57c(p8);
    *(int *)self = (int)vt0090ac57c;
    *(int *)(self + 4) = (int)vt0090ac57c + 92;
    *(int *)p9 = (int)vt0090ac57c + 112;
    *(int *)p8 = (int)vt1090ac57c;
    *(int *)(self + 124 + 56) = 0;
    CHBTrace trace(&trace090ac57c);
    trace.info(msg090ac57c, name090ac57c(self));
}

extern const CHBTraceInfo trace090b08e4 __asm__("d_09d7ec10");
extern const char str1090b08e4[] __asm__("s_099a0b54");
extern const char str2090b08e4[] __asm__("s_099a0b60");
extern const char msg090b08e4[] __asm__("s_099a0b6c");
extern char vt0090b08e4[] __asm__("d_0999f484");
extern char vt1090b08e4[] __asm__("d_0999f508");

void base090b08e4(char *self, int kind, int a, const char *s2, const char *s1, int b, int c) __asm__("FUN_086fdd74");
void init94090b08e4(char *p) __asm__("FUN_0915884c");
void inita4090b08e4(char *p) __asm__("FUN_090b08c0");
int name090b08e4(char *self) __asm__("FUN_086fcfd8");

void ctor090b08e4(char *self, int a, int b, int c) __asm__("FUN_090b08e4");

void ctor090b08e4(char *self, int a, int b, int c)
{
    base090b08e4(self, 51, a, str2090b08e4, str1090b08e4, b, c);
    char *p9 = self + 0x94;
    init94090b08e4(p9);
    char *p8 = self + 0xa4;
    inita4090b08e4(p8);
    *(int *)self = (int)vt0090b08e4;
    *(int *)(self + 4) = (int)vt0090b08e4 + 92;
    *(int *)p9 = (int)vt0090b08e4 + 112;
    *(int *)p8 = (int)vt1090b08e4;
    *(int *)(self + 124 + 56) = 0;
    CHBTrace trace(&trace090b08e4);
    trace.info(msg090b08e4, name090b08e4(self));
}

extern const CHBTraceInfo trace090b3840 __asm__("d_09d7ecb0");
extern const char str1090b3840[] __asm__("s_099a232c");
extern const char str2090b3840[] __asm__("s_099a2338");
extern const char msg090b3840[] __asm__("s_099a2344");
extern char vt0090b3840[] __asm__("d_099a0eac");
extern char vt1090b3840[] __asm__("d_099a0f30");

void base090b3840(char *self, int kind, int a, const char *s2, const char *s1, int b, int c) __asm__("FUN_086fdd74");
void init94090b3840(char *p) __asm__("FUN_0915bc88");
void inita4090b3840(char *p) __asm__("FUN_090b381c");
int name090b3840(char *self) __asm__("FUN_086fcfd8");

void ctor090b3840(char *self, int a, int b, int c) __asm__("FUN_090b3840");

void ctor090b3840(char *self, int a, int b, int c)
{
    base090b3840(self, 52, a, str2090b3840, str1090b3840, b, c);
    char *p9 = self + 0x94;
    init94090b3840(p9);
    char *p8 = self + 0xa4;
    inita4090b3840(p8);
    *(int *)self = (int)vt0090b3840;
    *(int *)(self + 4) = (int)vt0090b3840 + 92;
    *(int *)p9 = (int)vt0090b3840 + 112;
    *(int *)p8 = (int)vt1090b3840;
    *(int *)(self + 124 + 56) = 0;
    CHBTrace trace(&trace090b3840);
    trace.info(msg090b3840, name090b3840(self));
}

extern const CHBTraceInfo trace090b67e0 __asm__("d_09d7ed50");
extern const char str1090b67e0[] __asm__("s_099a3bbc");
extern const char str2090b67e0[] __asm__("s_099a3bc8");
extern const char msg090b67e0[] __asm__("s_099a3bdc");
extern char vt0090b67e0[] __asm__("d_099a2684");
extern char vt1090b67e0[] __asm__("d_099a2708");

void base090b67e0(char *self, int kind, int a, const char *s2, const char *s1, int b, int c) __asm__("FUN_086fdd74");
void init94090b67e0(char *p) __asm__("FUN_0915eda8");
void inita4090b67e0(char *p) __asm__("FUN_090b67bc");
int name090b67e0(char *self) __asm__("FUN_086fcfd8");

void ctor090b67e0(char *self, int a, int b, int c) __asm__("FUN_090b67e0");

void ctor090b67e0(char *self, int a, int b, int c)
{
    base090b67e0(self, 32, a, str2090b67e0, str1090b67e0, b, c);
    char *p9 = self + 0x94;
    init94090b67e0(p9);
    char *p8 = self + 0xa4;
    inita4090b67e0(p8);
    *(int *)self = (int)vt0090b67e0;
    *(int *)(self + 4) = (int)vt0090b67e0 + 92;
    *(int *)p9 = (int)vt0090b67e0 + 112;
    *(int *)p8 = (int)vt1090b67e0;
    *(int *)(self + 124 + 56) = 0;
    CHBTrace trace(&trace090b67e0);
    trace.info(msg090b67e0, name090b67e0(self));
}

extern const CHBTraceInfo trace090b8a14 __asm__("d_09d7edf0");
extern const char str1090b8a14[] __asm__("s_099a4af0");
extern const char str2090b8a14[] __asm__("s_099a4afc");
extern const char msg090b8a14[] __asm__("s_099a4b0c");
extern char vt0090b8a14[] __asm__("d_099a3f8c");
extern char vt1090b8a14[] __asm__("d_099a4010");

void base090b8a14(char *self, int kind, int a, const char *s2, const char *s1, int b, int c) __asm__("FUN_086fdd74");
void init94090b8a14(char *p) __asm__("FUN_09162c38");
void inita4090b8a14(char *p) __asm__("FUN_090b89f0");
int name090b8a14(char *self) __asm__("FUN_086fcfd8");

void ctor090b8a14(char *self, int a, int b, int c) __asm__("FUN_090b8a14");

void ctor090b8a14(char *self, int a, int b, int c)
{
    base090b8a14(self, 50, a, str2090b8a14, str1090b8a14, b, c);
    char *p9 = self + 0x94;
    init94090b8a14(p9);
    char *p8 = self + 0xa4;
    inita4090b8a14(p8);
    *(int *)self = (int)vt0090b8a14;
    *(int *)(self + 4) = (int)vt0090b8a14 + 92;
    *(int *)p9 = (int)vt0090b8a14 + 112;
    *(int *)p8 = (int)vt1090b8a14;
    *(int *)(self + 124 + 56) = 0;
    CHBTrace trace(&trace090b8a14);
    trace.info(msg090b8a14, name090b8a14(self));
}

extern const CHBTraceInfo trace090bc7cc __asm__("d_09d7ee90");
extern const char str1090bc7cc[] __asm__("s_099a6df4");
extern const char str2090bc7cc[] __asm__("s_099a6e00");
extern const char msg090bc7cc[] __asm__("s_099a6e18");
extern char vt0090bc7cc[] __asm__("d_099a5498");
extern char vt1090bc7cc[] __asm__("d_099a551c");

void base090bc7cc(char *self, int kind, int a, const char *s2, const char *s1, int b, int c) __asm__("FUN_086fdd74");
void init94090bc7cc(char *p) __asm__("FUN_09165b18");
void inita4090bc7cc(char *p) __asm__("FUN_090bc7a8");
int name090bc7cc(char *self) __asm__("FUN_086fcfd8");

void ctor090bc7cc(char *self, int a, int b, int c) __asm__("FUN_090bc7cc");

void ctor090bc7cc(char *self, int a, int b, int c)
{
    base090bc7cc(self, 33, a, str2090bc7cc, str1090bc7cc, b, c);
    char *p9 = self + 0x94;
    init94090bc7cc(p9);
    char *p8 = self + 0xa4;
    inita4090bc7cc(p8);
    *(int *)self = (int)vt0090bc7cc;
    *(int *)(self + 4) = (int)vt0090bc7cc + 92;
    *(int *)p9 = (int)vt0090bc7cc + 112;
    *(int *)p8 = (int)vt1090bc7cc;
    *(int *)(self + 124 + 56) = 0;
    CHBTrace trace(&trace090bc7cc);
    trace.info(msg090bc7cc, name090bc7cc(self));
}

extern const CHBTraceInfo trace090bf33c __asm__("d_09d7ef30");
extern const char str1090bf33c[] __asm__("s_099a814c");
extern const char str2090bf33c[] __asm__("s_099a8158");
extern const char msg090bf33c[] __asm__("s_099a8164");
extern char vt0090bf33c[] __asm__("d_099a7200");
extern char vt1090bf33c[] __asm__("d_099a7284");

void base090bf33c(char *self, int kind, int a, const char *s2, const char *s1, int b, int c) __asm__("FUN_086fdd74");
void init94090bf33c(char *p) __asm__("FUN_0916b270");
void inita4090bf33c(char *p) __asm__("FUN_090bf318");
int name090bf33c(char *self) __asm__("FUN_086fcfd8");

void ctor090bf33c(char *self, int a, int b, int c) __asm__("FUN_090bf33c");

void ctor090bf33c(char *self, int a, int b, int c)
{
    base090bf33c(self, 43, a, str2090bf33c, str1090bf33c, b, c);
    char *p9 = self + 0x94;
    init94090bf33c(p9);
    char *p8 = self + 0xa4;
    inita4090bf33c(p8);
    *(int *)self = (int)vt0090bf33c;
    *(int *)(self + 4) = (int)vt0090bf33c + 92;
    *(int *)p9 = (int)vt0090bf33c + 112;
    *(int *)p8 = (int)vt1090bf33c;
    *(int *)(self + 124 + 56) = 0;
    CHBTrace trace(&trace090bf33c);
    trace.info(msg090bf33c, name090bf33c(self));
}

extern const CHBTraceInfo trace090c2e04 __asm__("d_09d7efd0");
extern const char str1090c2e04[] __asm__("s_099a98e0");
extern const char str2090c2e04[] __asm__("s_099a98ec");
extern const char msg090c2e04[] __asm__("s_099a98fc");
extern char vt0090c2e04[] __asm__("d_099a8ad4");
extern char vt1090c2e04[] __asm__("d_099a8b58");

void base090c2e04(char *self, int kind, int a, const char *s2, const char *s1, int b, int c) __asm__("FUN_086fdd74");
void init94090c2e04(char *p) __asm__("FUN_09172b48");
void inita4090c2e04(char *p) __asm__("FUN_090c2de0");
int name090c2e04(char *self) __asm__("FUN_086fcfd8");

void ctor090c2e04(char *self, int a, int b, int c) __asm__("FUN_090c2e04");

void ctor090c2e04(char *self, int a, int b, int c)
{
    base090c2e04(self, 20, a, str2090c2e04, str1090c2e04, b, c);
    char *p9 = self + 0x94;
    init94090c2e04(p9);
    char *p8 = self + 0xa4;
    inita4090c2e04(p8);
    *(int *)self = (int)vt0090c2e04;
    *(int *)(self + 4) = (int)vt0090c2e04 + 92;
    *(int *)p9 = (int)vt0090c2e04 + 112;
    *(int *)p8 = (int)vt1090c2e04;
    *(int *)(self + 124 + 56) = 0;
    CHBTrace trace(&trace090c2e04);
    trace.info(msg090c2e04, name090c2e04(self));
}

extern const CHBTraceInfo trace090c5488 __asm__("d_09d7f070");
extern const char str1090c5488[] __asm__("s_099aa6fc");
extern const char str2090c5488[] __asm__("s_099aa708");
extern const char msg090c5488[] __asm__("s_099aa71c");
extern char vt0090c5488[] __asm__("d_099a9c5c");
extern char vt1090c5488[] __asm__("d_099a9ce0");

void base090c5488(char *self, int kind, int a, const char *s2, const char *s1, int b, int c) __asm__("FUN_086fdd74");
void init94090c5488(char *p) __asm__("FUN_09175c54");
void inita4090c5488(char *p) __asm__("FUN_090c5464");
int name090c5488(char *self) __asm__("FUN_086fcfd8");

void ctor090c5488(char *self, int a, int b, int c) __asm__("FUN_090c5488");

void ctor090c5488(char *self, int a, int b, int c)
{
    base090c5488(self, 60, a, str2090c5488, str1090c5488, b, c);
    char *p9 = self + 0x94;
    init94090c5488(p9);
    char *p8 = self + 0xa4;
    inita4090c5488(p8);
    *(int *)self = (int)vt0090c5488;
    *(int *)(self + 4) = (int)vt0090c5488 + 92;
    *(int *)p9 = (int)vt0090c5488 + 112;
    *(int *)p8 = (int)vt1090c5488;
    *(int *)(self + 124 + 56) = 0;
    CHBTrace trace(&trace090c5488);
    trace.info(msg090c5488, name090c5488(self));
}

extern const CHBTraceInfo trace090c7824 __asm__("d_09d7f110");
extern const char str1090c7824[] __asm__("s_099abc08");
extern const char str2090c7824[] __asm__("s_099abc14");
extern const char msg090c7824[] __asm__("s_099abc2c");
extern char vt0090c7824[] __asm__("d_099aaa88");
extern char vt1090c7824[] __asm__("d_099aab0c");

void base090c7824(char *self, int kind, int a, const char *s2, const char *s1, int b, int c) __asm__("FUN_086fdd74");
void init94090c7824(char *p) __asm__("FUN_0917c008");
void inita4090c7824(char *p) __asm__("FUN_090c7800");
int name090c7824(char *self) __asm__("FUN_086fcfd8");

void ctor090c7824(char *self, int a, int b, int c) __asm__("FUN_090c7824");

void ctor090c7824(char *self, int a, int b, int c)
{
    base090c7824(self, 24, a, str2090c7824, str1090c7824, b, c);
    char *p9 = self + 0x94;
    init94090c7824(p9);
    char *p8 = self + 0xa4;
    inita4090c7824(p8);
    *(int *)self = (int)vt0090c7824;
    *(int *)(self + 4) = (int)vt0090c7824 + 92;
    *(int *)p9 = (int)vt0090c7824 + 112;
    *(int *)p8 = (int)vt1090c7824;
    *(int *)(self + 124 + 56) = 0;
    CHBTrace trace(&trace090c7824);
    trace.info(msg090c7824, name090c7824(self));
}

extern const CHBTraceInfo trace090ca048 __asm__("d_09d7f1b0");
extern const char str1090ca048[] __asm__("s_099ace68");
extern const char str2090ca048[] __asm__("s_099ace74");
extern const char msg090ca048[] __asm__("s_099ace8c");
extern char vt0090ca048[] __asm__("d_099abfe4");
extern char vt1090ca048[] __asm__("d_099ac068");

void base090ca048(char *self, int kind, int a, const char *s2, const char *s1, int b, int c) __asm__("FUN_086fdd74");
void init94090ca048(char *p) __asm__("FUN_0917edb4");
void inita4090ca048(char *p) __asm__("FUN_090ca024");
int name090ca048(char *self) __asm__("FUN_086fcfd8");

void ctor090ca048(char *self, int a, int b, int c) __asm__("FUN_090ca048");

void ctor090ca048(char *self, int a, int b, int c)
{
    base090ca048(self, 56, a, str2090ca048, str1090ca048, b, c);
    char *p9 = self + 0x94;
    init94090ca048(p9);
    char *p8 = self + 0xa4;
    inita4090ca048(p8);
    *(int *)self = (int)vt0090ca048;
    *(int *)(self + 4) = (int)vt0090ca048 + 92;
    *(int *)p9 = (int)vt0090ca048 + 112;
    *(int *)p8 = (int)vt1090ca048;
    *(int *)(self + 124 + 56) = 0;
    CHBTrace trace(&trace090ca048);
    trace.info(msg090ca048, name090ca048(self));
}

extern const CHBTraceInfo trace090cc180 __asm__("d_09d7f250");
extern const char str1090cc180[] __asm__("s_099ad8ac");
extern const char str2090cc180[] __asm__("s_099ad8b8");
extern const char msg090cc180[] __asm__("s_099ad8c4");
extern char vt0090cc180[] __asm__("d_099ad314");
extern char vt1090cc180[] __asm__("d_099ad398");

void base090cc180(char *self, int kind, int a, const char *s2, const char *s1, int b, int c) __asm__("FUN_086fdd74");
void init94090cc180(char *p) __asm__("FUN_087087dc");
void inita4090cc180(char *p) __asm__("FUN_090cc15c");
int name090cc180(char *self) __asm__("FUN_086fcfd8");

void ctor090cc180(char *self, int a, int b, int c) __asm__("FUN_090cc180");

void ctor090cc180(char *self, int a, int b, int c)
{
    base090cc180(self, 8, a, str2090cc180, str1090cc180, b, c);
    char *p9 = self + 0x94;
    init94090cc180(p9);
    char *p8 = self + 0xa4;
    inita4090cc180(p8);
    *(int *)self = (int)vt0090cc180;
    *(int *)(self + 4) = (int)vt0090cc180 + 92;
    *(int *)p9 = (int)vt0090cc180 + 112;
    *(int *)p8 = (int)vt1090cc180;
    *(int *)(self + 124 + 56) = 0;
    CHBTrace trace(&trace090cc180);
    trace.info(msg090cc180, name090cc180(self));
}

extern const CHBTraceInfo trace090cf9d4 __asm__("d_09d7f2f0");
extern const char str1090cf9d4[] __asm__("s_099af2d8");
extern const char str2090cf9d4[] __asm__("s_099af2e4");
extern const char msg090cf9d4[] __asm__("s_099af2f0");
extern char vt0090cf9d4[] __asm__("d_099adc04");
extern char vt1090cf9d4[] __asm__("d_099adc88");

void base090cf9d4(char *self, int kind, int a, const char *s2, const char *s1, int b, int c) __asm__("FUN_086fdd74");
void init94090cf9d4(char *p) __asm__("FUN_09186924");
void inita4090cf9d4(char *p) __asm__("FUN_090cf9b0");
int name090cf9d4(char *self) __asm__("FUN_086fcfd8");

void ctor090cf9d4(char *self, int a, int b, int c) __asm__("FUN_090cf9d4");

void ctor090cf9d4(char *self, int a, int b, int c)
{
    base090cf9d4(self, 55, a, str2090cf9d4, str1090cf9d4, b, c);
    char *p9 = self + 0x94;
    init94090cf9d4(p9);
    char *p8 = self + 0xa4;
    inita4090cf9d4(p8);
    *(int *)self = (int)vt0090cf9d4;
    *(int *)(self + 4) = (int)vt0090cf9d4 + 92;
    *(int *)p9 = (int)vt0090cf9d4 + 112;
    *(int *)p8 = (int)vt1090cf9d4;
    *(int *)(self + 124 + 56) = 0;
    CHBTrace trace(&trace090cf9d4);
    trace.info(msg090cf9d4, name090cf9d4(self));
}

extern const CHBTraceInfo trace090d4110 __asm__("d_09d7f390");
extern const char str1090d4110[] __asm__("s_099b0e00");
extern const char str2090d4110[] __asm__("s_099b0e0c");
extern const char msg090d4110[] __asm__("s_099b0e20");
extern char vt0090d4110[] __asm__("d_099afd98");
extern char vt1090d4110[] __asm__("d_099afe1c");

void base090d4110(char *self, int kind, int a, const char *s2, const char *s1, int b, int c) __asm__("FUN_086fdd74");
void init94090d4110(char *p) __asm__("FUN_09191e38");
void inita4090d4110(char *p) __asm__("FUN_090d40ec");
int name090d4110(char *self) __asm__("FUN_086fcfd8");

void ctor090d4110(char *self, int a, int b, int c) __asm__("FUN_090d4110");

void ctor090d4110(char *self, int a, int b, int c)
{
    base090d4110(self, 28, a, str2090d4110, str1090d4110, b, c);
    char *p9 = self + 0x94;
    init94090d4110(p9);
    char *p8 = self + 0xa4;
    inita4090d4110(p8);
    *(int *)self = (int)vt0090d4110;
    *(int *)(self + 4) = (int)vt0090d4110 + 92;
    *(int *)p9 = (int)vt0090d4110 + 112;
    *(int *)p8 = (int)vt1090d4110;
    *(int *)(self + 124 + 56) = 0;
    CHBTrace trace(&trace090d4110);
    trace.info(msg090d4110, name090d4110(self));
}

extern const CHBTraceInfo trace090d6998 __asm__("d_09d7f430");
extern const char str1090d6998[] __asm__("s_099b1d18");
extern const char str2090d6998[] __asm__("s_099b1d24");
extern const char msg090d6998[] __asm__("s_099b1d30");
extern char vt0090d6998[] __asm__("d_099b1630");
extern char vt1090d6998[] __asm__("d_099b16b4");

void base090d6998(char *self, int kind, int a, const char *s2, const char *s1, int b, int c) __asm__("FUN_086fdd74");
void init94090d6998(char *p) __asm__("FUN_09195830");
void inita4090d6998(char *p) __asm__("FUN_090d6974");
int name090d6998(char *self) __asm__("FUN_086fcfd8");

void ctor090d6998(char *self, int a, int b, int c) __asm__("FUN_090d6998");

void ctor090d6998(char *self, int a, int b, int c)
{
    base090d6998(self, 58, a, str2090d6998, str1090d6998, b, c);
    char *p9 = self + 0x94;
    init94090d6998(p9);
    char *p8 = self + 0xa4;
    inita4090d6998(p8);
    *(int *)self = (int)vt0090d6998;
    *(int *)(self + 4) = (int)vt0090d6998 + 92;
    *(int *)p9 = (int)vt0090d6998 + 112;
    *(int *)p8 = (int)vt1090d6998;
    *(int *)(self + 124 + 56) = 0;
    CHBTrace trace(&trace090d6998);
    trace.info(msg090d6998, name090d6998(self));
}

extern const CHBTraceInfo trace090e4328 __asm__("d_09d7f4d0");
extern const char str1090e4328[] __asm__("s_099b8680");
extern const char str2090e4328[] __asm__("s_099b8690");
extern const char msg090e4328[] __asm__("s_099b86a0");
extern char vt0090e4328[] __asm__("d_099b21ec");
extern char vt1090e4328[] __asm__("d_099b2270");

void base090e4328(char *self, int kind, int a, const char *s2, const char *s1, int b, int c) __asm__("FUN_086fdd74");
void init94090e4328(char *p) __asm__("FUN_08714648");
void inita4090e4328(char *p) __asm__("FUN_090e4304");
int name090e4328(char *self) __asm__("FUN_086fcfd8");

void ctor090e4328(char *self, int a, int b, int c) __asm__("FUN_090e4328");

void ctor090e4328(char *self, int a, int b, int c)
{
    base090e4328(self, 11, a, str2090e4328, str1090e4328, b, c);
    char *p9 = self + 0x94;
    init94090e4328(p9);
    char *p8 = self + 0xa4;
    inita4090e4328(p8);
    *(int *)self = (int)vt0090e4328;
    *(int *)(self + 4) = (int)vt0090e4328 + 92;
    *(int *)p9 = (int)vt0090e4328 + 112;
    *(int *)p8 = (int)vt1090e4328;
    *(int *)(self + 124 + 56) = 0;
    CHBTrace trace(&trace090e4328);
    trace.info(msg090e4328, name090e4328(self));
}

extern const CHBTraceInfo trace090e87f8 __asm__("d_09d7f570");
extern const char str1090e87f8[] __asm__("s_099b9034");
extern const char str2090e87f8[] __asm__("s_099b9040");
extern const char msg090e87f8[] __asm__("s_099b9058");
extern char vt0090e87f8[] __asm__("d_099b8a00");
extern char vt1090e87f8[] __asm__("d_099b8a84");

void base090e87f8(char *self, int kind, int a, const char *s2, const char *s1, int b, int c) __asm__("FUN_086fdd74");
void init94090e87f8(char *p) __asm__("FUN_091977d8");
void inita4090e87f8(char *p) __asm__("FUN_090e87d4");
int name090e87f8(char *self) __asm__("FUN_086fcfd8");

void ctor090e87f8(char *self, int a, int b, int c) __asm__("FUN_090e87f8");

void ctor090e87f8(char *self, int a, int b, int c)
{
    base090e87f8(self, 62, a, str2090e87f8, str1090e87f8, b, c);
    char *p9 = self + 0x94;
    init94090e87f8(p9);
    char *p8 = self + 0xa4;
    inita4090e87f8(p8);
    *(int *)self = (int)vt0090e87f8;
    *(int *)(self + 4) = (int)vt0090e87f8 + 92;
    *(int *)p9 = (int)vt0090e87f8 + 112;
    *(int *)p8 = (int)vt1090e87f8;
    *(int *)(self + 124 + 56) = 0;
    CHBTrace trace(&trace090e87f8);
    trace.info(msg090e87f8, name090e87f8(self));
}

extern const CHBTraceInfo trace090e9cdc __asm__("d_09d7f610");
extern const char str1090e9cdc[] __asm__("s_099b9990");
extern const char str2090e9cdc[] __asm__("s_099b999c");
extern const char msg090e9cdc[] __asm__("s_099b99ac");
extern char vt0090e9cdc[] __asm__("d_099b9428");
extern char vt1090e9cdc[] __asm__("d_099b94ac");

void base090e9cdc(char *self, int kind, int a, const char *s2, const char *s1, int b, int c) __asm__("FUN_086fdd74");
void init94090e9cdc(char *p) __asm__("FUN_09198d18");
void inita4090e9cdc(char *p) __asm__("FUN_090e9cb8");
int name090e9cdc(char *self) __asm__("FUN_086fcfd8");

void ctor090e9cdc(char *self, int a, int b, int c) __asm__("FUN_090e9cdc");

void ctor090e9cdc(char *self, int a, int b, int c)
{
    base090e9cdc(self, 63, a, str2090e9cdc, str1090e9cdc, b, c);
    char *p9 = self + 0x94;
    init94090e9cdc(p9);
    char *p8 = self + 0xa4;
    inita4090e9cdc(p8);
    *(int *)self = (int)vt0090e9cdc;
    *(int *)(self + 4) = (int)vt0090e9cdc + 92;
    *(int *)p9 = (int)vt0090e9cdc + 112;
    *(int *)p8 = (int)vt1090e9cdc;
    *(int *)(self + 124 + 56) = 0;
    CHBTrace trace(&trace090e9cdc);
    trace.info(msg090e9cdc, name090e9cdc(self));
}

extern const CHBTraceInfo trace090ebcc0 __asm__("d_09d7f6b0");
extern const char str1090ebcc0[] __asm__("s_099bac60");
extern const char str2090ebcc0[] __asm__("s_099bac70");
extern const char msg090ebcc0[] __asm__("s_099bac80");
extern char vt0090ebcc0[] __asm__("d_099b9cf4");
extern char vt1090ebcc0[] __asm__("d_099b9d78");

void base090ebcc0(char *self, int kind, int a, const char *s2, const char *s1, int b, int c) __asm__("FUN_086fdd74");
void init94090ebcc0(char *p) __asm__("FUN_0871a370");
void inita4090ebcc0(char *p) __asm__("FUN_090ebc9c");
int name090ebcc0(char *self) __asm__("FUN_086fcfd8");

void ctor090ebcc0(char *self, int a, int b, int c) __asm__("FUN_090ebcc0");

void ctor090ebcc0(char *self, int a, int b, int c)
{
    base090ebcc0(self, 12, a, str2090ebcc0, str1090ebcc0, b, c);
    char *p9 = self + 0x94;
    init94090ebcc0(p9);
    char *p8 = self + 0xa4;
    inita4090ebcc0(p8);
    *(int *)self = (int)vt0090ebcc0;
    *(int *)(self + 4) = (int)vt0090ebcc0 + 92;
    *(int *)p9 = (int)vt0090ebcc0 + 112;
    *(int *)p8 = (int)vt1090ebcc0;
    *(int *)(self + 124 + 56) = 0;
    CHBTrace trace(&trace090ebcc0);
    trace.info(msg090ebcc0, name090ebcc0(self));
}

extern const CHBTraceInfo trace090ee958 __asm__("d_09d7f750");
extern const char str1090ee958[] __asm__("s_099bb9a0");
extern const char str2090ee958[] __asm__("s_099bb9ac");
extern const char msg090ee958[] __asm__("s_099bb9c0");
extern char vt0090ee958[] __asm__("d_099bb354");
extern char vt1090ee958[] __asm__("d_099bb3d8");

void base090ee958(char *self, int kind, int a, const char *s2, const char *s1, int b, int c) __asm__("FUN_086fdd74");
void init94090ee958(char *p) __asm__("FUN_0919d900");
void inita4090ee958(char *p) __asm__("FUN_090ee934");
int name090ee958(char *self) __asm__("FUN_086fcfd8");

void ctor090ee958(char *self, int a, int b, int c) __asm__("FUN_090ee958");

void ctor090ee958(char *self, int a, int b, int c)
{
    base090ee958(self, 9, a, str2090ee958, str1090ee958, b, c);
    char *p9 = self + 0x94;
    init94090ee958(p9);
    char *p8 = self + 0xa4;
    inita4090ee958(p8);
    *(int *)self = (int)vt0090ee958;
    *(int *)(self + 4) = (int)vt0090ee958 + 92;
    *(int *)p9 = (int)vt0090ee958 + 112;
    *(int *)p8 = (int)vt1090ee958;
    *(int *)(self + 124 + 56) = 0;
    CHBTrace trace(&trace090ee958);
    trace.info(msg090ee958, name090ee958(self));
}

extern const CHBTraceInfo trace090f09c8 __asm__("d_09d7f7f0");
extern const char str1090f09c8[] __asm__("s_099bcd60");
extern const char str2090f09c8[] __asm__("s_099bcd6c");
extern const char msg090f09c8[] __asm__("s_099bcd80");
extern char vt0090f09c8[] __asm__("d_099bbd58");
extern char vt1090f09c8[] __asm__("d_099bbddc");

void base090f09c8(char *self, int kind, int a, const char *s2, const char *s1, int b, int c) __asm__("FUN_086fdd74");
void init94090f09c8(char *p) __asm__("FUN_091a0db4");
void inita4090f09c8(char *p) __asm__("FUN_090f09a4");
int name090f09c8(char *self) __asm__("FUN_086fcfd8");

void ctor090f09c8(char *self, int a, int b, int c) __asm__("FUN_090f09c8");

void ctor090f09c8(char *self, int a, int b, int c)
{
    base090f09c8(self, 42, a, str2090f09c8, str1090f09c8, b, c);
    char *p9 = self + 0x94;
    init94090f09c8(p9);
    char *p8 = self + 0xa4;
    inita4090f09c8(p8);
    *(int *)self = (int)vt0090f09c8;
    *(int *)(self + 4) = (int)vt0090f09c8 + 92;
    *(int *)p9 = (int)vt0090f09c8 + 112;
    *(int *)p8 = (int)vt1090f09c8;
    *(int *)(self + 124 + 56) = 0;
    CHBTrace trace(&trace090f09c8);
    trace.info(msg090f09c8, name090f09c8(self));
}

extern const CHBTraceInfo trace090f385c __asm__("d_09d7f890");
extern const char str1090f385c[] __asm__("s_099bdeb0");
extern const char str2090f385c[] __asm__("s_099bdebc");
extern const char msg090f385c[] __asm__("s_099bdecc");
extern char vt0090f385c[] __asm__("d_099bd670");
extern char vt1090f385c[] __asm__("d_099bd6f4");

void base090f385c(char *self, int kind, int a, const char *s2, const char *s1, int b, int c) __asm__("FUN_086fdd74");
void init94090f385c(char *p) __asm__("FUN_0871c598");
void inita4090f385c(char *p) __asm__("FUN_090f3838");
int name090f385c(char *self) __asm__("FUN_086fcfd8");

void ctor090f385c(char *self, int a, int b, int c) __asm__("FUN_090f385c");

void ctor090f385c(char *self, int a, int b, int c)
{
    base090f385c(self, 44, a, str2090f385c, str1090f385c, b, c);
    char *p9 = self + 0x94;
    init94090f385c(p9);
    char *p8 = self + 0xa4;
    inita4090f385c(p8);
    *(int *)self = (int)vt0090f385c;
    *(int *)(self + 4) = (int)vt0090f385c + 92;
    *(int *)p9 = (int)vt0090f385c + 112;
    *(int *)p8 = (int)vt1090f385c;
    *(int *)(self + 124 + 56) = 0;
    CHBTrace trace(&trace090f385c);
    trace.info(msg090f385c, name090f385c(self));
}

extern const CHBTraceInfo trace090f65ec __asm__("d_09d7f930");
extern const char str1090f65ec[] __asm__("s_099bf204");
extern const char str2090f65ec[] __asm__("s_099bf210");
extern const char msg090f65ec[] __asm__("s_099bf218");
extern char vt0090f65ec[] __asm__("d_099be554");
extern char vt1090f65ec[] __asm__("d_099be5d8");

void base090f65ec(char *self, int kind, int a, const char *s2, const char *s1, int b, int c) __asm__("FUN_086fdd74");
void init94090f65ec(char *p) __asm__("FUN_091a8db4");
void inita4090f65ec(char *p) __asm__("FUN_090f65c8");
int name090f65ec(char *self) __asm__("FUN_086fcfd8");

void ctor090f65ec(char *self, int a, int b, int c) __asm__("FUN_090f65ec");

void ctor090f65ec(char *self, int a, int b, int c)
{
    base090f65ec(self, 25, a, str2090f65ec, str1090f65ec, b, c);
    char *p9 = self + 0x94;
    init94090f65ec(p9);
    char *p8 = self + 0xa4;
    inita4090f65ec(p8);
    *(int *)self = (int)vt0090f65ec;
    *(int *)(self + 4) = (int)vt0090f65ec + 92;
    *(int *)p9 = (int)vt0090f65ec + 112;
    *(int *)p8 = (int)vt1090f65ec;
    *(int *)(self + 124 + 56) = 0;
    CHBTrace trace(&trace090f65ec);
    trace.info(msg090f65ec, name090f65ec(self));
}

extern const CHBTraceInfo trace090fbf88 __asm__("d_09d7f9d0");
extern const char str1090fbf88[] __asm__("s_099c1b50");
extern const char str2090fbf88[] __asm__("s_099c1b5c");
extern const char msg090fbf88[] __asm__("s_099c1b68");
extern char vt0090fbf88[] __asm__("d_099bf938");
extern char vt1090fbf88[] __asm__("d_099bf9bc");

void base090fbf88(char *self, int kind, int a, const char *s2, const char *s1, int b, int c) __asm__("FUN_086fdd74");
void init94090fbf88(char *p) __asm__("FUN_091ae614");
void inita4090fbf88(char *p) __asm__("FUN_090fbf64");
int name090fbf88(char *self) __asm__("FUN_086fcfd8");

void ctor090fbf88(char *self, int a, int b, int c) __asm__("FUN_090fbf88");

void ctor090fbf88(char *self, int a, int b, int c)
{
    base090fbf88(self, 7, a, str2090fbf88, str1090fbf88, b, c);
    char *p9 = self + 0x94;
    init94090fbf88(p9);
    char *p8 = self + 0xa4;
    inita4090fbf88(p8);
    *(int *)self = (int)vt0090fbf88;
    *(int *)(self + 4) = (int)vt0090fbf88 + 92;
    *(int *)p9 = (int)vt0090fbf88 + 112;
    *(int *)p8 = (int)vt1090fbf88;
    *(int *)(self + 124 + 56) = 0;
    CHBTrace trace(&trace090fbf88);
    trace.info(msg090fbf88, name090fbf88(self));
}

extern const CHBTraceInfo trace090fe698 __asm__("d_09d7fa70");
extern const char str1090fe698[] __asm__("s_099c2448");
extern const char str2090fe698[] __asm__("s_099c2454");
extern const char msg090fe698[] __asm__("s_099c245c");
extern char vt0090fe698[] __asm__("d_099c1e78");
extern char vt1090fe698[] __asm__("d_099c1efc");

void base090fe698(char *self, int kind, int a, const char *s2, const char *s1, int b, int c) __asm__("FUN_086fdd74");
void init94090fe698(char *p) __asm__("FUN_091b0964");
void inita4090fe698(char *p) __asm__("FUN_090fe674");
int name090fe698(char *self) __asm__("FUN_086fcfd8");

void ctor090fe698(char *self, int a, int b, int c) __asm__("FUN_090fe698");

void ctor090fe698(char *self, int a, int b, int c)
{
    base090fe698(self, 19, a, str2090fe698, str1090fe698, b, c);
    char *p9 = self + 0x94;
    init94090fe698(p9);
    char *p8 = self + 0xa4;
    inita4090fe698(p8);
    *(int *)self = (int)vt0090fe698;
    *(int *)(self + 4) = (int)vt0090fe698 + 92;
    *(int *)p9 = (int)vt0090fe698 + 112;
    *(int *)p8 = (int)vt1090fe698;
    *(int *)(self + 124 + 56) = 0;
    CHBTrace trace(&trace090fe698);
    trace.info(msg090fe698, name090fe698(self));
}

extern const CHBTraceInfo trace09100a08 __asm__("d_09d7fb10");
extern const char str109100a08[] __asm__("s_099c3414");
extern const char str209100a08[] __asm__("s_099c3420");
extern const char msg09100a08[] __asm__("s_099c342c");
extern char vt009100a08[] __asm__("d_099c2854");
extern char vt109100a08[] __asm__("d_099c28d8");

void base09100a08(char *self, int kind, int a, const char *s2, const char *s1, int b, int c) __asm__("FUN_086fdd74");
void init9409100a08(char *p) __asm__("FUN_0871e548");
void inita409100a08(char *p) __asm__("FUN_091009e4");
int name09100a08(char *self) __asm__("FUN_086fcfd8");

void ctor09100a08(char *self, int a, int b, int c) __asm__("FUN_09100a08");

void ctor09100a08(char *self, int a, int b, int c)
{
    base09100a08(self, 100, a, str209100a08, str109100a08, b, c);
    char *p9 = self + 0x94;
    init9409100a08(p9);
    char *p8 = self + 0xa4;
    inita409100a08(p8);
    *(int *)self = (int)vt009100a08;
    *(int *)(self + 4) = (int)vt009100a08 + 92;
    *(int *)p9 = (int)vt009100a08 + 112;
    *(int *)p8 = (int)vt109100a08;
    *(int *)(self + 124 + 56) = 0;
    CHBTrace trace(&trace09100a08);
    trace.info(msg09100a08, name09100a08(self));
}

extern const CHBTraceInfo trace0910288c __asm__("d_09d7fbb0");
extern const char str10910288c[] __asm__("s_099c4618");
extern const char str20910288c[] __asm__("s_099c4624");
extern const char msg0910288c[] __asm__("s_099c4638");
extern char vt00910288c[] __asm__("d_099c3754");
extern char vt10910288c[] __asm__("d_099c37d8");

void base0910288c(char *self, int kind, int a, const char *s2, const char *s1, int b, int c) __asm__("FUN_086fdd74");
void init940910288c(char *p) __asm__("FUN_08721ae4");
void inita40910288c(char *p) __asm__("FUN_09102868");
int name0910288c(char *self) __asm__("FUN_086fcfd8");

void ctor0910288c(char *self, int a, int b, int c) __asm__("FUN_0910288c");

void ctor0910288c(char *self, int a, int b, int c)
{
    base0910288c(self, 46, a, str20910288c, str10910288c, b, c);
    char *p9 = self + 0x94;
    init940910288c(p9);
    char *p8 = self + 0xa4;
    inita40910288c(p8);
    *(int *)self = (int)vt00910288c;
    *(int *)(self + 4) = (int)vt00910288c + 92;
    *(int *)p9 = (int)vt00910288c + 112;
    *(int *)p8 = (int)vt10910288c;
    *(int *)(self + 124 + 56) = 0;
    CHBTrace trace(&trace0910288c);
    trace.info(msg0910288c, name0910288c(self));
}

extern const CHBTraceInfo trace09104a00 __asm__("d_09d7fc50");
extern const char str109104a00[] __asm__("s_099c5524");
extern const char str209104a00[] __asm__("s_099c5530");
extern const char msg09104a00[] __asm__("s_099c5540");
extern char vt009104a00[] __asm__("d_099c4ce0");
extern char vt109104a00[] __asm__("d_099c4d64");

void base09104a00(char *self, int kind, int a, const char *s2, const char *s1, int b, int c) __asm__("FUN_086fdd74");
void init9409104a00(char *p) __asm__("FUN_08724620");
void inita409104a00(char *p) __asm__("FUN_091049dc");
int name09104a00(char *self) __asm__("FUN_086fcfd8");

void ctor09104a00(char *self, int a, int b, int c) __asm__("FUN_09104a00");

void ctor09104a00(char *self, int a, int b, int c)
{
    base09104a00(self, 47, a, str209104a00, str109104a00, b, c);
    char *p9 = self + 0x94;
    init9409104a00(p9);
    char *p8 = self + 0xa4;
    inita409104a00(p8);
    *(int *)self = (int)vt009104a00;
    *(int *)(self + 4) = (int)vt009104a00 + 92;
    *(int *)p9 = (int)vt009104a00 + 112;
    *(int *)p8 = (int)vt109104a00;
    *(int *)(self + 124 + 56) = 0;
    CHBTrace trace(&trace09104a00);
    trace.info(msg09104a00, name09104a00(self));
}

extern const CHBTraceInfo trace0910695c __asm__("d_09d7fcf0");
extern const char str10910695c[] __asm__("s_099c61fc");
extern const char str20910695c[] __asm__("s_099c6208");
extern const char msg0910695c[] __asm__("s_099c6218");
extern char vt00910695c[] __asm__("d_099c59ec");
extern char vt10910695c[] __asm__("d_099c5a70");

void base0910695c(char *self, int kind, int a, const char *s2, const char *s1, int b, int c) __asm__("FUN_086fdd74");
void init940910695c(char *p) __asm__("FUN_087272b4");
void inita40910695c(char *p) __asm__("FUN_09106938");
int name0910695c(char *self) __asm__("FUN_086fcfd8");

void ctor0910695c(char *self, int a, int b, int c) __asm__("FUN_0910695c");

void ctor0910695c(char *self, int a, int b, int c)
{
    base0910695c(self, 48, a, str20910695c, str10910695c, b, c);
    char *p9 = self + 0x94;
    init940910695c(p9);
    char *p8 = self + 0xa4;
    inita40910695c(p8);
    *(int *)self = (int)vt00910695c;
    *(int *)(self + 4) = (int)vt00910695c + 92;
    *(int *)p9 = (int)vt00910695c + 112;
    *(int *)p8 = (int)vt10910695c;
    *(int *)(self + 124 + 56) = 0;
    CHBTrace trace(&trace0910695c);
    trace.info(msg0910695c, name0910695c(self));
}

extern const CHBTraceInfo trace0910a150 __asm__("d_09d7fd90");
extern const char str10910a150[] __asm__("s_099c8340");
extern const char str20910a150[] __asm__("s_099c834c");
extern const char msg0910a150[] __asm__("s_099c8360");
extern char vt00910a150[] __asm__("d_099c681c");
extern char vt10910a150[] __asm__("d_099c68a0");

void base0910a150(char *self, int kind, int a, const char *s2, const char *s1, int b, int c) __asm__("FUN_086fdd74");
void init940910a150(char *p) __asm__("FUN_0872cff8");
void inita40910a150(char *p) __asm__("FUN_0910a12c");
int name0910a150(char *self) __asm__("FUN_086fcfd8");

void ctor0910a150(char *self, int a, int b, int c) __asm__("FUN_0910a150");

void ctor0910a150(char *self, int a, int b, int c)
{
    base0910a150(self, 49, a, str20910a150, str10910a150, b, c);
    char *p9 = self + 0x94;
    init940910a150(p9);
    char *p8 = self + 0xa4;
    inita40910a150(p8);
    *(int *)self = (int)vt00910a150;
    *(int *)(self + 4) = (int)vt00910a150 + 92;
    *(int *)p9 = (int)vt00910a150 + 112;
    *(int *)p8 = (int)vt10910a150;
    *(int *)(self + 124 + 56) = 0;
    CHBTrace trace(&trace0910a150);
    trace.info(msg0910a150, name0910a150(self));
}

extern const CHBTraceInfo trace0910fb88 __asm__("d_09d7fe30");
extern const char str10910fb88[] __asm__("s_099ca724");
extern const char str20910fb88[] __asm__("s_099ca734");
extern const char msg0910fb88[] __asm__("s_099ca744");
extern char vt00910fb88[] __asm__("d_099c8e34");
extern char vt10910fb88[] __asm__("d_099c8eb8");

void base0910fb88(char *self, int kind, int a, const char *s2, const char *s1, int b, int c) __asm__("FUN_086fdd74");
void init940910fb88(char *p) __asm__("FUN_08733d9c");
void inita40910fb88(char *p) __asm__("FUN_0910fb64");
int name0910fb88(char *self) __asm__("FUN_086fcfd8");

void ctor0910fb88(char *self, int a, int b, int c) __asm__("FUN_0910fb88");

void ctor0910fb88(char *self, int a, int b, int c)
{
    base0910fb88(self, 10, a, str20910fb88, str10910fb88, b, c);
    char *p9 = self + 0x94;
    init940910fb88(p9);
    char *p8 = self + 0xa4;
    inita40910fb88(p8);
    *(int *)self = (int)vt00910fb88;
    *(int *)(self + 4) = (int)vt00910fb88 + 92;
    *(int *)p9 = (int)vt00910fb88 + 112;
    *(int *)p8 = (int)vt10910fb88;
    *(int *)(self + 124 + 56) = 0;
    CHBTrace trace(&trace0910fb88);
    trace.info(msg0910fb88, name0910fb88(self));
}

extern const CHBTraceInfo trace091136a8 __asm__("d_09d7fed0");
extern const char str1091136a8[] __asm__("s_099cbaa0");
extern const char str2091136a8[] __asm__("s_099cbaac");
extern const char msg091136a8[] __asm__("s_099cbab8");
extern char vt0091136a8[] __asm__("d_099cb3dc");
extern char vt1091136a8[] __asm__("d_099cb460");

void base091136a8(char *self, int kind, int a, const char *s2, const char *s1, int b, int c) __asm__("FUN_086fdd74");
void init94091136a8(char *p) __asm__("FUN_091b957c");
void inita4091136a8(char *p) __asm__("FUN_09113684");
int name091136a8(char *self) __asm__("FUN_086fcfd8");

void ctor091136a8(char *self, int a, int b, int c) __asm__("FUN_091136a8");

void ctor091136a8(char *self, int a, int b, int c)
{
    base091136a8(self, 22, a, str2091136a8, str1091136a8, b, c);
    char *p9 = self + 0x94;
    init94091136a8(p9);
    char *p8 = self + 0xa4;
    inita4091136a8(p8);
    *(int *)self = (int)vt0091136a8;
    *(int *)(self + 4) = (int)vt0091136a8 + 92;
    *(int *)p9 = (int)vt0091136a8 + 112;
    *(int *)p8 = (int)vt1091136a8;
    *(int *)(self + 124 + 56) = 0;
    CHBTrace trace(&trace091136a8);
    trace.info(msg091136a8, name091136a8(self));
}

extern const CHBTraceInfo trace09115b30 __asm__("d_09d7ff70");
extern const char str109115b30[] __asm__("s_099cca00");
extern const char str209115b30[] __asm__("s_099cca0c");
extern const char msg09115b30[] __asm__("s_099cca14");
extern char vt009115b30[] __asm__("d_099cbfac");
extern char vt109115b30[] __asm__("d_099cc030");

void base09115b30(char *self, int kind, int a, const char *s2, const char *s1, int b, int c) __asm__("FUN_086fdd74");
void init9409115b30(char *p) __asm__("FUN_087386a8");
void inita409115b30(char *p) __asm__("FUN_09115b0c");
int name09115b30(char *self) __asm__("FUN_086fcfd8");

void ctor09115b30(char *self, int a, int b, int c) __asm__("FUN_09115b30");

void ctor09115b30(char *self, int a, int b, int c)
{
    base09115b30(self, 26, a, str209115b30, str109115b30, b, c);
    char *p9 = self + 0x94;
    init9409115b30(p9);
    char *p8 = self + 0xa4;
    inita409115b30(p8);
    *(int *)self = (int)vt009115b30;
    *(int *)(self + 4) = (int)vt009115b30 + 92;
    *(int *)p9 = (int)vt009115b30 + 112;
    *(int *)p8 = (int)vt109115b30;
    *(int *)(self + 124 + 56) = 0;
    CHBTrace trace(&trace09115b30);
    trace.info(msg09115b30, name09115b30(self));
}

extern const CHBTraceInfo trace091180e0 __asm__("d_09d80010");
extern const char str1091180e0[] __asm__("s_099cd860");
extern const char str2091180e0[] __asm__("s_099cd86c");
extern const char msg091180e0[] __asm__("s_099cd884");
extern char vt0091180e0[] __asm__("d_099cd178");
extern char vt1091180e0[] __asm__("d_099cd1fc");

void base091180e0(char *self, int kind, int a, const char *s2, const char *s1, int b, int c) __asm__("FUN_086fdd74");
void init94091180e0(char *p) __asm__("FUN_091be1e0");
void inita4091180e0(char *p) __asm__("FUN_091180bc");
int name091180e0(char *self) __asm__("FUN_086fcfd8");

void ctor091180e0(char *self, int a, int b, int c) __asm__("FUN_091180e0");

void ctor091180e0(char *self, int a, int b, int c)
{
    base091180e0(self, 34, a, str2091180e0, str1091180e0, b, c);
    char *p9 = self + 0x94;
    init94091180e0(p9);
    char *p8 = self + 0xa4;
    inita4091180e0(p8);
    *(int *)self = (int)vt0091180e0;
    *(int *)(self + 4) = (int)vt0091180e0 + 92;
    *(int *)p9 = (int)vt0091180e0 + 112;
    *(int *)p8 = (int)vt1091180e0;
    *(int *)(self + 124 + 56) = 0;
    CHBTrace trace(&trace091180e0);
    trace.info(msg091180e0, name091180e0(self));
}

extern const CHBTraceInfo trace0911b1cc __asm__("d_09d800b0");
extern const char str10911b1cc[] __asm__("s_099ceec4");
extern const char str20911b1cc[] __asm__("s_099ceed0");
extern const char msg0911b1cc[] __asm__("s_099ceedc");
extern char vt00911b1cc[] __asm__("d_099cdc3c");
extern char vt10911b1cc[] __asm__("d_099cdcc0");

void base0911b1cc(char *self, int kind, int a, const char *s2, const char *s1, int b, int c) __asm__("FUN_086fdd74");
void init940911b1cc(char *p) __asm__("FUN_091c1da4");
void inita40911b1cc(char *p) __asm__("FUN_0911b1a8");
int name0911b1cc(char *self) __asm__("FUN_086fcfd8");

void ctor0911b1cc(char *self, int a, int b, int c) __asm__("FUN_0911b1cc");

void ctor0911b1cc(char *self, int a, int b, int c)
{
    base0911b1cc(self, 35, a, str20911b1cc, str10911b1cc, b, c);
    char *p9 = self + 0x94;
    init940911b1cc(p9);
    char *p8 = self + 0xa4;
    inita40911b1cc(p8);
    *(int *)self = (int)vt00911b1cc;
    *(int *)(self + 4) = (int)vt00911b1cc + 92;
    *(int *)p9 = (int)vt00911b1cc + 112;
    *(int *)p8 = (int)vt10911b1cc;
    *(int *)(self + 124 + 56) = 0;
    CHBTrace trace(&trace0911b1cc);
    trace.info(msg0911b1cc, name0911b1cc(self));
}

extern const CHBTraceInfo trace0911e840 __asm__("d_09d80150");
extern const char str10911e840[] __asm__("s_099d054c");
extern const char str20911e840[] __asm__("s_099d0558");
extern const char msg0911e840[] __asm__("s_099d056c");
extern char vt00911e840[] __asm__("d_099cf924");
extern char vt10911e840[] __asm__("d_099cf9a8");

void base0911e840(char *self, int kind, int a, const char *s2, const char *s1, int b, int c) __asm__("FUN_086fdd74");
void init940911e840(char *p) __asm__("FUN_091c5314");
void inita40911e840(char *p) __asm__("FUN_0911e81c");
int name0911e840(char *self) __asm__("FUN_086fcfd8");

void ctor0911e840(char *self, int a, int b, int c) __asm__("FUN_0911e840");

void ctor0911e840(char *self, int a, int b, int c)
{
    base0911e840(self, 54, a, str20911e840, str10911e840, b, c);
    char *p9 = self + 0x94;
    init940911e840(p9);
    char *p8 = self + 0xa4;
    inita40911e840(p8);
    *(int *)self = (int)vt00911e840;
    *(int *)(self + 4) = (int)vt00911e840 + 92;
    *(int *)p9 = (int)vt00911e840 + 112;
    *(int *)p8 = (int)vt10911e840;
    *(int *)(self + 124 + 56) = 0;
    CHBTrace trace(&trace0911e840);
    trace.info(msg0911e840, name0911e840(self));
}

extern const CHBTraceInfo trace09120ed0 __asm__("d_09d801f0");
extern const char str109120ed0[] __asm__("s_099d13dc");
extern const char str209120ed0[] __asm__("s_099d13e8");
extern const char msg09120ed0[] __asm__("s_099d13f8");
extern char vt009120ed0[] __asm__("d_099d0c44");
extern char vt109120ed0[] __asm__("d_099d0cc8");

void base09120ed0(char *self, int kind, int a, const char *s2, const char *s1, int b, int c) __asm__("FUN_086fdd74");
void init9409120ed0(char *p) __asm__("FUN_091c6ef8");
void inita409120ed0(char *p) __asm__("FUN_09120eac");
int name09120ed0(char *self) __asm__("FUN_086fcfd8");

void ctor09120ed0(char *self, int a, int b, int c) __asm__("FUN_09120ed0");

void ctor09120ed0(char *self, int a, int b, int c)
{
    base09120ed0(self, 21, a, str209120ed0, str109120ed0, b, c);
    char *p9 = self + 0x94;
    init9409120ed0(p9);
    char *p8 = self + 0xa4;
    inita409120ed0(p8);
    *(int *)self = (int)vt009120ed0;
    *(int *)(self + 4) = (int)vt009120ed0 + 92;
    *(int *)p9 = (int)vt009120ed0 + 112;
    *(int *)p8 = (int)vt109120ed0;
    *(int *)(self + 124 + 56) = 0;
    CHBTrace trace(&trace09120ed0);
    trace.info(msg09120ed0, name09120ed0(self));
}

