/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZdlPv=0x0807e414 */
#define CHBSTRING_IMPL
#include "CHBTrace.h"
#include "CHBString.h"

struct S8439c94 {
    short a;
    short b;
    S8439c94 &operator=(const S8439c94 &o) __asm__("FUN_08439c94");
};

S8439c94 &S8439c94::operator=(const S8439c94 &o)
{
    if (this != &o) {
        a = o.a;
        b = o.b;
    }
    return *this;
}

class CObj86027f4 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int v4(const CHBString &s);
};

int f0804b874(const void *p, const char *k, const char **out) __asm__("FUN_0804b874");
extern const char s_095a0144[] __asm__("s_095a0144");
extern const char s_095a017c[] __asm__("s_095a017c");
extern const char s_095a0184[] __asm__("s_095a0184");
extern const char s_095a01c8[] __asm__("s_095a01c8");

static inline int isNull2(const void *a, const void *b) { return a == 0 || b == 0; }

int f086027f4(void *self, const void *p, CObj86027f4 *obj) __asm__("FUN_086027f4");
int f086027f4(void *self, const void *p, CObj86027f4 *obj)
{
    register const char *z __asm__("r0") = 0;
    const char *val = z;
    CHBTrace trace((const CHBTraceInfo *)0x09ce2efc);
    if (isNull2(p, obj)) {
        trace.error(s_095a0144);
        return 0;
    }
    if (f0804b874(p, s_095a017c, &val) != 0)
        trace.error(s_095a0184);
    else if (!obj->v4(CHBString(val)))
        trace.error(s_095a01c8);
    return 1;
}

struct Rect0842f0b0 {
    short x;
    short y;
    short w;
    short h;
    void reset() __asm__("FUN_0842f0b0");
};

void Rect0842f0b0::reset()
{
    short z = 0;
    y = z;
    x = z;
    w = 720;
    h = 576;
}

struct Color0843d36e {
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char a;
    void set(unsigned char rr, unsigned char gg, unsigned char bb, unsigned char aa) __asm__("FUN_0843d36e");
};

void Color0843d36e::set(unsigned char rr, unsigned char gg, unsigned char bb, unsigned char aa)
{
    r = rr;
    g = gg;
    b = bb;
    a = aa;
}

struct Pair0845bf6c {
    int a;
    int b;
};

struct Data0845bf6c {
    char pad[28];
    Pair0845bf6c p;
    inline void set(const Pair0845bf6c &v) { p = v; }
};

struct Msg0845bf6c {
    char pad[56];
    Data0845bf6c d;
};

struct C0845bf6c {
    Msg0845bf6c *alloc(int) __asm__("FUN_0845be3c");
    void send(Msg0845bf6c *) __asm__("FUN_08093164");
    void f(const Pair0845bf6c &v) __asm__("FUN_0845bf6c");
};

void C0845bf6c::f(const Pair0845bf6c &v)
{
    Msg0845bf6c *m = alloc(0);
    m->d.set(v);
    send(m);
}

struct Sub086992d8 {
    int check() __asm__("FUN_0875deb8");
};

struct Inner086992d8 {
    char pad[0x438];
    Sub086992d8 s;
};

struct C086992d8 {
    char pad[92];
    Inner086992d8 *p;
    int f() __asm__("FUN_086992d8");
};

int C086992d8::f()
{
    int r;
    if (p->s.check() != 0)
        r = 1;
    else
        r = 0;
    return r;
}

extern const CHBTraceInfo ti0842bcf0 __asm__("d_09cdbecc");
struct Elem0842bcf0 {
    void dtor() __asm__("FUN_0843528c");
};
struct List0842bcf0 {
    int m_cnt;
    inline int count() const { return m_cnt; }
    Elem0842bcf0 **at(int i) __asm__("FUN_0805f3e4");
    void clear(int a, const int &b) __asm__("FUN_080774b0");
};
struct C0842bcf0 {
    char pad[68];
    List0842bcf0 m_list;
    void f() __asm__("FUN_0842bcf0");
};

void C0842bcf0::f()
{
    CHBTrace trace(&ti0842bcf0);
    for (unsigned char i = 0; i < m_list.count(); i++) {
        Elem0842bcf0 *e = *m_list.at(i);
        if (e) {
            e->dtor();
            ::operator delete(e);
        }
    }
    m_list.clear(0, 0);
}

extern const CHBTraceInfo ti084353fc __asm__("d_09cdbf9c");
extern const char msg084353fc[] __asm__("d_09516f60");
static inline int eqU8(unsigned char a, unsigned char b) { return (int)a == (int)b; }
struct List084353fc {
    int m_cnt;
    inline int count() const { return m_cnt; }
    unsigned char *at(int i) __asm__("FUN_08085ef4");
    void append(const unsigned char &v) __asm__("FUN_08066ae0");
};
struct C084353fc {
    char pad[28];
    List084353fc m_list;
    void f(unsigned char v) __asm__("FUN_084353fc");
};

void C084353fc::f(unsigned char v)
{
    CHBTrace trace(&ti084353fc);
    trace.info(msg084353fc, v);
    bool found = false;
    int i = 0;
    while (i < m_list.count() && !found) {
        if (eqU8(*m_list.at(i), v))
            found = true;
        i++;
    }
    if (!found)
        m_list.append(v);
}

struct Pair08437fb8 {
    unsigned short a;
    unsigned short b;
};
struct List08437fb8 {
    int m_cnt;
    inline int count() const { return m_cnt; }
    Pair08437fb8 *at(int i) __asm__("FUN_08437f84");
};
struct C08437fb8 {
    char pad[0x144];
    List08437fb8 m_list;
    int f(int b, int a) __asm__("FUN_08437fb8");
};

int C08437fb8::f(int b, int a)
{
    int found = 0;
    for (int i = 0; i < m_list.count(); i++) {
        if (b == m_list.at(i)->b && a == m_list.at(i)->a) {
            found = 1;
            break;
        }
    }
    return found;
}
