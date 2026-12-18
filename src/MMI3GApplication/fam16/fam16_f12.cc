/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
struct Strm;
struct E087e29ac { int m[4]; };
struct L087e29ac { int m_count; int m_capacity; E087e29ac *m_data; E087e29ac m_default; };
Strm *rint087e29ac(Strm *s, int &v) __asm__("FUN_08062310");
void rel087e29ac(Strm *s, E087e29ac &e) __asm__("FUN_09073708");
void rsz087e29ac(L087e29ac *l, int n) __asm__("FUN_087e2820");
Strm *f087e29ac(L087e29ac *l, Strm *s) __asm__("FUN_087e29ac");
Strm *f087e29ac(L087e29ac *l, Strm *s)
{
    int n = 0;
    rel087e29ac(rint087e29ac(s, n), l->m_default);
    rsz087e29ac(l, n);
    for (int i = 0; i < n; i++)
        rel087e29ac(s, l->m_data[i]);
    l->m_count = n;
    return s;
}

struct E0895e8b4 { int m[5]; };
struct L0895e8b4 { int m_count; int m_capacity; E0895e8b4 *m_data; E0895e8b4 m_default; };
Strm *rint0895e8b4(Strm *s, int &v) __asm__("FUN_08062310");
void rel0895e8b4(Strm *s, E0895e8b4 &e) __asm__("FUN_08968c98");
void rsz0895e8b4(L0895e8b4 *l, int n) __asm__("FUN_0895e7e4");
Strm *f0895e8b4(L0895e8b4 *l, Strm *s) __asm__("FUN_0895e8b4");
Strm *f0895e8b4(L0895e8b4 *l, Strm *s)
{
    int n = 0;
    rel0895e8b4(rint0895e8b4(s, n), l->m_default);
    rsz0895e8b4(l, n);
    for (int i = 0; i < n; i++)
        rel0895e8b4(s, l->m_data[i]);
    l->m_count = n;
    return s;
}
