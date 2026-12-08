/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9T08990e08C1Ev=0x0898fe18 _ZN9T08990e08C1ERKS_=0x089906cc _ZN9T08990e08D1Ev=0x089901f4 _ZN9T089910b8C1Ev=0x0898fe18 _ZN9T089910b8C1ERKS_=0x089906cc _ZN9T089910b8D1Ev=0x089901f4 _ZN9T08991200C1Ev=0x0898fe18 _ZN9T08991200C1ERKS_=0x089906cc _ZN9T08991200D1Ev=0x089901f4 _ZN9T08991858C1Ev=0x0898fe18 _ZN9T08991858C1ERKS_=0x089906cc _ZN9T08991858D1Ev=0x089901f4 _ZN9T089919a0C1Ev=0x0898fe18 _ZN9T089919a0C1ERKS_=0x089906cc _ZN9T089919a0D1Ev=0x089901f4 _ZN9T08991ae8C1Ev=0x0898fe18 _ZN9T08991ae8C1ERKS_=0x089906cc _ZN9T08991ae8D1Ev=0x089901f4 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
struct T08990e08 {
    char b[16];
    T08990e08();
    T08990e08(const T08990e08 &);
    ~T08990e08();
    void set(int *) __asm__("FUN_08990dec");
};
extern const CHBTraceInfo i08990e08 __asm__("d_09d06c6c");
extern const char s08990e08[] __asm__("s_0970138c");
int g08990e08(char *, int *) __asm__("FUN_0898fc60");
void h08990e08(char *, T08990e08 *, int) __asm__("FUN_08990850");
void f08990e08(char *self, int a) __asm__("FUN_08990e08");
void f08990e08(char *self, int a)
{
    CHBTrace trace(&i08990e08);
    trace.info(s08990e08, a);
    T08990e08 x;
    int k = 7;
    x.set(&k);
    T08990e08 y(x);
    h08990e08(self, &y, g08990e08(self, &a));
}

struct T089910b8 {
    char b[16];
    T089910b8();
    T089910b8(const T089910b8 &);
    ~T089910b8();
    void set(int *) __asm__("FUN_08990dec");
};
extern const CHBTraceInfo i089910b8 __asm__("d_09d06c84");
extern const char s089910b8[] __asm__("s_097013ec");
int g089910b8(char *, int *) __asm__("FUN_0898fc60");
void h089910b8(char *, T089910b8 *, int) __asm__("FUN_08990850");
void f089910b8(char *self, int a) __asm__("FUN_089910b8");
void f089910b8(char *self, int a)
{
    CHBTrace trace(&i089910b8);
    trace.info(s089910b8, a);
    T089910b8 x;
    int k = 4;
    x.set(&k);
    T089910b8 y(x);
    h089910b8(self, &y, g089910b8(self, &a));
}

struct T08991200 {
    char b[16];
    T08991200();
    T08991200(const T08991200 &);
    ~T08991200();
    void set(int *) __asm__("FUN_08990dec");
};
extern const CHBTraceInfo i08991200 __asm__("d_09d06c90");
extern const char s08991200[] __asm__("s_0970141c");
int g08991200(char *, int *) __asm__("FUN_0898fc60");
void h08991200(char *, T08991200 *, int) __asm__("FUN_08990850");
void f08991200(char *self, int a) __asm__("FUN_08991200");
void f08991200(char *self, int a)
{
    CHBTrace trace(&i08991200);
    trace.info(s08991200, a);
    T08991200 x;
    int k = 6;
    x.set(&k);
    T08991200 y(x);
    h08991200(self, &y, g08991200(self, &a));
}

struct T08991858 {
    char b[16];
    T08991858();
    T08991858(const T08991858 &);
    ~T08991858();
    void set(int *) __asm__("FUN_08990dec");
};
extern const CHBTraceInfo i08991858 __asm__("d_09d06ccc");
extern const char s08991858[] __asm__("s_0970147c");
int g08991858(char *, int *) __asm__("FUN_0898fc60");
void h08991858(char *, T08991858 *, int) __asm__("FUN_08990850");
void f08991858(char *self, int a) __asm__("FUN_08991858");
void f08991858(char *self, int a)
{
    CHBTrace trace(&i08991858);
    trace.info(s08991858, a);
    T08991858 x;
    int k = 5;
    x.set(&k);
    T08991858 y(x);
    h08991858(self, &y, g08991858(self, &a));
}

struct T089919a0 {
    char b[16];
    T089919a0();
    T089919a0(const T089919a0 &);
    ~T089919a0();
    void set(int *) __asm__("FUN_08990dec");
};
extern const CHBTraceInfo i089919a0 __asm__("d_09d06cd8");
extern const char s089919a0[] __asm__("s_097014a8");
int g089919a0(char *, int *) __asm__("FUN_0898fc60");
void h089919a0(char *, T089919a0 *, int) __asm__("FUN_08990850");
void f089919a0(char *self, int a) __asm__("FUN_089919a0");
void f089919a0(char *self, int a)
{
    CHBTrace trace(&i089919a0);
    trace.info(s089919a0, a);
    T089919a0 x;
    int k = 5;
    x.set(&k);
    T089919a0 y(x);
    h089919a0(self, &y, g089919a0(self, &a));
}

struct T08991ae8 {
    char b[16];
    T08991ae8();
    T08991ae8(const T08991ae8 &);
    ~T08991ae8();
    void set(int *) __asm__("FUN_08990dec");
};
extern const CHBTraceInfo i08991ae8 __asm__("d_09d06ce4");
extern const char s08991ae8[] __asm__("s_097014d0");
int g08991ae8(char *, int *) __asm__("FUN_0898fc60");
void h08991ae8(char *, T08991ae8 *, int) __asm__("FUN_08990850");
void f08991ae8(char *self, int a) __asm__("FUN_08991ae8");
void f08991ae8(char *self, int a)
{
    CHBTrace trace(&i08991ae8);
    trace.info(s08991ae8, a);
    T08991ae8 x;
    int k = 3;
    x.set(&k);
    T08991ae8 y(x);
    h08991ae8(self, &y, g08991ae8(self, &a));
}
