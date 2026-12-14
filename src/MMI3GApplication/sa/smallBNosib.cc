/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-optimize-sibling-calls */
extern char vtA09059dbc[] __asm__("d_099868c8");
extern char vtB09059dbc[] __asm__("d_0998694c");
void dq09059dbc(char *) __asm__("FUN_09058128");
void dp09059dbc(char *) __asm__("FUN_09066958");
void db09059dbc(char *) __asm__("FUN_086fdc78");
void del09059dbc(void *) __asm__("FUN_0807e414");
void f09059dbc(char *self) __asm__("FUN_09059dbc");
void f09059dbc(char *self)
{
    char *vt = vtA09059dbc;
    *(char **)self = vt;
    *(char **)(self + 4) = vt + 92;
    char *p = self + 0x94;
    *(char **)p = vt + 112;
    char *q = self + 0xa4;
    *(char **)q = vtB09059dbc;
    dq09059dbc(q);
    dp09059dbc(p);
    db09059dbc(self);
}

void a0905bfd4(char *, const char *) __asm__("FUN_0905bf74");
void b0905bfd4(char *, const char *) __asm__("FUN_0905bf94");
void c0905bfd4(char *, const char *) __asm__("FUN_0905bfb4");
struct S0905bfd4 {
    struct P { int a, b; } m_0;
    int m_8;
    char m_12[24];
    char m_36[24];
    char m_60[24];
};
void f0905bfd4(S0905bfd4 *self, const S0905bfd4 *o) __asm__("FUN_0905bfd4");
void f0905bfd4(S0905bfd4 *self, const S0905bfd4 *o)
{
    self->m_0 = o->m_0;
    self->m_8 = o->m_8;
    a0905bfd4(self->m_12, o->m_12);
    b0905bfd4(self->m_36, o->m_36);
    c0905bfd4(self->m_60, o->m_60);
}
