/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9V08409f6cC1ERKS_=0x0807d454 */
void hbAssertWarn(int line, const char *file) __asm__("FUN_08084d14");
extern const char file0840304c[] __asm__("s_09505fc4");
void f0840304c(int *self, int v) __asm__("FUN_0840304c");
void f0840304c(int *self, int v)
{
    if (self[1] && v != self[1])
        hbAssertWarn(274, file0840304c);
    else
        self[1] = v;
}

int f0840db2c(int, int a) __asm__("FUN_0840db2c");
int f0840db2c(int, int a)
{
    int r = 0;
    if (a != 0) {
        if (a == 1)
            r = 2;
    } else
        r = 1;
    return r;
}

struct V08409f6c {
    char b[64];
    V08409f6c(const V08409f6c &);
};
V08409f6c f08409f6c(char *self) __asm__("FUN_08409f6c");
V08409f6c f08409f6c(char *self) { return *(V08409f6c *)(self + 36); }
struct T08400ff0 {
    int pad[3];
    int x;
    int on() { return x != 0; }
    void start(int ms, int once) __asm__("FUN_08094afc");
};
void f08400ff0(char *self, int *a) __asm__("FUN_08400ff0");
void f08400ff0(char *self, int *a)
{
    int v = *a;
    *(int *)(self + 100) = v;
    T08400ff0 *t = (T08400ff0 *)(self + 84);
    if (t->on())
        t->start(v, 1);
}
