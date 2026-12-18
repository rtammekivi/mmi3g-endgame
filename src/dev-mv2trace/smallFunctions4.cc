/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN9Y08049668C1Ev=0x0804ad94 _Znwj=0x0804584c */

extern char empty0804b360[] __asm__("d_080505cc");

struct S0804b360 {
    char *p;
    S0804b360() : p(empty0804b360) {}
};

extern S0804b360 obj0804b360 __asm__("d_0805193c");
void dtor0804b360(void *p) __asm__("FUN_0804b004");
void init0804b360(int init, int prio) __asm__("FUN_0804b360");

void *operator new(unsigned int, void *p) throw();
inline void *operator new(unsigned int, void *p) throw()
{
    return p;
}

void init0804b360(int init, int prio)
{
    if ((prio == 0xffff) & (init == 1))
        new (&obj0804b360) S0804b360;
    if ((prio == 0xffff) & (init == 0))
        dtor0804b360(&obj0804b360);
}

void global0804b360() __asm__("FUN_0804b3ac");

void global0804b360()
{
    init0804b360(1, 0xffff);
}

extern unsigned int crcTable[256] __asm__("d_08050094");
unsigned int crc32(const char *p, unsigned int n) __asm__("FUN_08045a74");

unsigned int crc32(const char *p, unsigned int n)
{
    unsigned int c = ~0u;
    if (p) {
        if (n) {
            do {
                c = crcTable[(*p++ ^ c) & 0xff] ^ (c >> 8);
            } while (--n);
        }
    }
    return ~c;
}

struct I0804c12c {
    virtual void f0();
    virtual void f1();
    virtual int f2();
};

struct H0804c12c {
    char m0[28];
    I0804c12c *m28;
    int ready() __asm__("FUN_0804c12c");
};

int H0804c12c::ready()
{
    int r = 0;
    if (m28 && m28->f2())
        r = 1;
    return r;
}

void *operator new(unsigned int n) throw();

struct Y08049668 {
    char m[16];
    Y08049668();
};

struct X08049668 {
    Y08049668 *m4;
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual int f4();
    int ensure() __asm__("FUN_08049668");
};

int X08049668::ensure()
{
    if (f4() == 0)
        m4 = new Y08049668;
    return f4();
}
