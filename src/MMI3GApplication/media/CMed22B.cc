/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

extern const char s0877f3fc[] __asm__("s_095ede80");

struct Dev0877f3fc {
    void apply(const int *a, const int *b) __asm__("FUN_08390ab4");
};

Dev0877f3fc *get0877f3fc(const char *s) __asm__("FUN_0839075c");

int f0877f3fc(int a) __asm__("FUN_0877f3fc");
int f0877f3fc(int a)
{
    Dev0877f3fc *d = get0877f3fc(s0877f3fc);
    switch (a) {
    case 0: {
        int k = 24;
        int v = a;
        d->apply(&k, &v);
        break;
    }
    case 1: {
        int k = 17;
        int v = 0;
        d->apply(&k, &v);
        break;
    }
    case 2: {
        int k = 50;
        int v = 5;
        d->apply(&k, &v);
        break;
    }
    }
    return 0;
}
