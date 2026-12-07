/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char fileA[] __asm__("s_09663148");

int g088363b4(char *p, char *self, int a, int b) __asm__("FUN_09125960");
int fwd088363b4(char *self, int a, int b) __asm__("FUN_088363b4");
int g08836438(char *p, char *self, int a, int b) __asm__("FUN_09125a38");
int fwd08836438(char *self, int a, int b) __asm__("FUN_08836438");
int g088364f8(char *p, char *self, int a, int b, int c) __asm__("FUN_09125b44");
int fwd088364f8(char *self, int a, int b, int c) __asm__("FUN_088364f8");
int g08836684(char *p, char *self, int a, int b, int c) __asm__("FUN_09125dc0");
int fwd08836684(char *self, int a, int b, int c) __asm__("FUN_08836684");

int fwd088363b4(char *self, int a, int b)
{
    register int aa __asm__("r6") = a;
    register int bb __asm__("r7") = b;
    char *p = *(char **)(self + 20);
    if (p)
        return g088363b4(p, self, aa, bb);
    hbAssertFailed(924, fileA);
    return 0;
}

int fwd08836438(char *self, int a, int b)
{
    register int aa __asm__("r6") = a;
    register int bb __asm__("r7") = b;
    char *p = *(char **)(self + 20);
    if (p)
        return g08836438(p, self, aa, bb);
    hbAssertFailed(956, fileA);
    return 0;
}

int fwd088364f8(char *self, int a, int b, int c)
{
    register char *s3 __asm__("r3") = self;
    register int a1 __asm__("r1") = a;
    register int b2 __asm__("r2") = b;
    __asm__("" : "+r"(s3));
    char *p = *(char **)(self + 20);
    if (p)
        return g088364f8(p, s3, a1, b2, c);
    hbAssertFailed(999, fileA);
    return 0;
}

int fwd08836684(char *self, int a, int b, int c)
{
    register char *s3 __asm__("r3") = self;
    register int a1 __asm__("r1") = a;
    register int b2 __asm__("r2") = b;
    __asm__("" : "+r"(s3));
    char *p = *(char **)(self + 20);
    if (p)
        return g08836684(p, s3, a1, b2, c);
    hbAssertFailed(1149, fileA);
    return 0;
}
