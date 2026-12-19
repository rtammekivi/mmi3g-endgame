/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9X08e46d84C1Ei=0x08e46d84 _ZTV9X08e46d84=0x0986c100 _ZN9B08e46d84C2Ei=0x08e47838 _ZN9C08e46d84C2Ev=0x08e46d60 _ZN9X08e47e24C1Ei=0x08e47e24 _ZTV9X08e47e24=0x0986c324 _ZN9B08e47e24C2Ei=0x08e47838 _ZN9C08e47e24C2Ev=0x08e47e00 _ZN9X08e4831cC1Ei=0x08e4831c _ZTV9X08e4831c=0x0986c3a0 _ZN9B08e4831cC2Ei=0x08e47838 _ZN9C08e4831cC2Ev=0x08e482f8 _ZN9X08e48814C1Ei=0x08e48814 _ZTV9X08e48814=0x0986c41c _ZN9B08e48814C2Ei=0x08e47838 _ZN9C08e48814C2Ev=0x08e487f0 _ZN9X08e48d0cC1Ei=0x08e48d0c _ZTV9X08e48d0c=0x0986c498 _ZN9B08e48d0cC2Ei=0x08e47838 _ZN9C08e48d0cC2Ev=0x08e48ce8 _ZN9X08e49204C1Ei=0x08e49204 _ZTV9X08e49204=0x0986c514 _ZN9B08e49204C2Ei=0x08e47838 _ZN9C08e49204C2Ev=0x08e491e0 _ZN9X08e496fcC1Ei=0x08e496fc _ZTV9X08e496fc=0x0986c590 _ZN9B08e496fcC2Ei=0x08e47838 _ZN9C08e496fcC2Ev=0x08e496d8 _ZN9X08e49bf4C1Ei=0x08e49bf4 _ZTV9X08e49bf4=0x0986c60c _ZN9B08e49bf4C2Ei=0x08e47838 _ZN9C08e49bf4C2Ev=0x08e49bd0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct B08e46d84 {
    B08e46d84(int a);
    virtual ~B08e46d84();
    virtual void v0();
    virtual void v1();
    virtual void v2();
    void m2() __asm__("FUN_08e46c84");
    char m[64];
};
struct C08e46d84 {
    C08e46d84();
    virtual ~C08e46d84();
    void m1() __asm__("FUN_08e46c48");
};
struct X08e46d84 : B08e46d84, C08e46d84 {
    X08e46d84(int a);
    ~X08e46d84();
};
extern short g08e46d84 __asm__("d_09a5b16c");
int h08e46d84() __asm__("FUN_08083014");
X08e46d84::X08e46d84(int a) : B08e46d84(a)
{
    m1();
    g08e46d84 = h08e46d84();
    m2();
}

struct B08e47e24 {
    B08e47e24(int a);
    virtual ~B08e47e24();
    virtual void v0();
    virtual void v1();
    virtual void v2();
    void m2() __asm__("FUN_08e47d24");
    char m[64];
};
struct C08e47e24 {
    C08e47e24();
    virtual ~C08e47e24();
    void m1() __asm__("FUN_08e47ce8");
};
struct X08e47e24 : B08e47e24, C08e47e24 {
    X08e47e24(int a);
    ~X08e47e24();
};
extern short g08e47e24 __asm__("d_09a5b178");
int h08e47e24() __asm__("FUN_08083014");
X08e47e24::X08e47e24(int a) : B08e47e24(a)
{
    m1();
    g08e47e24 = h08e47e24();
    m2();
}

struct B08e4831c {
    B08e4831c(int a);
    virtual ~B08e4831c();
    virtual void v0();
    virtual void v1();
    virtual void v2();
    void m2() __asm__("FUN_08e4821c");
    char m[64];
};
struct C08e4831c {
    C08e4831c();
    virtual ~C08e4831c();
    void m1() __asm__("FUN_08e481e0");
};
struct X08e4831c : B08e4831c, C08e4831c {
    X08e4831c(int a);
    ~X08e4831c();
};
extern short g08e4831c __asm__("d_09a5b184");
int h08e4831c() __asm__("FUN_08083014");
X08e4831c::X08e4831c(int a) : B08e4831c(a)
{
    m1();
    g08e4831c = h08e4831c();
    m2();
}

struct B08e48814 {
    B08e48814(int a);
    virtual ~B08e48814();
    virtual void v0();
    virtual void v1();
    virtual void v2();
    void m2() __asm__("FUN_08e48714");
    char m[64];
};
struct C08e48814 {
    C08e48814();
    virtual ~C08e48814();
    void m1() __asm__("FUN_08e486d8");
};
struct X08e48814 : B08e48814, C08e48814 {
    X08e48814(int a);
    ~X08e48814();
};
extern short g08e48814 __asm__("d_09a5b190");
int h08e48814() __asm__("FUN_08083014");
X08e48814::X08e48814(int a) : B08e48814(a)
{
    m1();
    g08e48814 = h08e48814();
    m2();
}

struct B08e48d0c {
    B08e48d0c(int a);
    virtual ~B08e48d0c();
    virtual void v0();
    virtual void v1();
    virtual void v2();
    void m2() __asm__("FUN_08e48c0c");
    char m[64];
};
struct C08e48d0c {
    C08e48d0c();
    virtual ~C08e48d0c();
    void m1() __asm__("FUN_08e48bd0");
};
struct X08e48d0c : B08e48d0c, C08e48d0c {
    X08e48d0c(int a);
    ~X08e48d0c();
};
extern short g08e48d0c __asm__("d_09a5b19c");
int h08e48d0c() __asm__("FUN_08083014");
X08e48d0c::X08e48d0c(int a) : B08e48d0c(a)
{
    m1();
    g08e48d0c = h08e48d0c();
    m2();
}

struct B08e49204 {
    B08e49204(int a);
    virtual ~B08e49204();
    virtual void v0();
    virtual void v1();
    virtual void v2();
    void m2() __asm__("FUN_08e49104");
    char m[64];
};
struct C08e49204 {
    C08e49204();
    virtual ~C08e49204();
    void m1() __asm__("FUN_08e490c8");
};
struct X08e49204 : B08e49204, C08e49204 {
    X08e49204(int a);
    ~X08e49204();
};
extern short g08e49204 __asm__("d_09a5b1a8");
int h08e49204() __asm__("FUN_08083014");
X08e49204::X08e49204(int a) : B08e49204(a)
{
    m1();
    g08e49204 = h08e49204();
    m2();
}

struct B08e496fc {
    B08e496fc(int a);
    virtual ~B08e496fc();
    virtual void v0();
    virtual void v1();
    virtual void v2();
    void m2() __asm__("FUN_08e495fc");
    char m[64];
};
struct C08e496fc {
    C08e496fc();
    virtual ~C08e496fc();
    void m1() __asm__("FUN_08e495c0");
};
struct X08e496fc : B08e496fc, C08e496fc {
    X08e496fc(int a);
    ~X08e496fc();
};
extern short g08e496fc __asm__("d_09a5b1b4");
int h08e496fc() __asm__("FUN_08083014");
X08e496fc::X08e496fc(int a) : B08e496fc(a)
{
    m1();
    g08e496fc = h08e496fc();
    m2();
}

struct B08e49bf4 {
    B08e49bf4(int a);
    virtual ~B08e49bf4();
    virtual void v0();
    virtual void v1();
    virtual void v2();
    void m2() __asm__("FUN_08e49af4");
    char m[64];
};
struct C08e49bf4 {
    C08e49bf4();
    virtual ~C08e49bf4();
    void m1() __asm__("FUN_08e49ab8");
};
struct X08e49bf4 : B08e49bf4, C08e49bf4 {
    X08e49bf4(int a);
    ~X08e49bf4();
};
extern short g08e49bf4 __asm__("d_09a5b1c0");
int h08e49bf4() __asm__("FUN_08083014");
X08e49bf4::X08e49bf4(int a) : B08e49bf4(a)
{
    m1();
    g08e49bf4 = h08e49bf4();
    m2();
}
