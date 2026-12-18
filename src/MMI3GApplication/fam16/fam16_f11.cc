/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
struct Strm;
struct E087e14bc { int m[4]; };
struct L087e14bc { int m_count; int m_capacity; E087e14bc *m_data; E087e14bc m_default; };
Strm *wint087e14bc(Strm *s, const int &v) __asm__("FUN_0806232e");
void wel087e14bc(Strm *s, const E087e14bc &e) __asm__("FUN_09073770");
Strm *f087e14bc(L087e14bc *l, Strm *s) __asm__("FUN_087e14bc");
Strm *f087e14bc(L087e14bc *l, Strm *s)
{
    int n = l->m_count;
    wel087e14bc(wint087e14bc(s, n), l->m_default);
    for (int i = 0; i < l->m_count; i++)
        wel087e14bc(s, l->m_data[i]);
    return s;
}

struct E0895e6ac { int m[5]; };
struct L0895e6ac { int m_count; int m_capacity; E0895e6ac *m_data; E0895e6ac m_default; };
Strm *wint0895e6ac(Strm *s, const int &v) __asm__("FUN_0806232e");
void wel0895e6ac(Strm *s, const E0895e6ac &e) __asm__("FUN_08968c3c");
Strm *f0895e6ac(L0895e6ac *l, Strm *s) __asm__("FUN_0895e6ac");
Strm *f0895e6ac(L0895e6ac *l, Strm *s)
{
    int n = l->m_count;
    wel0895e6ac(wint0895e6ac(s, n), l->m_default);
    for (int i = 0; i < l->m_count; i++)
        wel0895e6ac(s, l->m_data[i]);
    return s;
}
