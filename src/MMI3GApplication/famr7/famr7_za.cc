/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

void g08f35378(char *) __asm__("FUN_093875f4");
void w08f35378(char *, int, int) __asm__("FUN_08f33a5c");
void e08f35378(char *) __asm__("FUN_08f33a3c");
void f08f35378(char *s) __asm__("FUN_08f35378");
void f08f35378(char *s)
{
    g08f35378(s);
    if (**(int **)(s + 32) == 0)
        w08f35378(s, 2, 4);
    else {
        w08f35378(s, 1, 4);
        w08f35378(s, **(int **)(s + 32), 32);
    }
    e08f35378(s);
}

void g08f35428(char *) __asm__("FUN_093875f4");
void w08f35428(char *, int, int) __asm__("FUN_08f33a5c");
void e08f35428(char *) __asm__("FUN_08f33a3c");
void f08f35428(char *s) __asm__("FUN_08f35428");
void f08f35428(char *s)
{
    g08f35428(s);
    if (**(int **)(s + 32) == 0)
        w08f35428(s, 2, 4);
    else {
        w08f35428(s, 1, 4);
        w08f35428(s, **(int **)(s + 32), 32);
    }
    e08f35428(s);
}
