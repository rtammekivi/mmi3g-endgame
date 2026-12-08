/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
struct Strm;
struct E086ba0c8 { int m[2]; };
struct L086ba0c8 { int m_count; int m_capacity; E086ba0c8 *m_data; E086ba0c8 m_default; };
Strm *wint086ba0c8(Strm *s, const int &v) __asm__("FUN_0806232e");
void wel086ba0c8(Strm *s, const E086ba0c8 &e) __asm__("FUN_0907b5c8");
Strm *f086ba0c8(L086ba0c8 *l, Strm *s) __asm__("FUN_086ba0c8");
Strm *f086ba0c8(L086ba0c8 *l, Strm *s)
{
    int n = l->m_count;
    wel086ba0c8(wint086ba0c8(s, n), l->m_default);
    for (int i = 0; i < l->m_count; i++)
        wel086ba0c8(s, l->m_data[i]);
    return s;
}

struct E086baf64 { int m[2]; };
struct L086baf64 { int m_count; int m_capacity; E086baf64 *m_data; E086baf64 m_default; };
Strm *wint086baf64(Strm *s, const int &v) __asm__("FUN_0806232e");
void wel086baf64(Strm *s, const E086baf64 &e) __asm__("FUN_0907b4ac");
Strm *f086baf64(L086baf64 *l, Strm *s) __asm__("FUN_086baf64");
Strm *f086baf64(L086baf64 *l, Strm *s)
{
    int n = l->m_count;
    wel086baf64(wint086baf64(s, n), l->m_default);
    for (int i = 0; i < l->m_count; i++)
        wel086baf64(s, l->m_data[i]);
    return s;
}
