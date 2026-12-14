/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-optimize-sibling-calls */
struct CHBString {
    CHBString &operator=(const CHBString &o) __asm__("FUN_080641d0");
    int m_0;
};

void ctor0905f6dc(char *) __asm__("FUN_0905e100");
int assign0905f6dc(char *, const char *) __asm__("FUN_0905e11a");
struct S0905f6dc {
    int m_0;
    char m_4[4];
};
void f0905f6dc(S0905f6dc *self, const S0905f6dc *o) __asm__("FUN_0905f6dc");
void f0905f6dc(S0905f6dc *self, const S0905f6dc *o)
{
    ctor0905f6dc(self->m_4);
    self->m_0 = o->m_0;
    assign0905f6dc(self->m_4, o->m_4);
}

struct S0914b260 {
    S0914b260 &operator=(const S0914b260 &o) __asm__("FUN_0914b260");
    int m_0, m_4, m_8, m_12, m_16;
    CHBString m_20;
};
int assign0914b260(CHBString *, const CHBString *) __asm__("FUN_0914b1ce");
S0914b260 &S0914b260::operator=(const S0914b260 &o)
{
    if (&o != this) {
        m_0 = o.m_0;
        m_4 = o.m_4;
        m_8 = o.m_8;
        m_12 = o.m_12;
        m_16 = o.m_16;
        assign0914b260(&m_20, &o.m_20);
    }
    return *this;
}
