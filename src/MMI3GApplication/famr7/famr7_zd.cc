/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

void *h08fd6500(char *, int) __asm__("FUN_08fd6378");
int g08fd6500(void *) __asm__("FUN_08fd5d6c");
int f08fd6500(char *s) __asm__("FUN_08fd6500");
int f08fd6500(char *s)
{
    int sum = 0;
    char *l = s + 8;
    for (unsigned short i = 0; i != *(unsigned *)(s + 8); i++)
        sum += g08fd6500(h08fd6500(l, i));
    return sum;
}

void *h08fd6558(char *, int) __asm__("FUN_08fd6378");
int g08fd6558(void *) __asm__("FUN_08fd5d14");
int f08fd6558(char *s) __asm__("FUN_08fd6558");
int f08fd6558(char *s)
{
    int sum = 0;
    char *l = s + 8;
    for (unsigned short i = 0; i != *(unsigned *)(s + 8); i++)
        sum += g08fd6558(h08fd6558(l, i));
    return sum;
}
