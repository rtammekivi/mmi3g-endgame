/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN9V0804bd04C1Eiii=0x0804bd04 _ZN9V0804bd04D1Ev=0x0804bd1e _ZN9V0804bd04aSERKS_=0x08043d1c _ZN9C0804637cC1Esiciss=0x0804637c */

extern char obj08046d9c[] __asm__("d_08051920");
void ctor08046d9c(void *p) __asm__("FUN_08046d08");
void dtor08046d9c(void *p) __asm__("FUN_08046d3c");
void init08046d9c(int init, int prio) __asm__("FUN_08046d9c");

void init08046d9c(int init, int prio)
{
    if ((prio == 0xffff) & (init == 1))
        ctor08046d9c(obj08046d9c);
    if ((prio == 0xffff) & (init == 0))
        dtor08046d9c(obj08046d9c);
}

extern char obj08047580[] __asm__("d_08051928");
void ctor08047580(void *p) __asm__("FUN_08047218");
void dtor08047580(void *p) __asm__("FUN_08047508");
void init08047580(int init, int prio) __asm__("FUN_08047580");

void init08047580(int init, int prio)
{
    if ((prio == 0xffff) & (init == 1))
        ctor08047580(obj08047580);
    if ((prio == 0xffff) & (init == 0))
        dtor08047580(obj08047580);
}

struct V0804bd04 {
    short major;
    short minor;
    short patch;
    V0804bd04(int a, int b, int c);
    ~V0804bd04();
    V0804bd04 &operator=(const V0804bd04 &o);
};

V0804bd04 &V0804bd04::operator=(const V0804bd04 &o)
{
    if (this != &o) {
        major = o.major;
        minor = o.minor;
        patch = o.patch;
    }
    return *this;
}

V0804bd04::V0804bd04(int a, int b, int c)
{
    major = a;
    minor = b;
    patch = c;
}

V0804bd04::~V0804bd04()
{
}

void ctor080477cc(void *p, int a, int b, int c) __asm__("_ZN9V0804bd04C1Eiii");
void dtor080477cc(void *p) __asm__("_ZN9V0804bd04D1Ev");
extern char obj080477cc[] __asm__("d_08051934");
void init080477cc(int init, int prio) __asm__("FUN_080477cc");

void init080477cc(int init, int prio)
{
    if ((prio == 0xffff) & (init == 1))
        ctor080477cc(obj080477cc, 1, 7, 1);
    if ((prio == 0xffff) & (init == 0))
        dtor080477cc(obj080477cc);
}

struct C0804637c {
    short m0;
    int m4;
    int m8;
    int m12;
    short m16;
    short m18;
    C0804637c(short a, int b, char c, int d, short e, short f);
};

C0804637c::C0804637c(short a, int b, char c, int d, short e, short f)
{
    m0 = a;
    m4 = b;
    m8 = (unsigned char)c;
    m12 = d;
    m16 = e;
    m18 = f;
}

extern char obj0804bd2c[] __asm__("d_08051a1c");

static inline void done0804bd2c()
{
}
void init0804bd2c(int init, int prio) __asm__("FUN_0804bd2c");

void init0804bd2c(int init, int prio)
{
    if ((prio == 0xffff) & (init == 1))
        ctor080477cc(obj0804bd2c, 0, 0, 0);
    if ((prio == 0xffff) & (init == 0))
        done0804bd2c();
}

void global0804bd2c() __asm__("FUN_0804bd64");

void global0804bd2c()
{
    init0804bd2c(1, 0xffff);
}
