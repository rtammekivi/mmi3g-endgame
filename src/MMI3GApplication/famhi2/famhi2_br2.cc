/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-delayed-branch */
/* asmtree-syms:       _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

extern char d_0977b0e0[];
char *h08ad0db4(char *, char *) __asm__("FUN_08b04d18");

char *f08ad0db4(char *self, char *k) __asm__("FUN_08ad0db4");
char *f08ad0db4(char *self, char *k)
{
    char *o = h08ad0db4(self, k);
    char *q = self;
    __asm__("" : "+r"(q));
    q += 16;
    char *p = o + *(short *)q;
    __asm__("" : "+r"(p));
    char *e = *(char **)(p + 56);
    if (!e)
        return d_0977b0e0;
    self += 216;
    return h08ad0db4(self, e) + *(short *)(self + 16);
}

extern char d_0977afe4[];
char *h08ad0ec8(char *, char *) __asm__("FUN_08b04d18");

char *f08ad0ec8(char *self, char *k) __asm__("FUN_08ad0ec8");
char *f08ad0ec8(char *self, char *k)
{
    char *o = h08ad0ec8(self, k);
    char *q = self;
    __asm__("" : "+r"(q));
    q += 16;
    char *p = o + *(short *)q;
    __asm__("" : "+r"(p));
    char *e = *(char **)(p + 8);
    if (!e)
        return d_0977afe4;
    self += 216;
    return h08ad0ec8(self, e) + *(short *)(self + 16);
}

extern char d_0977b068[];
char *h08ad0fdc(char *, char *) __asm__("FUN_08b04d18");

char *f08ad0fdc(char *self, char *k) __asm__("FUN_08ad0fdc");
char *f08ad0fdc(char *self, char *k)
{
    char *o = h08ad0fdc(self, k);
    char *q = self;
    __asm__("" : "+r"(q));
    q += 16;
    char *p = o + *(short *)q;
    __asm__("" : "+r"(p));
    char *e = *(char **)(p + 60);
    if (!e)
        return d_0977b068;
    self += 216;
    return h08ad0fdc(self, e) + *(short *)(self + 16);
}

extern char d_0977af74[];
char *h08ad10f0(char *, char *) __asm__("FUN_08b04d18");

char *f08ad10f0(char *self, char *k) __asm__("FUN_08ad10f0");
char *f08ad10f0(char *self, char *k)
{
    char *o = h08ad10f0(self, k);
    char *q = self;
    __asm__("" : "+r"(q));
    q += 16;
    char *p = o + *(short *)q;
    __asm__("" : "+r"(p));
    char *e = *(char **)(p + 24);
    if (!e)
        return d_0977af74;
    self += 216;
    return h08ad10f0(self, e) + *(short *)(self + 16);
}

extern char d_0977af40[];
char *h08ad1204(char *, char *) __asm__("FUN_08b04d18");

char *f08ad1204(char *self, char *k) __asm__("FUN_08ad1204");
char *f08ad1204(char *self, char *k)
{
    char *o = h08ad1204(self, k);
    char *q = self;
    __asm__("" : "+r"(q));
    q += 16;
    char *p = o + *(short *)q;
    __asm__("" : "+r"(p));
    char *e = *(char **)(p + 56);
    if (!e)
        return d_0977af40;
    self += 216;
    return h08ad1204(self, e) + *(short *)(self + 16);
}

extern char d_0977aedc[];
char *h08ad1318(char *, char *) __asm__("FUN_08b04d18");

char *f08ad1318(char *self, char *k) __asm__("FUN_08ad1318");
char *f08ad1318(char *self, char *k)
{
    char *o = h08ad1318(self, k);
    char *q = self;
    __asm__("" : "+r"(q));
    q += 16;
    char *p = o + *(short *)q;
    __asm__("" : "+r"(p));
    char *e = *(char **)(p + 60);
    if (!e)
        return d_0977aedc;
    self += 216;
    return h08ad1318(self, e) + *(short *)(self + 16);
}
