/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

extern char empty0860d848[] __asm__("d_09a31390");
struct J0860d848 {
    const char *m_0;
    J0860d848() : m_0(empty0860d848) {}
    ~J0860d848();
};
struct L0860d848 {
    int m_count;
};
extern const char sep0860d848[] __asm__("s_095a6028");
int at0860d848(L0860d848 *l, int i) __asm__("FUN_0806c590");
int add0860d848(J0860d848 *j, int s) __asm__("FUN_0806a1f4");
int addSep0860d848(J0860d848 *j, const char *s) __asm__("FUN_0806a21c");
struct H0860d848 {
    J0860d848 join(L0860d848 *l) __asm__("FUN_0860d848");
};

J0860d848 H0860d848::join(L0860d848 *l)
{
    J0860d848 j;
    for (int i = 0; i < l->m_count; i++) {
        add0860d848(&j, at0860d848(l, i));
        if (i < l->m_count - 1)
            addSep0860d848(&j, sep0860d848);
    }
    return j;
}
