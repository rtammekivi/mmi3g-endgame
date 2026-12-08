/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:     _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

void *opnew087092e0(unsigned) __asm__("FUN_0807e738");
void ctor087092e0(void *, char *, int, int) __asm__("FUN_087151c4");
void tail087092e0(char *, void *) __asm__("FUN_0806ebec");
void f087092e0(char *self, int *a) __asm__("FUN_087092e0");
void f087092e0(char *self, int *a)
{
    char *p = (char *)opnew087092e0(2628);
    if (p)
        ctor087092e0(p, (char *)a + 8, 517, a[0]);
    *(int *)(p + 40) = a[4 / 4];
    tail087092e0(self, p);
}

void *opnew0871f9cc(unsigned) __asm__("FUN_0807e738");
void ctor0871f9cc(void *, char *, int, int) __asm__("FUN_08721f20");
void tail0871f9cc(char *, void *) __asm__("FUN_0806ebec");
void f0871f9cc(char *self, int *a) __asm__("FUN_0871f9cc");
void f0871f9cc(char *self, int *a)
{
    char *p = (char *)opnew0871f9cc(256);
    if (p)
        ctor0871f9cc(p, (char *)a + 8, 517, a[0]);
    *(int *)(p + 40) = a[4 / 4];
    tail0871f9cc(self, p);
}

void *opnew087230dc(unsigned) __asm__("FUN_0807e738");
void ctor087230dc(void *, char *, int, int) __asm__("FUN_087249e8");
void tail087230dc(char *, void *) __asm__("FUN_0806ebec");
void f087230dc(char *self, int *a) __asm__("FUN_087230dc");
void f087230dc(char *self, int *a)
{
    char *p = (char *)opnew087230dc(212);
    if (p)
        ctor087230dc(p, (char *)a + 8, 517, a[0]);
    *(int *)(p + 40) = a[4 / 4];
    tail087230dc(self, p);
}

void *opnew08729308(unsigned) __asm__("FUN_0807e738");
void ctor08729308(void *, char *, int, int) __asm__("FUN_0872d504");
void tail08729308(char *, void *) __asm__("FUN_0806ebec");
void f08729308(char *self, int *a) __asm__("FUN_08729308");
void f08729308(char *self, int *a)
{
    char *p = (char *)opnew08729308(396);
    if (p)
        ctor08729308(p, (char *)a + 8, 517, a[0]);
    *(int *)(p + 40) = a[4 / 4];
    tail08729308(self, p);
}
