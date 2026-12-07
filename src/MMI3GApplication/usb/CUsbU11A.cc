/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct Elem089c2404 {
    char m_b[60];
    int equals(const Elem089c2404 &o) const __asm__("FUN_089c1bdc");
};

int equalArray089c2404(const Elem089c2404 *a, const Elem089c2404 *b, int n) __asm__("FUN_089c2404");

int equalArray089c2404(const Elem089c2404 *a, const Elem089c2404 *b, int n)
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
