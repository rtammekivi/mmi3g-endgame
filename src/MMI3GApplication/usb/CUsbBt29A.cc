/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct Elem089c2360 {
    char m_b[8];
    int equals(const Elem089c2360 &o) const __asm__("FUN_089c1926");
};

struct Elem089c2404 {
    char m_b[60];
};

struct Arr089c23d8 {
    int m_n;
    int m_4;
    Elem089c2360 *m_p;
};

struct Arr089c247c {
    int m_n;
    int m_4;
    Elem089c2404 *m_p;
};

int equalArray089c2360(const Elem089c2360 *a, const Elem089c2360 *b, int n) __asm__("FUN_089c2360");
int equalArray089c2404(const Elem089c2404 *a, const Elem089c2404 *b, int n) __asm__("FUN_089c2404");
int equalList089c23d8(const Arr089c23d8 *a, const Arr089c23d8 *b) __asm__("FUN_089c23d8");
int equalList089c247c(const Arr089c247c *a, const Arr089c247c *b) __asm__("FUN_089c247c");

int equalArray089c2360(const Elem089c2360 *a, const Elem089c2360 *b, int n)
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

int equalList089c23d8(const Arr089c23d8 *a, const Arr089c23d8 *b)
{
    int r = 0;
    if (a->m_n == b->m_n) {
        r = 1;
        if (a->m_n)
            r = equalArray089c2360(a->m_p, b->m_p, a->m_n);
    }
    return r;
}

int equalList089c247c(const Arr089c247c *a, const Arr089c247c *b)
{
    int r = 0;
    if (a->m_n == b->m_n) {
        r = 1;
        if (a->m_n)
            r = equalArray089c2404(a->m_p, b->m_p, a->m_n);
    }
    return r;
}
