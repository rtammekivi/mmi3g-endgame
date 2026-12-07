/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct Elem0879e71c {
    char m_b[28];
    int equals(const Elem0879e71c &o) const __asm__("FUN_09077900");
};

int equalArray0879e71c(const Elem0879e71c *a, const Elem0879e71c *b, int n) __asm__("FUN_0879e71c");

int equalArray0879e71c(const Elem0879e71c *a, const Elem0879e71c *b, int n)
{
    int ok = a == b;
    if (!ok) {
        int c = (a != 0) & (b != 0);
        if (c) {
            if (n >= 0) {
                ok = 1;
                if (n-- > 0) {
                    do {
                        ok &= -(a[n].equals(b[n]) != 0);
                    } while (n-- > 0 && ok);
                }
            }
        }
    }
    return ok;
}
