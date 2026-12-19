/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

char *cpy083e3240(char *d, const char *s, unsigned n) __asm__("FUN_08049910");
void *set083e3240(void *d, int c, unsigned n) __asm__("FUN_0804b7cc");
void f083e3240(char *p, const char *s) __asm__("FUN_083e3240");
void f083e3240(char *p, const char *s)
{
    *(int *)p = 0x94fdb4c;
    *(int *)(p + 4) = 40;
    *(int *)(p + 248) = 0;
    cpy083e3240(p + 8, s, 24);
    set083e3240(p + 56, 0, 192);
}

char *cpy083e3284(char *d, const char *s, unsigned n) __asm__("FUN_08049910");
void *set083e3284(void *d, int c, unsigned n) __asm__("FUN_0804b7cc");
void f083e3284(char *p, const char *s) __asm__("FUN_083e3284");
void f083e3284(char *p, const char *s)
{
    *(int *)p = 0x94fdb4c;
    *(int *)(p + 4) = 24;
    *(int *)(p + 248) = 0;
    cpy083e3284(p + 8, s, 20);
    set083e3284(p + 56, 0, 192);
}

char *cpy083e32c8(char *d, const char *s, unsigned n) __asm__("FUN_08049910");
void *set083e32c8(void *d, int c, unsigned n) __asm__("FUN_0804b7cc");
void f083e32c8(char *p, const char *s) __asm__("FUN_083e32c8");
void f083e32c8(char *p, const char *s)
{
    *(int *)p = 0x94fdb4c;
    *(int *)(p + 4) = 23;
    *(int *)(p + 248) = 0;
    cpy083e32c8(p + 8, s, 20);
    set083e32c8(p + 56, 0, 192);
}
