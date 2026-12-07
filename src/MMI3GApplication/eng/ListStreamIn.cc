/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
struct Strm;
struct E0852d87c { int m[10]; };
struct L0852d87c { int m_count; int m_capacity; E0852d87c *m_data; E0852d87c m_default; };
Strm *rint0852d87c(Strm *s, int &v) __asm__("FUN_08062310");
void rel0852d87c(Strm *s, E0852d87c &e) __asm__("FUN_08539c8c");
void rsz0852d87c(L0852d87c *l, int n) __asm__("FUN_0852d7ac");
Strm *f0852d87c(L0852d87c *l, Strm *s) __asm__("FUN_0852d87c");
Strm *f0852d87c(L0852d87c *l, Strm *s)
{
    int n = 0;
    rel0852d87c(rint0852d87c(s, n), l->m_default);
    rsz0852d87c(l, n);
    for (int i = 0; i < n; i++)
        rel0852d87c(s, l->m_data[i]);
    l->m_count = n;
    return s;
}

struct E0852d9c0 { int m[14]; };
struct L0852d9c0 { int m_count; int m_capacity; E0852d9c0 *m_data; E0852d9c0 m_default; };
Strm *rint0852d9c0(Strm *s, int &v) __asm__("FUN_08062310");
void rel0852d9c0(Strm *s, E0852d9c0 &e) __asm__("FUN_0853a358");
void rsz0852d9c0(L0852d9c0 *l, int n) __asm__("FUN_0852d8f0");
Strm *f0852d9c0(L0852d9c0 *l, Strm *s) __asm__("FUN_0852d9c0");
Strm *f0852d9c0(L0852d9c0 *l, Strm *s)
{
    int n = 0;
    rel0852d9c0(rint0852d9c0(s, n), l->m_default);
    rsz0852d9c0(l, n);
    for (int i = 0; i < n; i++)
        rel0852d9c0(s, l->m_data[i]);
    l->m_count = n;
    return s;
}

struct E089beffc { int m[2]; };
struct L089beffc { int m_count; int m_capacity; E089beffc *m_data; E089beffc m_default; };
Strm *rint089beffc(Strm *s, int &v) __asm__("FUN_08062310");
void rel089beffc(Strm *s, E089beffc &e) __asm__("FUN_089c194c");
void rsz089beffc(L089beffc *l, int n) __asm__("FUN_089bef30");
Strm *f089beffc(L089beffc *l, Strm *s) __asm__("FUN_089beffc");
Strm *f089beffc(L089beffc *l, Strm *s)
{
    int n = 0;
    rel089beffc(rint089beffc(s, n), l->m_default);
    rsz089beffc(l, n);
    for (int i = 0; i < n; i++)
        rel089beffc(s, l->m_data[i]);
    l->m_count = n;
    return s;
}

struct E089bf140 { int m[15]; };
struct L089bf140 { int m_count; int m_capacity; E089bf140 *m_data; E089bf140 m_default; };
Strm *rint089bf140(Strm *s, int &v) __asm__("FUN_08062310");
void rel089bf140(Strm *s, E089bf140 &e) __asm__("FUN_089c1cbc");
void rsz089bf140(L089bf140 *l, int n) __asm__("FUN_089bf070");
Strm *f089bf140(L089bf140 *l, Strm *s) __asm__("FUN_089bf140");
Strm *f089bf140(L089bf140 *l, Strm *s)
{
    int n = 0;
    rel089bf140(rint089bf140(s, n), l->m_default);
    rsz089bf140(l, n);
    for (int i = 0; i < n; i++)
        rel089bf140(s, l->m_data[i]);
    l->m_count = n;
    return s;
}
