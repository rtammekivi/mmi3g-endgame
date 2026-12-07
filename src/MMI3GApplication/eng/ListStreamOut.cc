/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
struct Strm;
struct E0852d4f0 { int m[10]; };
struct L0852d4f0 { int m_count; int m_capacity; E0852d4f0 *m_data; E0852d4f0 m_default; };
Strm *wint0852d4f0(Strm *s, const int &v) __asm__("FUN_0806232e");
void wel0852d4f0(Strm *s, const E0852d4f0 &e) __asm__("FUN_08539c34");
Strm *f0852d4f0(L0852d4f0 *l, Strm *s) __asm__("FUN_0852d4f0");
Strm *f0852d4f0(L0852d4f0 *l, Strm *s)
{
    int n = l->m_count;
    wel0852d4f0(wint0852d4f0(s, n), l->m_default);
    for (int i = 0; i < l->m_count; i++)
        wel0852d4f0(s, l->m_data[i]);
    return s;
}

struct E0852d558 { int m[14]; };
struct L0852d558 { int m_count; int m_capacity; E0852d558 *m_data; E0852d558 m_default; };
Strm *wint0852d558(Strm *s, const int &v) __asm__("FUN_0806232e");
void wel0852d558(Strm *s, const E0852d558 &e) __asm__("FUN_0853a2ec");
Strm *f0852d558(L0852d558 *l, Strm *s) __asm__("FUN_0852d558");
Strm *f0852d558(L0852d558 *l, Strm *s)
{
    int n = l->m_count;
    wel0852d558(wint0852d558(s, n), l->m_default);
    for (int i = 0; i < l->m_count; i++)
        wel0852d558(s, l->m_data[i]);
    return s;
}

struct E089bed2c { int m[2]; };
struct L089bed2c { int m_count; int m_capacity; E089bed2c *m_data; E089bed2c m_default; };
Strm *wint089bed2c(Strm *s, const int &v) __asm__("FUN_0806232e");
void wel089bed2c(Strm *s, const E089bed2c &e) __asm__("FUN_089c1980");
Strm *f089bed2c(L089bed2c *l, Strm *s) __asm__("FUN_089bed2c");
Strm *f089bed2c(L089bed2c *l, Strm *s)
{
    int n = l->m_count;
    wel089bed2c(wint089bed2c(s, n), l->m_default);
    for (int i = 0; i < l->m_count; i++)
        wel089bed2c(s, l->m_data[i]);
    return s;
}

struct E089bed94 { int m[15]; };
struct L089bed94 { int m_count; int m_capacity; E089bed94 *m_data; E089bed94 m_default; };
Strm *wint089bed94(Strm *s, const int &v) __asm__("FUN_0806232e");
void wel089bed94(Strm *s, const E089bed94 &e) __asm__("FUN_089c1d9c");
Strm *f089bed94(L089bed94 *l, Strm *s) __asm__("FUN_089bed94");
Strm *f089bed94(L089bed94 *l, Strm *s)
{
    int n = l->m_count;
    wel089bed94(wint089bed94(s, n), l->m_default);
    for (int i = 0; i < l->m_count; i++)
        wel089bed94(s, l->m_data[i]);
    return s;
}
