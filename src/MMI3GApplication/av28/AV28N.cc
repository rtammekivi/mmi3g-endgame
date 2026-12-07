/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char lock090df9bc __asm__("d_09cf5e04");
extern const char file090df9bc[] __asm__("d_099b22c8");

struct L090df9bc {
    int m_count;
    char &at(int) __asm__("FUN_08085ec0");
};

struct C090df9bc {
    void op0870018c_1(int) __asm__("FUN_0870018c");
    void op08700200_0(short) __asm__("FUN_08700200");
    void f(L090df9bc &p) __asm__("FUN_090df9bc");
};

void C090df9bc::f(L090df9bc &p)
{
    if (!this)
        hbAssertFailed(2889, file090df9bc);
    int n = p.m_count;
    op0870018c_1(n);
    if (lockStatus(&lock090df9bc) == -1) {
        for (int i = 0; i < n; i++) {
            const short &r = (unsigned char)p.at(i);
            op08700200_0(r);
            if (lockStatus(&lock090df9bc) != -1)
                break;
        }
    }
}
