/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN7S085d50eC1Ev=0x08f6fb84 _ZN7S085d50eD1Ev=0x08f6fbb8 */
#include "CHBString.h"
#include "CHBTrace.h"

typedef void (*Fn)(void *, void *);

extern const CHBTraceInfo t085d50e0 __asm__("d_09ce1c60");
extern const char m085d50e0[] __asm__("s_0958df68");
extern const char e085d50e0a[] __asm__("s_0958df84");
extern const char e085d50e0b[] __asm__("s_0958d9ec");
extern const char e085d50e0c[] __asm__("s_0958df88");
extern const char e085d50e0d[] __asm__("s_0958df8c");

struct E085d50e0 {
    int m_0;
    int m_4;
    int m_8;
    CHBString m_c;
    int m_10;
};

struct L085d50e0 {
    int m_count;
    int m_capacity;
    E085d50e0 *m_data;
    E085d50e0 m_default;
    E085d50e0 &operator[](int i) __asm__("FUN_085d4a44");
};

int eq085d50e0(const CHBString &a, const CHBString &b) __asm__("FUN_0806d7e8");

struct S085d50e {
    S085d50e();
    ~S085d50e();
    virtual void v0();
    CHBString s4;
    CHBString s8;
    CHBString s12;
    CHBString s16;
    CHBString s20;
    int m24;
    CHBString s28;
    CHBString s32;
    CHBString s36;
    int m40;
};

static inline CHBString name(char *self, int idx)
{
    if (!idx || !(*(L085d50e0 *)(self + 56)).m_count)
        return CHBString(e085d50e0a);
    return CHBString((*(L085d50e0 *)(self + 56))[idx - 1].m_c);
}

void f085d50e0(char *self) __asm__("FUN_085d50e0");

void f085d50e0(char *self)
{
    CHBTrace trace(&t085d50e0);
    trace.info(m085d50e0);
    S085d50e s;
    int idx = (unsigned char)self[88];
    s.s4 = name(self, idx);
    CHBString &key = *(CHBString *)(self + 0x120);
    if (eq085d50e0(CHBString(e085d50e0b), key) || eq085d50e0(CHBString(e085d50e0c), key))
        s.m40 = 2;
    else
        s.m40 = eq085d50e0(CHBString(e085d50e0d), *(CHBString *)(self + 0x120));
    s.m24 = (*(L085d50e0 *)(self + 56)).m_count;
    s.s12 = *(CHBString *)(self + 0x120);
    s.s16 = CHBString(e085d50e0a);
    s.s20 = CHBString(e085d50e0a);
    s.s28 = CHBString(e085d50e0a);
    s.s32 = CHBString(e085d50e0a);
    s.s36 = CHBString(e085d50e0a);
    s.s8 = CHBString(e085d50e0a);
    void *o = *(void **)(self + 4);
    (*(Fn *)(*(int *)o + 80))(o, &s);
}
