/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-delayed-branch */
/* asmtree-syms:       _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

extern char d_0977b0e0[];
char *h08ad0d08(char *, char *) __asm__("FUN_08b04d18");
char *h208ad0d08(char *, char *, int) __asm__("FUN_08b04cc8");
char *f08ad0d08(char *self, char *k) __asm__("FUN_08ad0d08");
char *f08ad0d08(char *self, char *k)
{
    char *o = h08ad0d08(self, k);
    char *q = self;
    __asm__("" : "+r"(q));
    q += 16;
    char *p = o + *(short *)q;
    __asm__("" : "+r"(p));
    char *e = *(char **)(p + 56);
    if (!e)
        return d_0977b0e0;
    self += 216;
    return h208ad0d08(self, e, 0) + *(short *)(self + 16);
}

extern char d_0977afe4[];
char *h08ad0e1c(char *, char *) __asm__("FUN_08b04d18");
char *h208ad0e1c(char *, char *, int) __asm__("FUN_08b04cc8");
char *f08ad0e1c(char *self, char *k) __asm__("FUN_08ad0e1c");
char *f08ad0e1c(char *self, char *k)
{
    char *o = h08ad0e1c(self, k);
    char *q = self;
    __asm__("" : "+r"(q));
    q += 16;
    char *p = o + *(short *)q;
    __asm__("" : "+r"(p));
    char *e = *(char **)(p + 8);
    if (!e)
        return d_0977afe4;
    self += 216;
    return h208ad0e1c(self, e, 0) + *(short *)(self + 16);
}

extern char d_0977b068[];
char *h08ad0f30(char *, char *) __asm__("FUN_08b04d18");
char *h208ad0f30(char *, char *, int) __asm__("FUN_08b04cc8");
char *f08ad0f30(char *self, char *k) __asm__("FUN_08ad0f30");
char *f08ad0f30(char *self, char *k)
{
    char *o = h08ad0f30(self, k);
    char *q = self;
    __asm__("" : "+r"(q));
    q += 16;
    char *p = o + *(short *)q;
    __asm__("" : "+r"(p));
    char *e = *(char **)(p + 60);
    if (!e)
        return d_0977b068;
    self += 216;
    return h208ad0f30(self, e, 0) + *(short *)(self + 16);
}

extern char d_0977af74[];
char *h08ad1044(char *, char *) __asm__("FUN_08b04d18");
char *h208ad1044(char *, char *, int) __asm__("FUN_08b04cc8");
char *f08ad1044(char *self, char *k) __asm__("FUN_08ad1044");
char *f08ad1044(char *self, char *k)
{
    char *o = h08ad1044(self, k);
    char *q = self;
    __asm__("" : "+r"(q));
    q += 16;
    char *p = o + *(short *)q;
    __asm__("" : "+r"(p));
    char *e = *(char **)(p + 24);
    if (!e)
        return d_0977af74;
    self += 216;
    return h208ad1044(self, e, 0) + *(short *)(self + 16);
}

extern char d_0977af40[];
char *h08ad1158(char *, char *) __asm__("FUN_08b04d18");
char *h208ad1158(char *, char *, int) __asm__("FUN_08b04cc8");
char *f08ad1158(char *self, char *k) __asm__("FUN_08ad1158");
char *f08ad1158(char *self, char *k)
{
    char *o = h08ad1158(self, k);
    char *q = self;
    __asm__("" : "+r"(q));
    q += 16;
    char *p = o + *(short *)q;
    __asm__("" : "+r"(p));
    char *e = *(char **)(p + 56);
    if (!e)
        return d_0977af40;
    self += 216;
    return h208ad1158(self, e, 0) + *(short *)(self + 16);
}

extern char d_0977aedc[];
char *h08ad126c(char *, char *) __asm__("FUN_08b04d18");
char *h208ad126c(char *, char *, int) __asm__("FUN_08b04cc8");
char *f08ad126c(char *self, char *k) __asm__("FUN_08ad126c");
char *f08ad126c(char *self, char *k)
{
    char *o = h08ad126c(self, k);
    char *q = self;
    __asm__("" : "+r"(q));
    q += 16;
    char *p = o + *(short *)q;
    __asm__("" : "+r"(p));
    char *e = *(char **)(p + 60);
    if (!e)
        return d_0977aedc;
    self += 216;
    return h208ad126c(self, e, 0) + *(short *)(self + 16);
}
