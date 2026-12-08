/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char lock090dfc54 __asm__("d_09cf5e04");
extern const char file090dfc54[] __asm__("s_099b22c8");

struct C090dfc54 {
    void op0870018c_c(int) __asm__("FUN_0870018c");
    void op090dca28_p(char *) __asm__("FUN_090dca28");
    void op090dfafc_p(char *) __asm__("FUN_090dfafc");
    void f(char *p) __asm__("FUN_090dfc54");
};

void C090dfc54::f(char *p)
{
    if (!this)
        hbAssertFailed(2295, file090dfc54);
    op090dfafc_p(p);
    if (lockStatus(&lock090dfc54) == -1) {
        op090dfafc_p(p + 72);
        if (lockStatus(&lock090dfc54) == -1) {
            op0870018c_c(*(int *)(p + 144));
            if (lockStatus(&lock090dfc54) == -1) {
                op090dca28_p(p + 148);
                lockStatus(&lock090dfc54);
            }
        }
    }
}

