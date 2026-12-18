/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:     _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo ti08db7354 __asm__("d_09d0f9ac");
extern const char m08db7354[] __asm__("s_0984f850");
void sub08db7354(char *) __asm__("FUN_08db704c");
void f08db7354(char *self) __asm__("FUN_08db7354");
void f08db7354(char *self)
{
    CHBTrace t(&ti08db7354);
    t.info(m08db7354);
    sub08db7354(self + 144);
}

extern const CHBTraceInfo ti08dba03c __asm__("d_09d0f9c4");
extern const char m08dba03c[] __asm__("s_09850160");
void sub08dba03c(char *) __asm__("FUN_08db8d84");
void f08dba03c(char *self) __asm__("FUN_08dba03c");
void f08dba03c(char *self)
{
    CHBTrace t(&ti08dba03c);
    t.info(m08dba03c);
    sub08dba03c(self + 1012);
}

extern const CHBTraceInfo ti08dc61dc __asm__("d_09d0fa60");
extern const char m08dc61dc[] __asm__("s_098513d0");
void sub08dc61dc(char *) __asm__("FUN_08db73c8");
void f08dc61dc(char *self) __asm__("FUN_08dc61dc");
void f08dc61dc(char *self)
{
    CHBTrace t(&ti08dc61dc);
    t.info(m08dc61dc);
    sub08dc61dc(self + 144);
}

extern const CHBTraceInfo ti0930c4c0 __asm__("d_09d8a364");
extern const char m0930c4c0[] __asm__("s_09a0c538");
void sub0930c4c0(char *) __asm__("FUN_0932503c");
void f0930c4c0(char *self) __asm__("FUN_0930c4c0");
void f0930c4c0(char *self)
{
    CHBTrace t(&ti0930c4c0);
    t.info(m0930c4c0);
    sub0930c4c0(self + 3500);
}
