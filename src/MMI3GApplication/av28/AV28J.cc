/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char lock090e0130 __asm__("d_09cf5e04");
extern const char file090e0130[] __asm__("s_099b22c8");

struct X090e0130 {
    char m_pad[8];
};

struct A090e0130 {
    char m_pad[104];
    X090e0130 m_104;
    int m_112;
};

struct C090e0130 {
    void op090dfe88(const A090e0130 &) __asm__("FUN_090dfe88");
    void op090dcc54(const X090e0130 &) __asm__("FUN_090dcc54");
    void op0870018c(int) __asm__("FUN_0870018c");
    void f(const A090e0130 &p) __asm__("FUN_090e0130");
};

void C090e0130::f(const A090e0130 &p)
{
    if (!this)
        hbAssertFailed(3350, file090e0130);
    op090dfe88(p);
    if (lockStatus(&lock090e0130) == -1) {
        op090dcc54(p.m_104);
        if (lockStatus(&lock090e0130) == -1) {
            op0870018c(p.m_112);
            lockStatus(&lock090e0130);
        }
    }
}
