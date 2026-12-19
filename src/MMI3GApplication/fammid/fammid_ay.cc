/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

char *cpy083e330c(char *d, const char *s, unsigned n) __asm__("FUN_08049910");
void *set083e330c(void *d, int c, unsigned n) __asm__("FUN_0804b7cc");
void f083e330c(char *p, int b, const char *s) __asm__("FUN_083e330c");
void f083e330c(char *p, int b, const char *s)
{
    *(int *)p = 0x94fdb4c;
    *(int *)(p + 4) = b;
    *(int *)(p + 248) = 0;
    cpy083e330c(p + 8, s, 24);
    set083e330c(p + 56, 0, 192);
}

char *cpy083e3350(char *d, const char *s, unsigned n) __asm__("FUN_08049910");
void *set083e3350(void *d, int c, unsigned n) __asm__("FUN_0804b7cc");
void f083e3350(char *p, int b, const char *s) __asm__("FUN_083e3350");
void f083e3350(char *p, int b, const char *s)
{
    *(int *)p = 0x94fdb4c;
    *(int *)(p + 4) = b;
    *(int *)(p + 248) = 0;
    cpy083e3350(p + 8, s, 40);
    set083e3350(p + 56, 0, 192);
}
