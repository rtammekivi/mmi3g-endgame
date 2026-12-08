/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

void *opnew08968db8(unsigned) __asm__("FUN_0807e738");
void ctor08968db8(void *, char *, int, int) __asm__("FUN_0895e67c");
void tail08968db8(char *, void *) __asm__("FUN_0806ebec");
void f08968db8(char *self, int *a) __asm__("FUN_08968db8");
void f08968db8(char *self, int *a)
{
    char *p = (char *)opnew08968db8(124);
    if (p)
        ctor08968db8(p, (char *)a + 8, 517, a[0]);
    *(int *)(p + 40) = a[4 / 4];
    tail08968db8(self, p);
}

void *opnew089caf58(unsigned) __asm__("FUN_0807e738");
void ctor089caf58(void *, char *, int, int) __asm__("FUN_089cb88c");
void tail089caf58(char *, void *) __asm__("FUN_0806ebec");
void f089caf58(char *self, int *a) __asm__("FUN_089caf58");
void f089caf58(char *self, int *a)
{
    char *p = (char *)opnew089caf58(100);
    if (p)
        ctor089caf58(p, (char *)a + 8, 517, a[0]);
    *(int *)(p + 40) = a[4 / 4];
    tail089caf58(self, p);
}

void *opnew089edcf4(unsigned) __asm__("FUN_0807e738");
void ctor089edcf4(void *, char *, int, int) __asm__("FUN_089ef034");
void tail089edcf4(char *, void *) __asm__("FUN_0806ebec");
void f089edcf4(char *self, int *a) __asm__("FUN_089edcf4");
void f089edcf4(char *self, int *a)
{
    char *p = (char *)opnew089edcf4(76);
    if (p)
        ctor089edcf4(p, (char *)a + 8, 517, a[0]);
    *(int *)(p + 40) = a[4 / 4];
    tail089edcf4(self, p);
}
