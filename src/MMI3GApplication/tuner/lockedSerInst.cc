/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char lock090a02dc __asm__("d_09cf5e04");
extern const char file090a02dc[] __asm__("s_09997aa4");
struct A090a02dc {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
    int m_24;
    int m_28;
};
struct C090a02dc {
    void op08700344_0(int) __asm__("FUN_08700344");
    void f(const A090a02dc &p) __asm__("FUN_090a02dc");
};

void C090a02dc::f(const A090a02dc &p)
{
    if (!this)
        hbAssertFailed(1087, file090a02dc);
    op08700344_0(p.m_0);
    if (lockStatus(&lock090a02dc) == -1) {
        op08700344_0(p.m_4);
        if (lockStatus(&lock090a02dc) == -1) {
            op08700344_0(p.m_8);
            if (lockStatus(&lock090a02dc) == -1) {
                op08700344_0(p.m_12);
                if (lockStatus(&lock090a02dc) == -1) {
                    op08700344_0(p.m_16);
                    if (lockStatus(&lock090a02dc) == -1) {
                        op08700344_0(p.m_20);
                        if (lockStatus(&lock090a02dc) == -1) {
                            op08700344_0(p.m_24);
                            if (lockStatus(&lock090a02dc) == -1) {
                                op08700344_0(p.m_28);
                                lockStatus(&lock090a02dc);
                            }
                        }
                    }
                }
            }
        }
    }
}

extern char lock090a04b8 __asm__("d_09cf5e04");
extern const char file090a04b8[] __asm__("s_09997aa4");
struct A090a04b8 {
    int m_0;
    int m_4;
    int m_8;
};
struct C090a04b8 {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void op08700344_1(int) __asm__("FUN_08700344");
    void f(const A090a04b8 &p) __asm__("FUN_090a04b8");
};

void C090a04b8::f(const A090a04b8 &p)
{
    if (!this)
        hbAssertFailed(1311, file090a04b8);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock090a04b8) == -1) {
        op0870018c_0(p.m_4);
        if (lockStatus(&lock090a04b8) == -1) {
            op08700344_1(p.m_8);
            lockStatus(&lock090a04b8);
        }
    }
}

extern char lock090a05cc __asm__("d_09cf5e04");
extern const char file090a05cc[] __asm__("s_09997aa4");
struct A090a05cc {
    int m_0;
    int m_4;
    int m_8;
};
struct C090a05cc {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void op08700344_1(int) __asm__("FUN_08700344");
    void f(const A090a05cc &p) __asm__("FUN_090a05cc");
};

void C090a05cc::f(const A090a05cc &p)
{
    if (!this)
        hbAssertFailed(1450, file090a05cc);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock090a05cc) == -1) {
        op08700344_1(p.m_4);
        if (lockStatus(&lock090a05cc) == -1) {
            op0870018c_0(p.m_8);
            lockStatus(&lock090a05cc);
        }
    }
}

extern char lock090a0648 __asm__("d_09cf5e04");
extern const char file090a0648[] __asm__("s_09997aa4");
struct A090a0648 {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
    int m_24;
};
struct C090a0648 {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void f(const A090a0648 &p) __asm__("FUN_090a0648");
};

void C090a0648::f(const A090a0648 &p)
{
    if (!this)
        hbAssertFailed(1521, file090a0648);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock090a0648) == -1) {
        op0870018c_0(p.m_4);
        if (lockStatus(&lock090a0648) == -1) {
            op0870018c_0(p.m_8);
            if (lockStatus(&lock090a0648) == -1) {
                op0870018c_0(p.m_12);
                if (lockStatus(&lock090a0648) == -1) {
                    op0870018c_0(p.m_16);
                    if (lockStatus(&lock090a0648) == -1) {
                        op0870018c_0(p.m_20);
                        if (lockStatus(&lock090a0648) == -1) {
                            op0870018c_0(p.m_24);
                            lockStatus(&lock090a0648);
                        }
                    }
                }
            }
        }
    }
}

extern char lock090a07a0 __asm__("d_09cf5e04");
extern const char file090a07a0[] __asm__("s_09997aa4");
struct A090a07a0 {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
};
struct C090a07a0 {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void f(const A090a07a0 &p) __asm__("FUN_090a07a0");
};

void C090a07a0::f(const A090a07a0 &p)
{
    if (!this)
        hbAssertFailed(1611, file090a07a0);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock090a07a0) == -1) {
        op0870018c_0(p.m_4);
        if (lockStatus(&lock090a07a0) == -1) {
            op0870018c_0(p.m_8);
            if (lockStatus(&lock090a07a0) == -1) {
                op0870018c_0(p.m_12);
                if (lockStatus(&lock090a07a0) == -1) {
                    op0870018c_0(p.m_16);
                    lockStatus(&lock090a07a0);
                }
            }
        }
    }
}

extern char lock090a0838 __asm__("d_09cf5e04");
extern const char file090a0838[] __asm__("s_09997aa4");
struct A090a0838 {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
};
struct C090a0838 {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void f(const A090a0838 &p) __asm__("FUN_090a0838");
};

void C090a0838::f(const A090a0838 &p)
{
    if (!this)
        hbAssertFailed(1684, file090a0838);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock090a0838) == -1) {
        op0870018c_0(p.m_4);
        if (lockStatus(&lock090a0838) == -1) {
            op0870018c_0(p.m_8);
            if (lockStatus(&lock090a0838) == -1) {
                op0870018c_0(p.m_12);
                lockStatus(&lock090a0838);
            }
        }
    }
}

extern char lock090a08c0 __asm__("d_09cf5e04");
extern const char file090a08c0[] __asm__("s_09997aa4");
struct A090a08c0 {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
};
struct C090a08c0 {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void op08700344_1(int) __asm__("FUN_08700344");
    void f(const A090a08c0 &p) __asm__("FUN_090a08c0");
};

void C090a08c0::f(const A090a08c0 &p)
{
    if (!this)
        hbAssertFailed(1754, file090a08c0);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock090a08c0) == -1) {
        op0870018c_0(p.m_4);
        if (lockStatus(&lock090a08c0) == -1) {
            op0870018c_0(p.m_8);
            if (lockStatus(&lock090a08c0) == -1) {
                op08700344_1(p.m_12);
                lockStatus(&lock090a08c0);
            }
        }
    }
}

extern char lock090a094c __asm__("d_09cf5e04");
extern const char file090a094c[] __asm__("s_09997aa4");
struct A090a094c {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
};
struct C090a094c {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void f(const A090a094c &p) __asm__("FUN_090a094c");
};

void C090a094c::f(const A090a094c &p)
{
    if (!this)
        hbAssertFailed(1820, file090a094c);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock090a094c) == -1) {
        op0870018c_0(p.m_4);
        if (lockStatus(&lock090a094c) == -1) {
            op0870018c_0(p.m_8);
            if (lockStatus(&lock090a094c) == -1) {
                op0870018c_0(p.m_12);
                lockStatus(&lock090a094c);
            }
        }
    }
}

extern char lock090a672c __asm__("d_09cf5e04");
extern const char file090a672c[] __asm__("s_0999af04");
struct A090a672c {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
    int m_24;
    int m_28;
};
struct C090a672c {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void f(const A090a672c &p) __asm__("FUN_090a672c");
};

void C090a672c::f(const A090a672c &p)
{
    if (!this)
        hbAssertFailed(856, file090a672c);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock090a672c) == -1) {
        op0870018c_0(p.m_4);
        if (lockStatus(&lock090a672c) == -1) {
            op0870018c_0(p.m_8);
            if (lockStatus(&lock090a672c) == -1) {
                op0870018c_0(p.m_12);
                if (lockStatus(&lock090a672c) == -1) {
                    op0870018c_0(p.m_16);
                    if (lockStatus(&lock090a672c) == -1) {
                        op0870018c_0(p.m_20);
                        if (lockStatus(&lock090a672c) == -1) {
                            op0870018c_0(p.m_24);
                            if (lockStatus(&lock090a672c) == -1) {
                                op0870018c_0(p.m_28);
                                lockStatus(&lock090a672c);
                            }
                        }
                    }
                }
            }
        }
    }
}

extern char lock090a67f4 __asm__("d_09cf5e04");
extern const char file090a67f4[] __asm__("s_0999af04");
struct A090a67f4 {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
    int m_24;
    int m_28;
};
struct C090a67f4 {
    void op08700344_0(int) __asm__("FUN_08700344");
    void f(const A090a67f4 &p) __asm__("FUN_090a67f4");
};

void C090a67f4::f(const A090a67f4 &p)
{
    if (!this)
        hbAssertFailed(974, file090a67f4);
    op08700344_0(p.m_0);
    if (lockStatus(&lock090a67f4) == -1) {
        op08700344_0(p.m_4);
        if (lockStatus(&lock090a67f4) == -1) {
            op08700344_0(p.m_8);
            if (lockStatus(&lock090a67f4) == -1) {
                op08700344_0(p.m_12);
                if (lockStatus(&lock090a67f4) == -1) {
                    op08700344_0(p.m_16);
                    if (lockStatus(&lock090a67f4) == -1) {
                        op08700344_0(p.m_20);
                        if (lockStatus(&lock090a67f4) == -1) {
                            op08700344_0(p.m_24);
                            if (lockStatus(&lock090a67f4) == -1) {
                                op08700344_0(p.m_28);
                                lockStatus(&lock090a67f4);
                            }
                        }
                    }
                }
            }
        }
    }
}

extern char lock090a68bc __asm__("d_09cf5e04");
extern const char file090a68bc[] __asm__("s_0999af04");
struct A090a68bc {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
};
struct C090a68bc {
    void op08700344_0(int) __asm__("FUN_08700344");
    void f(const A090a68bc &p) __asm__("FUN_090a68bc");
};

void C090a68bc::f(const A090a68bc &p)
{
    if (!this)
        hbAssertFailed(1092, file090a68bc);
    op08700344_0(p.m_0);
    if (lockStatus(&lock090a68bc) == -1) {
        op08700344_0(p.m_4);
        if (lockStatus(&lock090a68bc) == -1) {
            op08700344_0(p.m_8);
            if (lockStatus(&lock090a68bc) == -1) {
                op08700344_0(p.m_12);
                if (lockStatus(&lock090a68bc) == -1) {
                    op08700344_0(p.m_16);
                    lockStatus(&lock090a68bc);
                }
            }
        }
    }
}

extern char lock090a6a04 __asm__("d_09cf5e04");
extern const char file090a6a04[] __asm__("s_0999af04");
struct A090a6a04 {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
};
struct C090a6a04 {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void f(const A090a6a04 &p) __asm__("FUN_090a6a04");
};

void C090a6a04::f(const A090a6a04 &p)
{
    if (!this)
        hbAssertFailed(1267, file090a6a04);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock090a6a04) == -1) {
        op0870018c_0(p.m_4);
        if (lockStatus(&lock090a6a04) == -1) {
            op0870018c_0(p.m_8);
            if (lockStatus(&lock090a6a04) == -1) {
                op0870018c_0(p.m_12);
                if (lockStatus(&lock090a6a04) == -1) {
                    op0870018c_0(p.m_16);
                    if (lockStatus(&lock090a6a04) == -1) {
                        op0870018c_0(p.m_20);
                        lockStatus(&lock090a6a04);
                    }
                }
            }
        }
    }
}

extern char lock090a6aac __asm__("d_09cf5e04");
extern const char file090a6aac[] __asm__("s_0999af04");
struct A090a6aac {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
};
struct C090a6aac {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void f(const A090a6aac &p) __asm__("FUN_090a6aac");
};

void C090a6aac::f(const A090a6aac &p)
{
    if (!this)
        hbAssertFailed(1372, file090a6aac);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock090a6aac) == -1) {
        op0870018c_0(p.m_4);
        if (lockStatus(&lock090a6aac) == -1) {
            op0870018c_0(p.m_8);
            if (lockStatus(&lock090a6aac) == -1) {
                op0870018c_0(p.m_12);
                if (lockStatus(&lock090a6aac) == -1) {
                    op0870018c_0(p.m_16);
                    if (lockStatus(&lock090a6aac) == -1) {
                        op0870018c_0(p.m_20);
                        lockStatus(&lock090a6aac);
                    }
                }
            }
        }
    }
}

extern char lock090a6b54 __asm__("d_09cf5e04");
extern const char file090a6b54[] __asm__("s_0999af04");
struct A090a6b54 {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
};
struct C090a6b54 {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void f(const A090a6b54 &p) __asm__("FUN_090a6b54");
};

void C090a6b54::f(const A090a6b54 &p)
{
    if (!this)
        hbAssertFailed(1477, file090a6b54);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock090a6b54) == -1) {
        op0870018c_0(p.m_4);
        if (lockStatus(&lock090a6b54) == -1) {
            op0870018c_0(p.m_8);
            if (lockStatus(&lock090a6b54) == -1) {
                op0870018c_0(p.m_12);
                if (lockStatus(&lock090a6b54) == -1) {
                    op0870018c_0(p.m_16);
                    if (lockStatus(&lock090a6b54) == -1) {
                        op0870018c_0(p.m_20);
                        lockStatus(&lock090a6b54);
                    }
                }
            }
        }
    }
}

extern char lock090a6bfc __asm__("d_09cf5e04");
extern const char file090a6bfc[] __asm__("s_0999af04");
struct A090a6bfc {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
};
struct C090a6bfc {
    void op08700344_0(int) __asm__("FUN_08700344");
    void f(const A090a6bfc &p) __asm__("FUN_090a6bfc");
};

void C090a6bfc::f(const A090a6bfc &p)
{
    if (!this)
        hbAssertFailed(1578, file090a6bfc);
    op08700344_0(p.m_0);
    if (lockStatus(&lock090a6bfc) == -1) {
        op08700344_0(p.m_4);
        if (lockStatus(&lock090a6bfc) == -1) {
            op08700344_0(p.m_8);
            if (lockStatus(&lock090a6bfc) == -1) {
                op08700344_0(p.m_12);
                if (lockStatus(&lock090a6bfc) == -1) {
                    op08700344_0(p.m_16);
                    lockStatus(&lock090a6bfc);
                }
            }
        }
    }
}

extern char lock090a6c94 __asm__("d_09cf5e04");
extern const char file090a6c94[] __asm__("s_0999af04");
struct A090a6c94 {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
};
struct C090a6c94 {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void f(const A090a6c94 &p) __asm__("FUN_090a6c94");
};

void C090a6c94::f(const A090a6c94 &p)
{
    if (!this)
        hbAssertFailed(1655, file090a6c94);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock090a6c94) == -1) {
        op0870018c_0(p.m_4);
        if (lockStatus(&lock090a6c94) == -1) {
            op0870018c_0(p.m_8);
            if (lockStatus(&lock090a6c94) == -1) {
                op0870018c_0(p.m_12);
                if (lockStatus(&lock090a6c94) == -1) {
                    op0870018c_0(p.m_16);
                    lockStatus(&lock090a6c94);
                }
            }
        }
    }
}

extern char lock090a6ee4 __asm__("d_09cf5e04");
extern const char file090a6ee4[] __asm__("s_0999af04");
struct A090a6ee4 {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
};
struct C090a6ee4 {
    void op08700344_0(int) __asm__("FUN_08700344");
    void f(const A090a6ee4 &p) __asm__("FUN_090a6ee4");
};

void C090a6ee4::f(const A090a6ee4 &p)
{
    if (!this)
        hbAssertFailed(1877, file090a6ee4);
    op08700344_0(p.m_0);
    if (lockStatus(&lock090a6ee4) == -1) {
        op08700344_0(p.m_4);
        if (lockStatus(&lock090a6ee4) == -1) {
            op08700344_0(p.m_8);
            if (lockStatus(&lock090a6ee4) == -1) {
                op08700344_0(p.m_12);
                lockStatus(&lock090a6ee4);
            }
        }
    }
}

extern char lock090a6fdc __asm__("d_09cf5e04");
extern const char file090a6fdc[] __asm__("s_0999af04");
struct A090a6fdc {
    int m_0;
    int m_4;
};
struct C090a6fdc {
    void op08700344_0(int) __asm__("FUN_08700344");
    void f(const A090a6fdc &p) __asm__("FUN_090a6fdc");
};

void C090a6fdc::f(const A090a6fdc &p)
{
    if (!this)
        hbAssertFailed(1943, file090a6fdc);
    op08700344_0(p.m_0);
    if (lockStatus(&lock090a6fdc) == -1) {
        op08700344_0(p.m_4);
        lockStatus(&lock090a6fdc);
    }
}

extern char lock090a7044 __asm__("d_09cf5e04");
extern const char file090a7044[] __asm__("s_0999af04");
struct A090a7044 {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
};
struct C090a7044 {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void f(const A090a7044 &p) __asm__("FUN_090a7044");
};

void C090a7044::f(const A090a7044 &p)
{
    if (!this)
        hbAssertFailed(2003, file090a7044);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock090a7044) == -1) {
        op0870018c_0(p.m_4);
        if (lockStatus(&lock090a7044) == -1) {
            op0870018c_0(p.m_8);
            if (lockStatus(&lock090a7044) == -1) {
                op0870018c_0(p.m_12);
                if (lockStatus(&lock090a7044) == -1) {
                    op0870018c_0(p.m_16);
                    if (lockStatus(&lock090a7044) == -1) {
                        op0870018c_0(p.m_20);
                        lockStatus(&lock090a7044);
                    }
                }
            }
        }
    }
}

extern char lock090aaf40 __asm__("d_09cf5e04");
extern const char file090aaf40[] __asm__("s_0999d9c8");
struct A090aaf40 {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
};
struct C090aaf40 {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void f(const A090aaf40 &p) __asm__("FUN_090aaf40");
};

void C090aaf40::f(const A090aaf40 &p)
{
    if (!this)
        hbAssertFailed(596, file090aaf40);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock090aaf40) == -1) {
        op0870018c_0(p.m_4);
        if (lockStatus(&lock090aaf40) == -1) {
            op0870018c_0(p.m_8);
            if (lockStatus(&lock090aaf40) == -1) {
                op0870018c_0(p.m_12);
                lockStatus(&lock090aaf40);
            }
        }
    }
}

extern char lock090aafc8 __asm__("d_09cf5e04");
extern const char file090aafc8[] __asm__("s_0999d9c8");
struct A090aafc8 {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
};
struct C090aafc8 {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void f(const A090aafc8 &p) __asm__("FUN_090aafc8");
};

void C090aafc8::f(const A090aafc8 &p)
{
    if (!this)
        hbAssertFailed(658, file090aafc8);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock090aafc8) == -1) {
        op0870018c_0(p.m_4);
        if (lockStatus(&lock090aafc8) == -1) {
            op0870018c_0(p.m_8);
            if (lockStatus(&lock090aafc8) == -1) {
                op0870018c_0(p.m_12);
                if (lockStatus(&lock090aafc8) == -1) {
                    op0870018c_0(p.m_16);
                    if (lockStatus(&lock090aafc8) == -1) {
                        op0870018c_0(p.m_20);
                        lockStatus(&lock090aafc8);
                    }
                }
            }
        }
    }
}

extern char lock090ab070 __asm__("d_09cf5e04");
extern const char file090ab070[] __asm__("s_0999d9c8");
struct A090ab070 {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
};
struct C090ab070 {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void op08700344_1(int) __asm__("FUN_08700344");
    void f(const A090ab070 &p) __asm__("FUN_090ab070");
};

void C090ab070::f(const A090ab070 &p)
{
    if (!this)
        hbAssertFailed(724, file090ab070);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock090ab070) == -1) {
        op0870018c_0(p.m_4);
        if (lockStatus(&lock090ab070) == -1) {
            op0870018c_0(p.m_8);
            if (lockStatus(&lock090ab070) == -1) {
                op08700344_1(p.m_12);
                lockStatus(&lock090ab070);
            }
        }
    }
}

extern char lock090ab0fc __asm__("d_09cf5e04");
extern const char file090ab0fc[] __asm__("s_0999d9c8");
struct A090ab0fc {
    int m_0;
    int m_4;
};
struct C090ab0fc {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void f(const A090ab0fc &p) __asm__("FUN_090ab0fc");
};

void C090ab0fc::f(const A090ab0fc &p)
{
    if (!this)
        hbAssertFailed(773, file090ab0fc);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock090ab0fc) == -1) {
        op0870018c_0(p.m_4);
        lockStatus(&lock090ab0fc);
    }
}

extern char lock090ab164 __asm__("d_09cf5e04");
extern const char file090ab164[] __asm__("s_0999d9c8");
struct A090ab164 {
    int m_0;
};
struct C090ab164 {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void f(const A090ab164 &p) __asm__("FUN_090ab164");
};

void C090ab164::f(const A090ab164 &p)
{
    if (!this)
        hbAssertFailed(807, file090ab164);
    op0870018c_0(p.m_0);
    lockStatus(&lock090ab164);
}

extern char lock090ae970 __asm__("d_09cf5e04");
extern const char file090ae970[] __asm__("s_0999f574");
struct A090ae970 {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
    int m_24;
};
struct C090ae970 {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void op08700344_1(int) __asm__("FUN_08700344");
    void f(const A090ae970 &p) __asm__("FUN_090ae970");
};

void C090ae970::f(const A090ae970 &p)
{
    if (!this)
        hbAssertFailed(1078, file090ae970);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock090ae970) == -1) {
        op08700344_1(p.m_4);
        if (lockStatus(&lock090ae970) == -1) {
            op08700344_1(p.m_8);
            if (lockStatus(&lock090ae970) == -1) {
                op08700344_1(p.m_12);
                if (lockStatus(&lock090ae970) == -1) {
                    op08700344_1(p.m_16);
                    if (lockStatus(&lock090ae970) == -1) {
                        op08700344_1(p.m_20);
                        if (lockStatus(&lock090ae970) == -1) {
                            op08700344_1(p.m_24);
                            lockStatus(&lock090ae970);
                        }
                    }
                }
            }
        }
    }
}

extern char lock090aeee8 __asm__("d_09cf5e04");
extern const char file090aeee8[] __asm__("s_0999f574");
struct A090aeee8 {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
};
struct C090aeee8 {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void f(const A090aeee8 &p) __asm__("FUN_090aeee8");
};

void C090aeee8::f(const A090aeee8 &p)
{
    if (!this)
        hbAssertFailed(1686, file090aeee8);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock090aeee8) == -1) {
        op0870018c_0(p.m_4);
        if (lockStatus(&lock090aeee8) == -1) {
            op0870018c_0(p.m_8);
            if (lockStatus(&lock090aeee8) == -1) {
                op0870018c_0(p.m_12);
                lockStatus(&lock090aeee8);
            }
        }
    }
}

extern char lock090aef70 __asm__("d_09cf5e04");
extern const char file090aef70[] __asm__("s_0999f574");
struct A090aef70 {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
};
struct C090aef70 {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void op08700344_1(int) __asm__("FUN_08700344");
    void f(const A090aef70 &p) __asm__("FUN_090aef70");
};

void C090aef70::f(const A090aef70 &p)
{
    if (!this)
        hbAssertFailed(1752, file090aef70);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock090aef70) == -1) {
        op0870018c_0(p.m_4);
        if (lockStatus(&lock090aef70) == -1) {
            op0870018c_0(p.m_8);
            if (lockStatus(&lock090aef70) == -1) {
                op0870018c_0(p.m_12);
                if (lockStatus(&lock090aef70) == -1) {
                    op0870018c_0(p.m_16);
                    if (lockStatus(&lock090aef70) == -1) {
                        op08700344_1(p.m_20);
                        lockStatus(&lock090aef70);
                    }
                }
            }
        }
    }
}

extern char lock090af01c __asm__("d_09cf5e04");
extern const char file090af01c[] __asm__("s_0999f574");
struct A090af01c {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
    int m_24;
    int m_28;
    int m_32;
    int m_36;
    int m_40;
    int m_44;
};
struct C090af01c {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void f(const A090af01c &p) __asm__("FUN_090af01c");
};

void C090af01c::f(const A090af01c &p)
{
    if (!this)
        hbAssertFailed(1849, file090af01c);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock090af01c) == -1) {
        op0870018c_0(p.m_4);
        if (lockStatus(&lock090af01c) == -1) {
            op0870018c_0(p.m_8);
            if (lockStatus(&lock090af01c) == -1) {
                op0870018c_0(p.m_12);
                if (lockStatus(&lock090af01c) == -1) {
                    op0870018c_0(p.m_16);
                    if (lockStatus(&lock090af01c) == -1) {
                        op0870018c_0(p.m_20);
                        if (lockStatus(&lock090af01c) == -1) {
                            op0870018c_0(p.m_24);
                            if (lockStatus(&lock090af01c) == -1) {
                                op0870018c_0(p.m_28);
                                if (lockStatus(&lock090af01c) == -1) {
                                    op0870018c_0(p.m_32);
                                    if (lockStatus(&lock090af01c) == -1) {
                                        op0870018c_0(p.m_36);
                                        if (lockStatus(&lock090af01c) == -1) {
                                            op0870018c_0(p.m_40);
                                            if (lockStatus(&lock090af01c) == -1) {
                                                op0870018c_0(p.m_44);
                                                lockStatus(&lock090af01c);
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

extern char lock090b2568 __asm__("d_09cf5e04");
extern const char file090b2568[] __asm__("s_099a0f9c");
struct A090b2568 {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
};
struct C090b2568 {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void f(const A090b2568 &p) __asm__("FUN_090b2568");
};

void C090b2568::f(const A090b2568 &p)
{
    if (!this)
        hbAssertFailed(561, file090b2568);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock090b2568) == -1) {
        op0870018c_0(p.m_4);
        if (lockStatus(&lock090b2568) == -1) {
            op0870018c_0(p.m_8);
            if (lockStatus(&lock090b2568) == -1) {
                op0870018c_0(p.m_12);
                if (lockStatus(&lock090b2568) == -1) {
                    op0870018c_0(p.m_16);
                    if (lockStatus(&lock090b2568) == -1) {
                        op0870018c_0(p.m_20);
                        lockStatus(&lock090b2568);
                    }
                }
            }
        }
    }
}

extern char lock090b2610 __asm__("d_09cf5e04");
extern const char file090b2610[] __asm__("s_099a0f9c");
struct A090b2610 {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
    int m_24;
    int m_28;
};
struct C090b2610 {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void f(const A090b2610 &p) __asm__("FUN_090b2610");
};

void C090b2610::f(const A090b2610 &p)
{
    if (!this)
        hbAssertFailed(639, file090b2610);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock090b2610) == -1) {
        op0870018c_0(p.m_4);
        if (lockStatus(&lock090b2610) == -1) {
            op0870018c_0(p.m_8);
            if (lockStatus(&lock090b2610) == -1) {
                op0870018c_0(p.m_12);
                if (lockStatus(&lock090b2610) == -1) {
                    op0870018c_0(p.m_16);
                    if (lockStatus(&lock090b2610) == -1) {
                        op0870018c_0(p.m_20);
                        if (lockStatus(&lock090b2610) == -1) {
                            op0870018c_0(p.m_24);
                            if (lockStatus(&lock090b2610) == -1) {
                                op0870018c_0(p.m_28);
                                lockStatus(&lock090b2610);
                            }
                        }
                    }
                }
            }
        }
    }
}

extern char lock090b52e4 __asm__("d_09cf5e04");
extern const char file090b52e4[] __asm__("s_099a2774");
struct A090b52e4 {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
    int m_24;
};
struct C090b52e4 {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void f(const A090b52e4 &p) __asm__("FUN_090b52e4");
};

void C090b52e4::f(const A090b52e4 &p)
{
    if (!this)
        hbAssertFailed(602, file090b52e4);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock090b52e4) == -1) {
        op0870018c_0(p.m_4);
        if (lockStatus(&lock090b52e4) == -1) {
            op0870018c_0(p.m_8);
            if (lockStatus(&lock090b52e4) == -1) {
                op0870018c_0(p.m_12);
                if (lockStatus(&lock090b52e4) == -1) {
                    op0870018c_0(p.m_16);
                    if (lockStatus(&lock090b52e4) == -1) {
                        op0870018c_0(p.m_20);
                        if (lockStatus(&lock090b52e4) == -1) {
                            op0870018c_0(p.m_24);
                            lockStatus(&lock090b52e4);
                        }
                    }
                }
            }
        }
    }
}

extern char lock090b539c __asm__("d_09cf5e04");
extern const char file090b539c[] __asm__("s_099a2774");
struct A090b539c {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
};
struct C090b539c {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void f(const A090b539c &p) __asm__("FUN_090b539c");
};

void C090b539c::f(const A090b539c &p)
{
    if (!this)
        hbAssertFailed(684, file090b539c);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock090b539c) == -1) {
        op0870018c_0(p.m_4);
        if (lockStatus(&lock090b539c) == -1) {
            op0870018c_0(p.m_8);
            if (lockStatus(&lock090b539c) == -1) {
                op0870018c_0(p.m_12);
                lockStatus(&lock090b539c);
            }
        }
    }
}

extern char lock090b5424 __asm__("d_09cf5e04");
extern const char file090b5424[] __asm__("s_099a2774");
struct A090b5424 {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
};
struct C090b5424 {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void f(const A090b5424 &p) __asm__("FUN_090b5424");
};

void C090b5424::f(const A090b5424 &p)
{
    if (!this)
        hbAssertFailed(766, file090b5424);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock090b5424) == -1) {
        op0870018c_0(p.m_4);
        if (lockStatus(&lock090b5424) == -1) {
            op0870018c_0(p.m_8);
            if (lockStatus(&lock090b5424) == -1) {
                op0870018c_0(p.m_12);
                lockStatus(&lock090b5424);
            }
        }
    }
}

extern char lock090b54ac __asm__("d_09cf5e04");
extern const char file090b54ac[] __asm__("s_099a2774");
struct A090b54ac {
    int m_0;
    int m_4;
    int m_8;
};
struct C090b54ac {
    void op08700344_0(int) __asm__("FUN_08700344");
    void f(const A090b54ac &p) __asm__("FUN_090b54ac");
};

void C090b54ac::f(const A090b54ac &p)
{
    if (!this)
        hbAssertFailed(840, file090b54ac);
    op08700344_0(p.m_0);
    if (lockStatus(&lock090b54ac) == -1) {
        op08700344_0(p.m_4);
        if (lockStatus(&lock090b54ac) == -1) {
            op08700344_0(p.m_8);
            lockStatus(&lock090b54ac);
        }
    }
}

extern char lock090b83b0 __asm__("d_09cf5e04");
extern const char file090b83b0[] __asm__("s_099a407c");
struct A090b83b0 {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
};
struct C090b83b0 {
    void op08700344_0(int) __asm__("FUN_08700344");
    void f(const A090b83b0 &p) __asm__("FUN_090b83b0");
};

void C090b83b0::f(const A090b83b0 &p)
{
    if (!this)
        hbAssertFailed(889, file090b83b0);
    op08700344_0(p.m_0);
    if (lockStatus(&lock090b83b0) == -1) {
        op08700344_0(p.m_4);
        if (lockStatus(&lock090b83b0) == -1) {
            op08700344_0(p.m_8);
            if (lockStatus(&lock090b83b0) == -1) {
                op08700344_0(p.m_12);
                lockStatus(&lock090b83b0);
            }
        }
    }
}

extern char lock090b84a8 __asm__("d_09cf5e04");
extern const char file090b84a8[] __asm__("s_099a407c");
struct A090b84a8 {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
};
struct C090b84a8 {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void f(const A090b84a8 &p) __asm__("FUN_090b84a8");
};

void C090b84a8::f(const A090b84a8 &p)
{
    if (!this)
        hbAssertFailed(1078, file090b84a8);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock090b84a8) == -1) {
        op0870018c_0(p.m_4);
        if (lockStatus(&lock090b84a8) == -1) {
            op0870018c_0(p.m_8);
            if (lockStatus(&lock090b84a8) == -1) {
                op0870018c_0(p.m_12);
                if (lockStatus(&lock090b84a8) == -1) {
                    op0870018c_0(p.m_16);
                    lockStatus(&lock090b84a8);
                }
            }
        }
    }
}

extern char lock090bb144 __asm__("d_09cf5e04");
extern const char file090bb144[] __asm__("s_099a5588");
struct A090bb144 {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
    int m_24;
    int m_28;
    int m_32;
    int m_36;
    int m_40;
    int m_44;
};
struct C090bb144 {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void f(const A090bb144 &p) __asm__("FUN_090bb144");
};

void C090bb144::f(const A090bb144 &p)
{
    if (!this)
        hbAssertFailed(637, file090bb144);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock090bb144) == -1) {
        op0870018c_0(p.m_4);
        if (lockStatus(&lock090bb144) == -1) {
            op0870018c_0(p.m_8);
            if (lockStatus(&lock090bb144) == -1) {
                op0870018c_0(p.m_12);
                if (lockStatus(&lock090bb144) == -1) {
                    op0870018c_0(p.m_16);
                    if (lockStatus(&lock090bb144) == -1) {
                        op0870018c_0(p.m_20);
                        if (lockStatus(&lock090bb144) == -1) {
                            op0870018c_0(p.m_24);
                            if (lockStatus(&lock090bb144) == -1) {
                                op0870018c_0(p.m_28);
                                if (lockStatus(&lock090bb144) == -1) {
                                    op0870018c_0(p.m_32);
                                    if (lockStatus(&lock090bb144) == -1) {
                                        op0870018c_0(p.m_36);
                                        if (lockStatus(&lock090bb144) == -1) {
                                            op0870018c_0(p.m_40);
                                            if (lockStatus(&lock090bb144) == -1) {
                                                op0870018c_0(p.m_44);
                                                lockStatus(&lock090bb144);
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

extern char lock090c2004 __asm__("d_09cf5e04");
extern const char file090c2004[] __asm__("s_099a8bb0");
struct A090c2004 {
    int m_0;
    int m_4;
};
struct C090c2004 {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void f(const A090c2004 &p) __asm__("FUN_090c2004");
};

void C090c2004::f(const A090c2004 &p)
{
    if (!this)
        hbAssertFailed(644, file090c2004);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock090c2004) == -1) {
        op0870018c_0(p.m_4);
        lockStatus(&lock090c2004);
    }
}

extern char lock090c4720 __asm__("d_09cf5e04");
extern const char file090c4720[] __asm__("s_099a9d4c");
struct A090c4720 {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
    int m_24;
};
struct C090c4720 {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void f(const A090c4720 &p) __asm__("FUN_090c4720");
};

void C090c4720::f(const A090c4720 &p)
{
    if (!this)
        hbAssertFailed(435, file090c4720);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock090c4720) == -1) {
        op0870018c_0(p.m_4);
        if (lockStatus(&lock090c4720) == -1) {
            op0870018c_0(p.m_8);
            if (lockStatus(&lock090c4720) == -1) {
                op0870018c_0(p.m_12);
                if (lockStatus(&lock090c4720) == -1) {
                    op0870018c_0(p.m_16);
                    if (lockStatus(&lock090c4720) == -1) {
                        op0870018c_0(p.m_20);
                        if (lockStatus(&lock090c4720) == -1) {
                            op0870018c_0(p.m_24);
                            lockStatus(&lock090c4720);
                        }
                    }
                }
            }
        }
    }
}

extern char lock090cb950 __asm__("d_09cf5e04");
extern const char file090cb950[] __asm__("s_099ad404");
struct A090cb950 {
    int m_0;
    int m_4;
    int m_8;
};
struct C090cb950 {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void f(const A090cb950 &p) __asm__("FUN_090cb950");
};

void C090cb950::f(const A090cb950 &p)
{
    if (!this)
        hbAssertFailed(332, file090cb950);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock090cb950) == -1) {
        op0870018c_0(p.m_4);
        if (lockStatus(&lock090cb950) == -1) {
            op0870018c_0(p.m_8);
            lockStatus(&lock090cb950);
        }
    }
}

extern char lock090ce3c4 __asm__("d_09cf5e04");
extern const char file090ce3c4[] __asm__("s_099adcf4");
struct A090ce3c4 {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
};
struct C090ce3c4 {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void f(const A090ce3c4 &p) __asm__("FUN_090ce3c4");
};

void C090ce3c4::f(const A090ce3c4 &p)
{
    if (!this)
        hbAssertFailed(834, file090ce3c4);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock090ce3c4) == -1) {
        op0870018c_0(p.m_4);
        if (lockStatus(&lock090ce3c4) == -1) {
            op0870018c_0(p.m_8);
            if (lockStatus(&lock090ce3c4) == -1) {
                op0870018c_0(p.m_12);
                lockStatus(&lock090ce3c4);
            }
        }
    }
}

extern char lock090ce44c __asm__("d_09cf5e04");
extern const char file090ce44c[] __asm__("s_099adcf4");
struct A090ce44c {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
};
struct C090ce44c {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void f(const A090ce44c &p) __asm__("FUN_090ce44c");
};

void C090ce44c::f(const A090ce44c &p)
{
    if (!this)
        hbAssertFailed(915, file090ce44c);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock090ce44c) == -1) {
        op0870018c_0(p.m_4);
        if (lockStatus(&lock090ce44c) == -1) {
            op0870018c_0(p.m_8);
            if (lockStatus(&lock090ce44c) == -1) {
                op0870018c_0(p.m_12);
                if (lockStatus(&lock090ce44c) == -1) {
                    op0870018c_0(p.m_16);
                    lockStatus(&lock090ce44c);
                }
            }
        }
    }
}

extern char lock090dc9a0 __asm__("d_09cf5e04");
extern const char file090dc9a0[] __asm__("s_099b22c8");
struct A090dc9a0 {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
};
struct C090dc9a0 {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void f(const A090dc9a0 &p) __asm__("FUN_090dc9a0");
};

void C090dc9a0::f(const A090dc9a0 &p)
{
    if (!this)
        hbAssertFailed(1911, file090dc9a0);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock090dc9a0) == -1) {
        op0870018c_0(p.m_4);
        if (lockStatus(&lock090dc9a0) == -1) {
            op0870018c_0(p.m_8);
            if (lockStatus(&lock090dc9a0) == -1) {
                op0870018c_0(p.m_12);
                lockStatus(&lock090dc9a0);
            }
        }
    }
}

extern char lock090dca28 __asm__("d_09cf5e04");
extern const char file090dca28[] __asm__("s_099b22c8");
struct A090dca28 {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
};
struct C090dca28 {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void f(const A090dca28 &p) __asm__("FUN_090dca28");
};

void C090dca28::f(const A090dca28 &p)
{
    if (!this)
        hbAssertFailed(2213, file090dca28);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock090dca28) == -1) {
        op0870018c_0(p.m_4);
        if (lockStatus(&lock090dca28) == -1) {
            op0870018c_0(p.m_8);
            if (lockStatus(&lock090dca28) == -1) {
                op0870018c_0(p.m_12);
                lockStatus(&lock090dca28);
            }
        }
    }
}

extern char lock090dccc0 __asm__("d_09cf5e04");
extern const char file090dccc0[] __asm__("s_099b22c8");
struct A090dccc0 {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
};
struct C090dccc0 {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void f(const A090dccc0 &p) __asm__("FUN_090dccc0");
};

void C090dccc0::f(const A090dccc0 &p)
{
    if (!this)
        hbAssertFailed(2562, file090dccc0);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock090dccc0) == -1) {
        op0870018c_0(p.m_4);
        if (lockStatus(&lock090dccc0) == -1) {
            op0870018c_0(p.m_8);
            if (lockStatus(&lock090dccc0) == -1) {
                op0870018c_0(p.m_12);
                if (lockStatus(&lock090dccc0) == -1) {
                    op0870018c_0(p.m_16);
                    lockStatus(&lock090dccc0);
                }
            }
        }
    }
}

extern char lock090dd79c __asm__("d_09cf5e04");
extern const char file090dd79c[] __asm__("s_099b22c8");
struct A090dd79c {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
};
struct C090dd79c {
    void op08700344_0(int) __asm__("FUN_08700344");
    void op0870018c_1(int) __asm__("FUN_0870018c");
    void f(const A090dd79c &p) __asm__("FUN_090dd79c");
};

void C090dd79c::f(const A090dd79c &p)
{
    if (!this)
        hbAssertFailed(4496, file090dd79c);
    op08700344_0(p.m_0);
    if (lockStatus(&lock090dd79c) == -1) {
        op0870018c_1(p.m_4);
        if (lockStatus(&lock090dd79c) == -1) {
            op08700344_0(p.m_8);
            if (lockStatus(&lock090dd79c) == -1) {
                op0870018c_1(p.m_12);
                lockStatus(&lock090dd79c);
            }
        }
    }
}

extern char lock0910e510 __asm__("d_09cf5e04");
extern const char file0910e510[] __asm__("s_099c8f24");
struct A0910e510 {
    short m_0;
    char m_pad2[2];
    int m_4;
};
struct C0910e510 {
    void op08700200_0(int) __asm__("FUN_08700200");
    void op0870018c_1(int) __asm__("FUN_0870018c");
    void f(const A0910e510 &p) __asm__("FUN_0910e510");
};

void C0910e510::f(const A0910e510 &p)
{
    if (!this)
        hbAssertFailed(917, file0910e510);
    op08700200_0(p.m_0);
    if (lockStatus(&lock0910e510) == -1) {
        op0870018c_1(p.m_4);
        lockStatus(&lock0910e510);
    }
}

extern char lock0910e578 __asm__("d_09cf5e04");
extern const char file0910e578[] __asm__("s_099c8f24");
struct A0910e578 {
    int m_0;
    int m_4;
};
struct C0910e578 {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void f(const A0910e578 &p) __asm__("FUN_0910e578");
};

void C0910e578::f(const A0910e578 &p)
{
    if (!this)
        hbAssertFailed(962, file0910e578);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock0910e578) == -1) {
        op0870018c_0(p.m_4);
        lockStatus(&lock0910e578);
    }
}

