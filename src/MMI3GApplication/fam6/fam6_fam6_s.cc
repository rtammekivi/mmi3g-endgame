/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9T08990eb0C1Ev=0x0898fe18 _ZN9T08990eb0C1ERKS_=0x089906cc _ZN9T08990eb0D1Ev=0x089901f4 _ZN9T08991160C1Ev=0x0898fe18 _ZN9T08991160C1ERKS_=0x089906cc _ZN9T08991160D1Ev=0x089901f4 _ZN9T089912a8C1Ev=0x0898fe18 _ZN9T089912a8C1ERKS_=0x089906cc _ZN9T089912a8D1Ev=0x089901f4 _ZN9T08991548C1Ev=0x0898fe18 _ZN9T08991548C1ERKS_=0x089906cc _ZN9T08991548D1Ev=0x089901f4 _ZN9T08991680C1Ev=0x0898fe18 _ZN9T08991680C1ERKS_=0x089906cc _ZN9T08991680D1Ev=0x089901f4 _ZN9T089917b8C1Ev=0x0898fe18 _ZN9T089917b8C1ERKS_=0x089906cc _ZN9T089917b8D1Ev=0x089901f4 _ZN9T08991900C1Ev=0x0898fe18 _ZN9T08991900C1ERKS_=0x089906cc _ZN9T08991900D1Ev=0x089901f4 _ZN9T08991a48C1Ev=0x0898fe18 _ZN9T08991a48C1ERKS_=0x089906cc _ZN9T08991a48D1Ev=0x089901f4 _ZN9T08991b90C1Ev=0x0898fe18 _ZN9T08991b90C1ERKS_=0x089906cc _ZN9T08991b90D1Ev=0x089901f4 _ZN9T08991e60C1Ev=0x0898fe18 _ZN9T08991e60C1ERKS_=0x089906cc _ZN9T08991e60D1Ev=0x089901f4 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
struct T08990eb0 {
    char b[16];
    T08990eb0();
    T08990eb0(const T08990eb0 &);
    ~T08990eb0();
    void set(int *) __asm__("FUN_08990dec");
};
extern const CHBTraceInfo i08990eb0 __asm__("d_09d06d8c");
int g08990eb0(char *, int, int) __asm__("FUN_0898fa7c");
void h08990eb0(char *, T08990eb0 *, int) __asm__("FUN_08990850");
void f08990eb0(char *self, int a, int b) __asm__("FUN_08990eb0");
void f08990eb0(char *self, int a, int b)
{
    CHBTrace trace(&i08990eb0);
    T08990eb0 x;
    int k = 7;
    x.set(&k);
    T08990eb0 y(x);
    h08990eb0(self, &y, g08990eb0(self, a, b));
}

struct T08991160 {
    char b[16];
    T08991160();
    T08991160(const T08991160 &);
    ~T08991160();
    void set(int *) __asm__("FUN_08990dec");
};
extern const CHBTraceInfo i08991160 __asm__("d_09d06da4");
int g08991160(char *, int, int) __asm__("FUN_0898fa7c");
void h08991160(char *, T08991160 *, int) __asm__("FUN_08990850");
void f08991160(char *self, int a, int b) __asm__("FUN_08991160");
void f08991160(char *self, int a, int b)
{
    CHBTrace trace(&i08991160);
    T08991160 x;
    int k = 4;
    x.set(&k);
    T08991160 y(x);
    h08991160(self, &y, g08991160(self, a, b));
}

struct T089912a8 {
    char b[16];
    T089912a8();
    T089912a8(const T089912a8 &);
    ~T089912a8();
    void set(int *) __asm__("FUN_08990dec");
};
extern const CHBTraceInfo i089912a8 __asm__("d_09d06db0");
int g089912a8(char *, int, int) __asm__("FUN_0898fa7c");
void h089912a8(char *, T089912a8 *, int) __asm__("FUN_08990850");
void f089912a8(char *self, int a, int b) __asm__("FUN_089912a8");
void f089912a8(char *self, int a, int b)
{
    CHBTrace trace(&i089912a8);
    T089912a8 x;
    int k = 6;
    x.set(&k);
    T089912a8 y(x);
    h089912a8(self, &y, g089912a8(self, a, b));
}

struct T08991548 {
    char b[16];
    T08991548();
    T08991548(const T08991548 &);
    ~T08991548();
    void set(int *) __asm__("FUN_08990dec");
};
extern const CHBTraceInfo i08991548 __asm__("d_09d06dc8");
int g08991548(char *, int, int) __asm__("FUN_0898fa7c");
void h08991548(char *, T08991548 *, int) __asm__("FUN_08990850");
void f08991548(char *self, int a, int b) __asm__("FUN_08991548");
void f08991548(char *self, int a, int b)
{
    CHBTrace trace(&i08991548);
    T08991548 x;
    int k = 4;
    x.set(&k);
    T08991548 y(x);
    h08991548(self, &y, g08991548(self, a, b));
}

struct T08991680 {
    char b[16];
    T08991680();
    T08991680(const T08991680 &);
    ~T08991680();
    void set(int *) __asm__("FUN_08990dec");
};
extern const CHBTraceInfo i08991680 __asm__("d_09d06dd4");
int g08991680(char *, int, int) __asm__("FUN_0898fa7c");
void h08991680(char *, T08991680 *, int) __asm__("FUN_08990850");
void f08991680(char *self, int a, int b) __asm__("FUN_08991680");
void f08991680(char *self, int a, int b)
{
    CHBTrace trace(&i08991680);
    T08991680 x;
    int k = 5;
    x.set(&k);
    T08991680 y(x);
    h08991680(self, &y, g08991680(self, a, b));
}

struct T089917b8 {
    char b[16];
    T089917b8();
    T089917b8(const T089917b8 &);
    ~T089917b8();
    void set(int *) __asm__("FUN_08990dec");
};
extern const CHBTraceInfo i089917b8 __asm__("d_09d06de0");
int g089917b8(char *, int, int) __asm__("FUN_0898fa7c");
void h089917b8(char *, T089917b8 *, int) __asm__("FUN_08990850");
void f089917b8(char *self, int a, int b) __asm__("FUN_089917b8");
void f089917b8(char *self, int a, int b)
{
    CHBTrace trace(&i089917b8);
    T089917b8 x;
    int k = 5;
    x.set(&k);
    T089917b8 y(x);
    h089917b8(self, &y, g089917b8(self, a, b));
}

struct T08991900 {
    char b[16];
    T08991900();
    T08991900(const T08991900 &);
    ~T08991900();
    void set(int *) __asm__("FUN_08990dec");
};
extern const CHBTraceInfo i08991900 __asm__("d_09d06dec");
int g08991900(char *, int, int) __asm__("FUN_0898fa7c");
void h08991900(char *, T08991900 *, int) __asm__("FUN_08990850");
void f08991900(char *self, int a, int b) __asm__("FUN_08991900");
void f08991900(char *self, int a, int b)
{
    CHBTrace trace(&i08991900);
    T08991900 x;
    int k = 5;
    x.set(&k);
    T08991900 y(x);
    h08991900(self, &y, g08991900(self, a, b));
}

struct T08991a48 {
    char b[16];
    T08991a48();
    T08991a48(const T08991a48 &);
    ~T08991a48();
    void set(int *) __asm__("FUN_08990dec");
};
extern const CHBTraceInfo i08991a48 __asm__("d_09d06df8");
int g08991a48(char *, int, int) __asm__("FUN_0898fa7c");
void h08991a48(char *, T08991a48 *, int) __asm__("FUN_08990850");
void f08991a48(char *self, int a, int b) __asm__("FUN_08991a48");
void f08991a48(char *self, int a, int b)
{
    CHBTrace trace(&i08991a48);
    T08991a48 x;
    int k = 5;
    x.set(&k);
    T08991a48 y(x);
    h08991a48(self, &y, g08991a48(self, a, b));
}

struct T08991b90 {
    char b[16];
    T08991b90();
    T08991b90(const T08991b90 &);
    ~T08991b90();
    void set(int *) __asm__("FUN_08990dec");
};
extern const CHBTraceInfo i08991b90 __asm__("d_09d06e04");
int g08991b90(char *, int, int) __asm__("FUN_0898fa7c");
void h08991b90(char *, T08991b90 *, int) __asm__("FUN_08990850");
void f08991b90(char *self, int a, int b) __asm__("FUN_08991b90");
void f08991b90(char *self, int a, int b)
{
    CHBTrace trace(&i08991b90);
    T08991b90 x;
    int k = 3;
    x.set(&k);
    T08991b90 y(x);
    h08991b90(self, &y, g08991b90(self, a, b));
}

struct T08991e60 {
    char b[16];
    T08991e60();
    T08991e60(const T08991e60 &);
    ~T08991e60();
    void set(int *) __asm__("FUN_08990dec");
};
extern const CHBTraceInfo i08991e60 __asm__("d_09d06e40");
int g08991e60(char *, int, int) __asm__("FUN_0898fa7c");
void h08991e60(char *, T08991e60 *, int) __asm__("FUN_08990850");
void f08991e60(char *self, int a, int b) __asm__("FUN_08991e60");
void f08991e60(char *self, int a, int b)
{
    CHBTrace trace(&i08991e60);
    T08991e60 x;
    int k = 4;
    x.set(&k);
    T08991e60 y(x);
    h08991e60(self, &y, g08991e60(self, a, b));
}
