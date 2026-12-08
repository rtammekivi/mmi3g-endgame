/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN1WD1Ev=0x08609ae0 */

struct W {
    ~W();
    char m_[12];
};

struct L0860be74 {
    char m_[200];
};

extern int flag0860be74 __asm__("d_09a3841c");
extern const char s0860be74a[] __asm__("s_095a7a68");
extern const char s0860be74b[] __asm__("s_095a7a70");
void a0860be74(L0860be74 *l) __asm__("FUN_086e6200");
W make0860be74(char *self) __asm__("FUN_0860a170");
int run0860be74(L0860be74 *l, W *w, int z) __asm__("FUN_086e732c");
int get0860be74() __asm__("FUN_0807a430");
void log0860be74(int o, int level, const char *s, int z) __asm__("FUN_0807b40c");
void e0860be74(L0860be74 *l) __asm__("FUN_086e6554");

void f0860be74(char *self, int a, int b) __asm__("FUN_0860be74");
void f0860be74(char *self, int a, int b)
{
    if (flag0860be74)
        return;
    L0860be74 l;
    a0860be74(&l);
    int ok = 0;
    {
        W w = make0860be74(self);
        if (run0860be74(&l, &w, 0) || a)
            ok = 1;
    }
    if (ok) {
        int o = get0860be74();
        if (b)
            log0860be74(o, 2, s0860be74a, 1);
        else
            log0860be74(o, 2, s0860be74b, 1);
    }
    e0860be74(&l);
}
