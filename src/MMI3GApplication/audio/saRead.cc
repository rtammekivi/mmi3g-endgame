/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char lock __asm__("d_09cf5e04");

extern const char file090dcbe0[] __asm__("d_099b22c8");
struct A090dcbe0 {
    unsigned m_0;
    unsigned m_4;
};
struct C090dcbe0 {
    unsigned long long opL() __asm__("FUN_086ffaec");
    void f(A090dcbe0 &p) __asm__("FUN_090dcbe0");
};

void C090dcbe0::f(A090dcbe0 &p)
{
    if (!this)
        hbAssertFailed(2461, file090dcbe0);
    unsigned long long r0 = opL();
    if (lockStatus(&lock) == -1) {
        p.m_0 = r0;
        unsigned long long r1 = opL();
        if (lockStatus(&lock) == -1)
            p.m_4 = r1;
    }
}
