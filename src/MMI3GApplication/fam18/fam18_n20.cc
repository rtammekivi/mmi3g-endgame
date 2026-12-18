/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fcheck-new */
/* asmtree-syms: _ZN9A0804db28C1Ev=0x089b75e0 _ZN9B0804db28C1EP9A0804db28=0x089b8f7c _Znwj=0x0807e738 _ZN9A0804db94C1Ev=0x089b75b4 _ZN9B0804db94C1EP9A0804db94=0x089b8f7c _Znwj=0x0807e738 _ZN9A0804dc7cC1Ev=0x086ef550 _ZN9B0804dc7cC1EP9A0804dc7c=0x08424dc8 _Znwj=0x0807e738 _ZN9A0804dcf0C1Ev=0x08426d88 _ZN9B0804dcf0C1EP9A0804dcf0=0x08427418 _Znwj=0x0807e738 _ZN9A0804e024C1Ev=0x0804d45a _ZN9B0804e024C1EP9A0804e024=0x085ec0fc _Znwj=0x0807e738 _ZN9A0804e3b0C1Ev=0x0804e38c _ZN9B0804e3b0C1EP9A0804e3b0=0x08133308 _Znwj=0x0807e738 _ZN9A0804e440C1Ev=0x0804e41c _ZN9B0804e440C1EP9A0804e440=0x08156d2c _Znwj=0x0807e738 _ZN9A0804e4d0C1Ev=0x0804e4ac _ZN9B0804e4d0C1EP9A0804e4d0=0x08156d2c _Znwj=0x0807e738 _ZN9A0804e560C1Ev=0x0804e53c _ZN9B0804e560C1EP9A0804e560=0x08156d2c _Znwj=0x0807e738 _ZN9A0804e5f0C1Ev=0x0804e5cc _ZN9B0804e5f0C1EP9A0804e5f0=0x08156d2c _Znwj=0x0807e738 _ZN9A0804f244C1Ev=0x085d1c10 _ZN9B0804f244C1EP9A0804f244=0x085d1a3c _Znwj=0x0807e738 _ZN9A0804f2b8C1Ev=0x085dcb84 _ZN9B0804f2b8C1EP9A0804f2b8=0x083d0d34 _Znwj=0x0807e738 _ZN9A0804fc48C1Ev=0x086f0250 _ZN9B0804fc48C1EP9A0804fc48=0x08543e14 _Znwj=0x0807e738 _ZN9A0804fdd4C1Ev=0x085f1160 _ZN9B0804fdd4C1EP9A0804fdd4=0x084393e0 _Znwj=0x0807e738 _ZN9A0804feb0C1Ev=0x086f12fc _ZN9B0804feb0C1EP9A0804feb0=0x08492c30 _Znwj=0x0807e738 _ZN9A0804ff24C1Ev=0x086f1264 _ZN9B0804ff24C1EP9A0804ff24=0x08492c30 _Znwj=0x0807e738 _ZN9A0804ff98C1Ev=0x086f11cc _ZN9B0804ff98C1EP9A0804ff98=0x08492c30 _Znwj=0x0807e738 _ZN9A08050110C1Ev=0x0873c2a8 _ZN9B08050110C1EP9A08050110=0x0873aec0 _Znwj=0x0807e738 _ZN9A08050184C1Ev=0x085fd2f8 _ZN9B08050184C1EP9A08050184=0x083d3f00 _Znwj=0x0807e738 _ZN9A08050694C1Ev=0x08513ab4 _ZN9B08050694C1EP9A08050694=0x08515608 _Znwj=0x0807e738 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

class A0804db28 {
public:
    A0804db28();
    char m_0[20];
};
class B0804db28 {
public:
    B0804db28(A0804db28 *a);
    int m_0;
    void *m_4;
    int m_8;
    A0804db28 *m_12;
    char m_16[404 - 16];
};
extern char fn0804db28[] __asm__("FUN_0804db14");
B0804db28 *f0804db28() __asm__("FUN_0804db28");
B0804db28 *f0804db28()
{
    A0804db28 *a = new A0804db28;
    B0804db28 *b = new B0804db28(a);
    b->m_12 = a;
    b->m_4 = fn0804db28;
    return b;
}

class A0804db94 {
public:
    A0804db94();
    char m_0[20];
};
class B0804db94 {
public:
    B0804db94(A0804db94 *a);
    int m_0;
    void *m_4;
    int m_8;
    A0804db94 *m_12;
    char m_16[404 - 16];
};
extern char fn0804db94[] __asm__("FUN_0804db80");
B0804db94 *f0804db94() __asm__("FUN_0804db94");
B0804db94 *f0804db94()
{
    A0804db94 *a = new A0804db94;
    B0804db94 *b = new B0804db94(a);
    b->m_12 = a;
    b->m_4 = fn0804db94;
    return b;
}

class A0804dc7c {
public:
    A0804dc7c();
    char m_0[8];
};
class B0804dc7c {
public:
    B0804dc7c(A0804dc7c *a);
    int m_0;
    void *m_4;
    int m_8;
    A0804dc7c *m_12;
    char m_16[712 - 16];
};
extern char fn0804dc7c[] __asm__("FUN_0804dc60");
B0804dc7c *f0804dc7c() __asm__("FUN_0804dc7c");
B0804dc7c *f0804dc7c()
{
    A0804dc7c *a = new A0804dc7c;
    B0804dc7c *b = new B0804dc7c(a);
    b->m_12 = a;
    b->m_4 = fn0804dc7c;
    return b;
}

class A0804dcf0 {
public:
    A0804dcf0();
    char m_0[4];
};
class B0804dcf0 {
public:
    B0804dcf0(A0804dcf0 *a);
    int m_0;
    void *m_4;
    int m_8;
    A0804dcf0 *m_12;
    char m_16[1072 - 16];
};
extern char fn0804dcf0[] __asm__("FUN_0804dcd4");
B0804dcf0 *f0804dcf0() __asm__("FUN_0804dcf0");
B0804dcf0 *f0804dcf0()
{
    A0804dcf0 *a = new A0804dcf0;
    B0804dcf0 *b = new B0804dcf0(a);
    b->m_12 = a;
    b->m_4 = fn0804dcf0;
    return b;
}

class A0804e024 {
public:
    A0804e024();
    char m_0[1];
};
class B0804e024 {
public:
    B0804e024(A0804e024 *a);
    int m_0;
    void *m_4;
    int m_8;
    A0804e024 *m_12;
    char m_16[704 - 16];
};
extern char fn0804e024[] __asm__("FUN_0804dff0");
B0804e024 *f0804e024() __asm__("FUN_0804e024");
B0804e024 *f0804e024()
{
    A0804e024 *a = new A0804e024;
    B0804e024 *b = new B0804e024(a);
    b->m_12 = a;
    b->m_4 = fn0804e024;
    return b;
}

class A0804e3b0 {
public:
    A0804e3b0();
    char m_0[4];
};
class B0804e3b0 {
public:
    B0804e3b0(A0804e3b0 *a);
    int m_0;
    void *m_4;
    int m_8;
    A0804e3b0 *m_12;
    char m_16[4828 - 16];
};
extern char fn0804e3b0[] __asm__("FUN_0804e360");
B0804e3b0 *f0804e3b0() __asm__("FUN_0804e3b0");
B0804e3b0 *f0804e3b0()
{
    A0804e3b0 *a = new A0804e3b0;
    B0804e3b0 *b = new B0804e3b0(a);
    b->m_12 = a;
    b->m_4 = fn0804e3b0;
    return b;
}

class A0804e440 {
public:
    A0804e440();
    char m_0[4];
};
class B0804e440 {
public:
    B0804e440(A0804e440 *a);
    int m_0;
    void *m_4;
    int m_8;
    A0804e440 *m_12;
    char m_16[1152 - 16];
};
extern char fn0804e440[] __asm__("FUN_0804e408");
B0804e440 *f0804e440() __asm__("FUN_0804e440");
B0804e440 *f0804e440()
{
    A0804e440 *a = new A0804e440;
    B0804e440 *b = new B0804e440(a);
    b->m_12 = a;
    b->m_4 = fn0804e440;
    return b;
}

class A0804e4d0 {
public:
    A0804e4d0();
    char m_0[4];
};
class B0804e4d0 {
public:
    B0804e4d0(A0804e4d0 *a);
    int m_0;
    void *m_4;
    int m_8;
    A0804e4d0 *m_12;
    char m_16[1152 - 16];
};
extern char fn0804e4d0[] __asm__("FUN_0804e498");
B0804e4d0 *f0804e4d0() __asm__("FUN_0804e4d0");
B0804e4d0 *f0804e4d0()
{
    A0804e4d0 *a = new A0804e4d0;
    B0804e4d0 *b = new B0804e4d0(a);
    b->m_12 = a;
    b->m_4 = fn0804e4d0;
    return b;
}

class A0804e560 {
public:
    A0804e560();
    char m_0[4];
};
class B0804e560 {
public:
    B0804e560(A0804e560 *a);
    int m_0;
    void *m_4;
    int m_8;
    A0804e560 *m_12;
    char m_16[1152 - 16];
};
extern char fn0804e560[] __asm__("FUN_0804e528");
B0804e560 *f0804e560() __asm__("FUN_0804e560");
B0804e560 *f0804e560()
{
    A0804e560 *a = new A0804e560;
    B0804e560 *b = new B0804e560(a);
    b->m_12 = a;
    b->m_4 = fn0804e560;
    return b;
}

class A0804e5f0 {
public:
    A0804e5f0();
    char m_0[4];
};
class B0804e5f0 {
public:
    B0804e5f0(A0804e5f0 *a);
    int m_0;
    void *m_4;
    int m_8;
    A0804e5f0 *m_12;
    char m_16[1152 - 16];
};
extern char fn0804e5f0[] __asm__("FUN_0804e5b8");
B0804e5f0 *f0804e5f0() __asm__("FUN_0804e5f0");
B0804e5f0 *f0804e5f0()
{
    A0804e5f0 *a = new A0804e5f0;
    B0804e5f0 *b = new B0804e5f0(a);
    b->m_12 = a;
    b->m_4 = fn0804e5f0;
    return b;
}

class A0804f244 {
public:
    A0804f244();
    char m_0[4];
};
class B0804f244 {
public:
    B0804f244(A0804f244 *a);
    int m_0;
    void *m_4;
    int m_8;
    A0804f244 *m_12;
    char m_16[456 - 16];
};
extern char fn0804f244[] __asm__("FUN_0804f228");
B0804f244 *f0804f244() __asm__("FUN_0804f244");
B0804f244 *f0804f244()
{
    A0804f244 *a = new A0804f244;
    B0804f244 *b = new B0804f244(a);
    b->m_12 = a;
    b->m_4 = fn0804f244;
    return b;
}

class A0804f2b8 {
public:
    A0804f2b8();
    char m_0[36];
};
class B0804f2b8 {
public:
    B0804f2b8(A0804f2b8 *a);
    int m_0;
    void *m_4;
    int m_8;
    A0804f2b8 *m_12;
    char m_16[312 - 16];
};
extern char fn0804f2b8[] __asm__("FUN_0804f29c");
B0804f2b8 *f0804f2b8() __asm__("FUN_0804f2b8");
B0804f2b8 *f0804f2b8()
{
    A0804f2b8 *a = new A0804f2b8;
    B0804f2b8 *b = new B0804f2b8(a);
    b->m_12 = a;
    b->m_4 = fn0804f2b8;
    return b;
}

class A0804fc48 {
public:
    A0804fc48();
    char m_0[124];
};
class B0804fc48 {
public:
    B0804fc48(A0804fc48 *a);
    int m_0;
    void *m_4;
    int m_8;
    A0804fc48 *m_12;
    char m_16[456 - 16];
};
extern char fn0804fc48[] __asm__("FUN_0804fc2c");
B0804fc48 *f0804fc48() __asm__("FUN_0804fc48");
B0804fc48 *f0804fc48()
{
    A0804fc48 *a = new A0804fc48;
    B0804fc48 *b = new B0804fc48(a);
    b->m_12 = a;
    b->m_4 = fn0804fc48;
    return b;
}

class A0804fdd4 {
public:
    A0804fdd4();
    char m_0[4];
};
class B0804fdd4 {
public:
    B0804fdd4(A0804fdd4 *a);
    int m_0;
    void *m_4;
    int m_8;
    A0804fdd4 *m_12;
    char m_16[924 - 16];
};
extern char fn0804fdd4[] __asm__("FUN_0804fdb8");
B0804fdd4 *f0804fdd4() __asm__("FUN_0804fdd4");
B0804fdd4 *f0804fdd4()
{
    A0804fdd4 *a = new A0804fdd4;
    B0804fdd4 *b = new B0804fdd4(a);
    b->m_12 = a;
    b->m_4 = fn0804fdd4;
    return b;
}

class A0804feb0 {
public:
    A0804feb0();
    char m_0[4];
};
class B0804feb0 {
public:
    B0804feb0(A0804feb0 *a);
    int m_0;
    void *m_4;
    int m_8;
    A0804feb0 *m_12;
    char m_16[292 - 16];
};
extern char fn0804feb0[] __asm__("FUN_0804fe94");
B0804feb0 *f0804feb0() __asm__("FUN_0804feb0");
B0804feb0 *f0804feb0()
{
    A0804feb0 *a = new A0804feb0;
    B0804feb0 *b = new B0804feb0(a);
    b->m_12 = a;
    b->m_4 = fn0804feb0;
    return b;
}

class A0804ff24 {
public:
    A0804ff24();
    char m_0[4];
};
class B0804ff24 {
public:
    B0804ff24(A0804ff24 *a);
    int m_0;
    void *m_4;
    int m_8;
    A0804ff24 *m_12;
    char m_16[292 - 16];
};
extern char fn0804ff24[] __asm__("FUN_0804ff08");
B0804ff24 *f0804ff24() __asm__("FUN_0804ff24");
B0804ff24 *f0804ff24()
{
    A0804ff24 *a = new A0804ff24;
    B0804ff24 *b = new B0804ff24(a);
    b->m_12 = a;
    b->m_4 = fn0804ff24;
    return b;
}

class A0804ff98 {
public:
    A0804ff98();
    char m_0[4];
};
class B0804ff98 {
public:
    B0804ff98(A0804ff98 *a);
    int m_0;
    void *m_4;
    int m_8;
    A0804ff98 *m_12;
    char m_16[292 - 16];
};
extern char fn0804ff98[] __asm__("FUN_0804ff7c");
B0804ff98 *f0804ff98() __asm__("FUN_0804ff98");
B0804ff98 *f0804ff98()
{
    A0804ff98 *a = new A0804ff98;
    B0804ff98 *b = new B0804ff98(a);
    b->m_12 = a;
    b->m_4 = fn0804ff98;
    return b;
}

class A08050110 {
public:
    A08050110();
    char m_0[96];
};
class B08050110 {
public:
    B08050110(A08050110 *a);
    int m_0;
    void *m_4;
    int m_8;
    A08050110 *m_12;
    char m_16[848 - 16];
};
extern char fn08050110[] __asm__("FUN_080500f4");
B08050110 *f08050110() __asm__("FUN_08050110");
B08050110 *f08050110()
{
    A08050110 *a = new A08050110;
    B08050110 *b = new B08050110(a);
    b->m_12 = a;
    b->m_4 = fn08050110;
    return b;
}

class A08050184 {
public:
    A08050184();
    char m_0[100];
};
class B08050184 {
public:
    B08050184(A08050184 *a);
    int m_0;
    void *m_4;
    int m_8;
    A08050184 *m_12;
    char m_16[1712 - 16];
};
extern char fn08050184[] __asm__("FUN_08050168");
B08050184 *f08050184() __asm__("FUN_08050184");
B08050184 *f08050184()
{
    A08050184 *a = new A08050184;
    B08050184 *b = new B08050184(a);
    b->m_12 = a;
    b->m_4 = fn08050184;
    return b;
}

class A08050694 {
public:
    A08050694();
    char m_0[48];
};
class B08050694 {
public:
    B08050694(A08050694 *a);
    int m_0;
    void *m_4;
    int m_8;
    A08050694 *m_12;
    char m_16[416 - 16];
};
extern char fn08050694[] __asm__("FUN_08050678");
B08050694 *f08050694() __asm__("FUN_08050694");
B08050694 *f08050694()
{
    A08050694 *a = new A08050694;
    B08050694 *b = new B08050694(a);
    b->m_12 = a;
    b->m_4 = fn08050694;
    return b;
}
