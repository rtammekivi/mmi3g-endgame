/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
struct E { int m_0; int m_4; void *m_8; };
int same(void *a, void *b, int n) __asm__("FUN_0879e71c");
int eq(const E &a, const E &b) __asm__("FUN_0879e794");
int eq(const E &a, const E &b) {
    int r = 0;
    if (a.m_0 == b.m_0) {
        r = 1;
        if (a.m_0 != 0)
            r = same(a.m_8, b.m_8, a.m_0);
    }
    return r;
}
