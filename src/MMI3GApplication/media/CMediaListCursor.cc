/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
struct E { int m_0; int m_4; int m_8; };
struct L { int m_count; E &operator[](int i) __asm__("FUN_0878560c"); };
struct P { char pad[0x17c]; L m_list; char pad2[0x198 - 0x180]; int m_cur; const int &cur() const { return m_cur; } L &list() { return m_list; } };
struct C {
    int f() __asm__("FUN_087857ac");
    char pad[8];
    P *m_p;
};
int C::f() {
    P *p = m_p;
    int i = p->cur();
    L &l = p->m_list;
    if (i >= 0 && i < l.m_count)
        return l[i].m_8 == 2;
    return 0;
}
