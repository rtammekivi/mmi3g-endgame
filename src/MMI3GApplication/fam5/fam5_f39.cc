/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:     _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

void *opnew08703588(unsigned) __asm__("FUN_0807e738");
void ctor08703588(void *, char *, int, int) __asm__("FUN_087038a0");
void *f08703588(char *, char *) __asm__("FUN_08703588");
void *f08703588(char *, char *a)
{
    void *p = opnew08703588(60);
    if (p)
        ctor08703588(p, a + 8, 514, *(int *)a);
    return p;
}

void *opnew0870557c(unsigned) __asm__("FUN_0807e738");
void ctor0870557c(void *, char *, int, int) __asm__("FUN_087062b0");
void *f0870557c(char *, char *) __asm__("FUN_0870557c");
void *f0870557c(char *, char *a)
{
    void *p = opnew0870557c(68);
    if (p)
        ctor0870557c(p, a + 8, 514, *(int *)a);
    return p;
}

void *opnew08707c50(unsigned) __asm__("FUN_0807e738");
void ctor08707c50(void *, char *, int, int) __asm__("FUN_08708b58");
void *f08707c50(char *, char *) __asm__("FUN_08707c50");
void *f08707c50(char *, char *a)
{
    void *p = opnew08707c50(80);
    if (p)
        ctor08707c50(p, a + 8, 514, *(int *)a);
    return p;
}

void *opnew0876a798(unsigned) __asm__("FUN_0807e738");
void ctor0876a798(void *, char *, int, int) __asm__("FUN_0876c84c");
void *f0876a798(char *, char *) __asm__("FUN_0876a798");
void *f0876a798(char *, char *a)
{
    void *p = opnew0876a798(112);
    if (p)
        ctor0876a798(p, a + 8, 514, *(int *)a);
    return p;
}
