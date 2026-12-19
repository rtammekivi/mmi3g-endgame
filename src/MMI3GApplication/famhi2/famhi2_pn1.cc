/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-delayed-branch */
/* asmtree-syms:      _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

extern char d_0977aebc[];
char *g08acf824(char *, int) __asm__("FUN_08a6c3e4");
char *h08acf824(char *, char *) __asm__("FUN_08b04d18");
char *f08acf824(char *self) __asm__("FUN_08acf824");
char *f08acf824(char *self)
{
    char *r = g08acf824(self, 4);
    if (r) {
        char *o = h08acf824(self, r);
        char *q = self;
        __asm__("" : "+r"(q));
        q += 16;
        *(const void **)(o + *(short *)q) = d_0977aebc;
    }
    __asm__("" : "+r"(r));
    return r;
}

extern char d_0977ae6c[];
char *g08acfbb0(char *, int) __asm__("FUN_08a6c3e4");
char *h08acfbb0(char *, char *) __asm__("FUN_08b04d18");
char *f08acfbb0(char *self) __asm__("FUN_08acfbb0");
char *f08acfbb0(char *self)
{
    char *r = g08acfbb0(self, 4);
    if (r) {
        char *o = h08acfbb0(self, r);
        char *q = self;
        __asm__("" : "+r"(q));
        q += 16;
        *(const void **)(o + *(short *)q) = d_0977ae6c;
    }
    __asm__("" : "+r"(r));
    return r;
}

extern char d_0977ad8c[];
char *g08ad0500(char *, int) __asm__("FUN_08a6c3e4");
char *h08ad0500(char *, char *) __asm__("FUN_08b04d18");
char *f08ad0500(char *self) __asm__("FUN_08ad0500");
char *f08ad0500(char *self)
{
    char *r = g08ad0500(self, 28);
    if (r) {
        char *o = h08ad0500(self, r);
        char *q = self;
        __asm__("" : "+r"(q));
        q += 16;
        *(const void **)(o + *(short *)q) = d_0977ad8c;
    }
    __asm__("" : "+r"(r));
    return r;
}

extern char d_0977ad1c[];
char *g08ad0b94(char *, int) __asm__("FUN_08a6c3e4");
char *h08ad0b94(char *, char *) __asm__("FUN_08b04d18");
char *f08ad0b94(char *self) __asm__("FUN_08ad0b94");
char *f08ad0b94(char *self)
{
    char *r = g08ad0b94(self, 4);
    if (r) {
        char *o = h08ad0b94(self, r);
        char *q = self;
        __asm__("" : "+r"(q));
        q += 16;
        *(const void **)(o + *(short *)q) = d_0977ad1c;
    }
    __asm__("" : "+r"(r));
    return r;
}

extern char d_0977ad04[];
char *g08ad0cbc(char *, int) __asm__("FUN_08a6c3e4");
char *h08ad0cbc(char *, char *) __asm__("FUN_08b04d18");
char *f08ad0cbc(char *self) __asm__("FUN_08ad0cbc");
char *f08ad0cbc(char *self)
{
    char *r = g08ad0cbc(self, 4);
    if (r) {
        char *o = h08ad0cbc(self, r);
        char *q = self;
        __asm__("" : "+r"(q));
        q += 16;
        *(const void **)(o + *(short *)q) = d_0977ad04;
    }
    __asm__("" : "+r"(r));
    return r;
}
