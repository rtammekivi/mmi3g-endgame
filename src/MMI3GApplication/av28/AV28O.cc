/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char lock090dfd2c __asm__("d_09cf5e04");
extern const char file090dfd2c[] __asm__("d_099b22c8");

struct E090dfd2c {
    int m_0;
};

struct L090dfd2c {
    int m_count;
    E090dfd2c &at(int) __asm__("FUN_090dfcf4");
};

struct A090dfd2c {
    unsigned short m_0;
    char m_pad2[2];
    L090dfd2c m_4;
};

struct C090dfd2c {
    void op0870018c_1(int) __asm__("FUN_0870018c");
    void opE(const E090dfd2c &) __asm__("FUN_090dd708");
    void f(A090dfd2c &p) __asm__("FUN_090dfd2c");
};

void C090dfd2c::f(A090dfd2c &p)
{
    if (!this)
        hbAssertFailed(4269, file090dfd2c);
    op0870018c_1(p.m_0);
    if (lockStatus(&lock090dfd2c) == -1) {
        int n = p.m_4.m_count;
        op0870018c_1(n);
        if (lockStatus(&lock090dfd2c) == -1) {
            for (int i = 0; i < n; i++) {
                opE(p.m_4.at(i));
                if (lockStatus(&lock090dfd2c) != -1)
                    break;
            }
        }
    }
}
