/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new */
/* asmtree-syms:            _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct Elem080ed7e4 {
    char m_b[8];
    int equals(const Elem080ed7e4 &o) const __asm__("FUN_080f678c");
};
int equalArray080ed7e4(const Elem080ed7e4 *a, const Elem080ed7e4 *b, int n) __asm__("FUN_080ed7e4");
int equalArray080ed7e4(const Elem080ed7e4 *a, const Elem080ed7e4 *b, int n)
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

struct Elem080ff264 {
    char m_b[32];
    int equals(const Elem080ff264 &o) const __asm__("FUN_080fe4f0");
};
int equalArray080ff264(const Elem080ff264 *a, const Elem080ff264 *b, int n) __asm__("FUN_080ff264");
int equalArray080ff264(const Elem080ff264 *a, const Elem080ff264 *b, int n)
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

struct Elem08111d34 {
    char m_b[32];
    int equals(const Elem08111d34 &o) const __asm__("FUN_0810f506");
};
int equalArray08111d34(const Elem08111d34 *a, const Elem08111d34 *b, int n) __asm__("FUN_08111d34");
int equalArray08111d34(const Elem08111d34 *a, const Elem08111d34 *b, int n)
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

struct Elem083358e8 {
    char m_b[32];
    int equals(const Elem083358e8 &o) const __asm__("FUN_0834483c");
};
int equalArray083358e8(const Elem083358e8 *a, const Elem083358e8 *b, int n) __asm__("FUN_083358e8");
int equalArray083358e8(const Elem083358e8 *a, const Elem083358e8 *b, int n)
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

struct Elem083412f0 {
    char m_b[8];
    int equals(const Elem083412f0 &o) const __asm__("FUN_08340d60");
};
int equalArray083412f0(const Elem083412f0 *a, const Elem083412f0 *b, int n) __asm__("FUN_083412f0");
int equalArray083412f0(const Elem083412f0 *a, const Elem083412f0 *b, int n)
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

struct Elem08475788 {
    char m_b[32];
    int equals(const Elem08475788 &o) const __asm__("FUN_08474580");
};
int equalArray08475788(const Elem08475788 *a, const Elem08475788 *b, int n) __asm__("FUN_08475788");
int equalArray08475788(const Elem08475788 *a, const Elem08475788 *b, int n)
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

struct Elem085ce750 {
    char m_b[8];
    int equals(const Elem085ce750 &o) const __asm__("FUN_085ceb98");
};
int equalArray085ce750(const Elem085ce750 *a, const Elem085ce750 *b, int n) __asm__("FUN_085ce750");
int equalArray085ce750(const Elem085ce750 *a, const Elem085ce750 *b, int n)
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

struct Elem085f7fb0 {
    char m_b[8];
    int equals(const Elem085f7fb0 &o) const __asm__("FUN_085f71e0");
};
int equalArray085f7fb0(const Elem085f7fb0 *a, const Elem085f7fb0 *b, int n) __asm__("FUN_085f7fb0");
int equalArray085f7fb0(const Elem085f7fb0 *a, const Elem085f7fb0 *b, int n)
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

struct Elem085f8054 {
    char m_b[8];
    int equals(const Elem085f8054 &o) const __asm__("FUN_085f7448");
};
int equalArray085f8054(const Elem085f8054 *a, const Elem085f8054 *b, int n) __asm__("FUN_085f8054");
int equalArray085f8054(const Elem085f8054 *a, const Elem085f8054 *b, int n)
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

struct Elem0861f218 {
    char m_b[8];
    int equals(const Elem0861f218 &o) const __asm__("FUN_0907b46c");
};
int equalArray0861f218(const Elem0861f218 *a, const Elem0861f218 *b, int n) __asm__("FUN_0861f218");
int equalArray0861f218(const Elem0861f218 *a, const Elem0861f218 *b, int n)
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

struct Elem0863158c {
    char m_b[8];
    int equals(const Elem0863158c &o) const __asm__("FUN_0907b588");
};
int equalArray0863158c(const Elem0863158c *a, const Elem0863158c *b, int n) __asm__("FUN_0863158c");
int equalArray0863158c(const Elem0863158c *a, const Elem0863158c *b, int n)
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
