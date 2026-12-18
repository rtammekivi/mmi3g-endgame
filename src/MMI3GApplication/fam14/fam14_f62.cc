/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

void *opnew080ef808(unsigned) __asm__("FUN_0807e738");
void ctor080ef808(void *, char *, int, int) __asm__("FUN_080f0be0");
void tail080ef808(char *, void *) __asm__("FUN_0806ebec");
void f080ef808(char *self, int *a) __asm__("FUN_080ef808");
void f080ef808(char *self, int *a)
{
    char *p = (char *)opnew080ef808(100);
    if (p)
        ctor080ef808(p, (char *)a + 8, 517, a[0]);
    *(int *)(p + 40) = a[4 / 4];
    tail080ef808(self, p);
}

void *opnew0832e8fc(unsigned) __asm__("FUN_0807e738");
void ctor0832e8fc(void *, char *, int, int) __asm__("FUN_0832f7d8");
void tail0832e8fc(char *, void *) __asm__("FUN_0806ebec");
void f0832e8fc(char *self, int *a) __asm__("FUN_0832e8fc");
void f0832e8fc(char *self, int *a)
{
    char *p = (char *)opnew0832e8fc(80);
    if (p)
        ctor0832e8fc(p, (char *)a + 8, 517, a[0]);
    *(int *)(p + 40) = a[4 / 4];
    tail0832e8fc(self, p);
}

void *opnew083301dc(unsigned) __asm__("FUN_0807e738");
void ctor083301dc(void *, char *, int, int) __asm__("FUN_08330dbc");
void tail083301dc(char *, void *) __asm__("FUN_0806ebec");
void f083301dc(char *self, int *a) __asm__("FUN_083301dc");
void f083301dc(char *self, int *a)
{
    char *p = (char *)opnew083301dc(68);
    if (p)
        ctor083301dc(p, (char *)a + 8, 517, a[0]);
    *(int *)(p + 40) = a[4 / 4];
    tail083301dc(self, p);
}
