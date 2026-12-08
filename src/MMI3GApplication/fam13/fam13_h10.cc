/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sBuf[] __asm__("s_095d58f8");
short f08700474(char *self, int i) __asm__("FUN_08700474");
short f08700474(char *self, int i)
{
    if (i > *(int *)(self + 8) - 2)
        hbAssertFailed(238, sBuf);
    unsigned char *d = *(unsigned char **)(self + 16);
    return (short)((d[i] << 8) | d[i + 1]);
}

int c08701638(char *) __asm__("FUN_087015cc");
int b08701638(char *) __asm__("FUN_08700428");
int d08701638(char *) __asm__("FUN_086fcee4");
int f08701638(char *self) __asm__("FUN_08701638");
int f08701638(char *self)
{
    int r;
    if (c08701638(self))
        r = b08701638(self);
    else {
        int x = b08701638(self);
        int y = d08701638(self);
        r = x - y - 2;
    }
    return r;
}

int b08700ccc(char *) __asm__("FUN_08700428");
int d08700ccc(char *) __asm__("FUN_086fcee4");
int f08700ccc(char *self) __asm__("FUN_08700ccc");
int f08700ccc(char *self)
{
    int r;
    if (*(int *)(self + 64 + 8) > 199) {
        int x = b08700ccc(self);
        int y = d08700ccc(self);
        r = x - y;
    } else
        r = b08700ccc(self);
    return r;
}

void g087003cc(char *, int) __asm__("FUN_086ffd14");
int m087003cc(char *, const void *, int) __asm__("FUN_08049910");
void f087003cc(char *self, const void *src, int n) __asm__("FUN_087003cc");
void f087003cc(char *self, const void *src, int n)
{
    int e = *(int *)(self + 8) + n;
    if (e > *(int *)(self + 4))
        g087003cc(self, e);
    m087003cc(*(char **)(self + 16) + *(int *)(self + 8), src, n);
    *(int *)(self + 8) = *(int *)(self + 8) + n;
}

void g08700200(char *, int) __asm__("FUN_086fff0c");
int h08700200(char *) __asm__("FUN_086fb6d4");
extern char o08700200[] __asm__("d_09cf5e04");
void f08700200(char *self, unsigned short v) __asm__("FUN_08700200");
void f08700200(char *self, unsigned short v)
{
    if (*(int *)(self + 12) > *(int *)(self + 8) - 2) {
        g08700200(self, 2);
        if (h08700200(o08700200) != -1)
            return;
        *(int *)(self + 8) = *(int *)(self + 8) + 2;
    }
    int p = *(int *)(self + 12);
    (*(unsigned char **)(self + 16))[p++] = v >> 8;
    (*(unsigned char **)(self + 16))[p++] = v;
    *(int *)(self + 12) = p;
}
