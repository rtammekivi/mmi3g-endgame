/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fcheck-new */
/* asmtree-syms: _ZN9A0804d990C1Ev=0x089c5d28 _ZN9B0804d990C1EP9A0804d990=0x08553dac _Znwj=0x0807e738 _ZN9A0804ddd0C1Ev=0x08556228 _ZN9B0804ddd0C1EP9A0804ddd0=0x0805f88c _Znwj=0x0807e738 _ZN9A0804e700C1Ev=0x0855ef48 _ZN9B0804e700C1EP9A0804e700=0x08119ce0 _Znwj=0x0807e738 _ZN9A0804edfcC1Ev=0x085578cc _ZN9B0804edfcC1EP9A0804edfc=0x085575bc _Znwj=0x0807e738 _ZN9A0804ee74C1Ev=0x08556e7c _ZN9B0804ee74C1EP9A0804ee74=0x080ba75c _Znwj=0x0807e738 _ZN9A0804efb8C1Ev=0x08558d4c _ZN9B0804efb8C1EP9A0804efb8=0x080d3018 _Znwj=0x0807e738 _ZN9A0804f0bcC1Ev=0x0804f098 _ZN9B0804f0bcC1EP9A0804f0bc=0x080d58bc _Znwj=0x0807e738 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

class A0804d990 {
public:
    A0804d990();
    char m_0[1];
};
struct X0804d990 {
    char m_x[248];
};
struct Y0804d990 {
    int m_0;
    void *m_4;
    int m_8;
    A0804d990 *m_12;
};
class B0804d990 : public X0804d990, public Y0804d990 {
public:
    B0804d990(A0804d990 *a);
    char m_r[540 - 248 - 16];
};
extern char fn0804d990[] __asm__("FUN_0804d95c");
Y0804d990 *f0804d990() __asm__("FUN_0804d990");
Y0804d990 *f0804d990()
{
    A0804d990 *a = new A0804d990;
    Y0804d990 *b = new B0804d990(a);
    b->m_12 = a;
    b->m_4 = fn0804d990;
    return b;
}

class A0804ddd0 {
public:
    A0804ddd0();
    char m_0[8];
};
struct X0804ddd0 {
    char m_x[484];
};
struct Y0804ddd0 {
    int m_0;
    void *m_4;
    int m_8;
    A0804ddd0 *m_12;
};
class B0804ddd0 : public X0804ddd0, public Y0804ddd0 {
public:
    B0804ddd0(A0804ddd0 *a);
    char m_r[648 - 484 - 16];
};
extern char fn0804ddd0[] __asm__("FUN_0804ddb4");
Y0804ddd0 *f0804ddd0() __asm__("FUN_0804ddd0");
Y0804ddd0 *f0804ddd0()
{
    A0804ddd0 *a = new A0804ddd0;
    Y0804ddd0 *b = new B0804ddd0(a);
    b->m_12 = a;
    b->m_4 = fn0804ddd0;
    return b;
}

class A0804e700 {
public:
    A0804e700();
    char m_0[4];
};
struct X0804e700 {
    char m_x[892];
};
struct Y0804e700 {
    int m_0;
    void *m_4;
    int m_8;
    A0804e700 *m_12;
};
class B0804e700 : public X0804e700, public Y0804e700 {
public:
    B0804e700(A0804e700 *a);
    char m_r[6088 - 892 - 16];
};
extern char fn0804e700[] __asm__("FUN_0804e6e4");
Y0804e700 *f0804e700() __asm__("FUN_0804e700");
Y0804e700 *f0804e700()
{
    A0804e700 *a = new A0804e700;
    Y0804e700 *b = new B0804e700(a);
    b->m_12 = a;
    b->m_4 = fn0804e700;
    return b;
}

class A0804edfc {
public:
    A0804edfc();
    char m_0[24];
};
struct X0804edfc {
    char m_x[616];
};
struct Y0804edfc {
    int m_0;
    void *m_4;
    int m_8;
    A0804edfc *m_12;
};
class B0804edfc : public X0804edfc, public Y0804edfc {
public:
    B0804edfc(A0804edfc *a);
    char m_r[996 - 616 - 16];
};
extern char fn0804edfc[] __asm__("FUN_0804ede0");
Y0804edfc *f0804edfc() __asm__("FUN_0804edfc");
Y0804edfc *f0804edfc()
{
    A0804edfc *a = new A0804edfc;
    Y0804edfc *b = new B0804edfc(a);
    b->m_12 = a;
    b->m_4 = fn0804edfc;
    return b;
}

class A0804ee74 {
public:
    A0804ee74();
    char m_0[88];
};
struct X0804ee74 {
    char m_x[188];
};
struct Y0804ee74 {
    int m_0;
    void *m_4;
    int m_8;
    A0804ee74 *m_12;
};
class B0804ee74 : public X0804ee74, public Y0804ee74 {
public:
    B0804ee74(A0804ee74 *a);
    char m_r[13124 - 188 - 16];
};
extern char fn0804ee74[] __asm__("FUN_0804ee58");
Y0804ee74 *f0804ee74() __asm__("FUN_0804ee74");
Y0804ee74 *f0804ee74()
{
    A0804ee74 *a = new A0804ee74;
    Y0804ee74 *b = new B0804ee74(a);
    b->m_12 = a;
    b->m_4 = fn0804ee74;
    return b;
}

class A0804efb8 {
public:
    A0804efb8();
    char m_0[24];
};
struct X0804efb8 {
    char m_x[188];
};
struct Y0804efb8 {
    int m_0;
    void *m_4;
    int m_8;
    A0804efb8 *m_12;
};
class B0804efb8 : public X0804efb8, public Y0804efb8 {
public:
    B0804efb8(A0804efb8 *a);
    char m_r[220 - 188 - 16];
};
extern char fn0804efb8[] __asm__("FUN_0804ef9c");
Y0804efb8 *f0804efb8() __asm__("FUN_0804efb8");
Y0804efb8 *f0804efb8()
{
    A0804efb8 *a = new A0804efb8;
    Y0804efb8 *b = new B0804efb8(a);
    b->m_12 = a;
    b->m_4 = fn0804efb8;
    return b;
}

class A0804f0bc {
public:
    A0804f0bc();
    char m_0[4];
};
struct X0804f0bc {
    char m_x[196];
};
struct Y0804f0bc {
    int m_0;
    void *m_4;
    int m_8;
    A0804f0bc *m_12;
};
class B0804f0bc : public X0804f0bc, public Y0804f0bc {
public:
    B0804f0bc(A0804f0bc *a);
    char m_r[424 - 196 - 16];
};
extern char fn0804f0bc[] __asm__("FUN_0804f064");
Y0804f0bc *f0804f0bc() __asm__("FUN_0804f0bc");
Y0804f0bc *f0804f0bc()
{
    A0804f0bc *a = new A0804f0bc;
    Y0804f0bc *b = new B0804f0bc(a);
    b->m_12 = a;
    b->m_4 = fn0804f0bc;
    return b;
}
