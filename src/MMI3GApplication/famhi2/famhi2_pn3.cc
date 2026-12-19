/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-delayed-branch */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

char *g08a85830(char *, int) __asm__("FUN_08a6c3e4");
char *h08a85830(char *, char *) __asm__("FUN_08b04d18");
char *f08a85830(char *self, int a) __asm__("FUN_08a85830");
char *f08a85830(char *self, int a)
{
    char *r = g08a85830(self, 16);
    if (!r)
        return 0;
    char *o = h08a85830(self, r);
    char *q = self;
    __asm__("" : "+r"(q));
    q += 16;
    char *s = o + *(short *)q;
    *(short *)s = 1;
    *(int *)(s + 4) = 2;
    *(short *)(s + 2) = 0;
    *(int *)(s + 12) = a;
    return r;
}

char *g08a85a10(char *, int) __asm__("FUN_08a6c3e4");
char *h08a85a10(char *, char *) __asm__("FUN_08b04d18");
char *f08a85a10(char *self, int a) __asm__("FUN_08a85a10");
char *f08a85a10(char *self, int a)
{
    char *r = g08a85a10(self, 16);
    if (!r)
        return 0;
    char *o = h08a85a10(self, r);
    char *q = self;
    __asm__("" : "+r"(q));
    q += 16;
    char *s = o + *(short *)q;
    *(short *)s = 3;
    *(int *)(s + 4) = 3;
    *(short *)(s + 2) = 0;
    *(int *)(s + 12) = a;
    return r;
}

char *g08a85a70(char *, int) __asm__("FUN_08a6c3e4");
char *h08a85a70(char *, char *) __asm__("FUN_08b04d18");
char *f08a85a70(char *self, int a) __asm__("FUN_08a85a70");
char *f08a85a70(char *self, int a)
{
    char *r = g08a85a70(self, 16);
    if (!r)
        return 0;
    char *o = h08a85a70(self, r);
    char *q = self;
    __asm__("" : "+r"(q));
    q += 16;
    char *s = o + *(short *)q;
    *(short *)s = 4;
    *(int *)(s + 4) = 3;
    *(short *)(s + 2) = 0;
    *(int *)(s + 12) = a;
    return r;
}
