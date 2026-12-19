/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

extern char k1083dff18[] __asm__("d_09cda708");
extern char k2083dff18[] __asm__("d_09cda6f8");
extern char *gp083dff18 __asm__("d_09cda2d0");
void get083dff18(void *a, void *b, int *v) __asm__("FUN_0807c07c");
void *find083dff18(char *k) __asm__("FUN_0845bd9c");
void set083dff18(void *x, const long long *v) __asm__("FUN_0845bf6c");
void rel083dff18(void *x) __asm__("FUN_0845bdc8");
int f083dff18() __asm__("FUN_083dff18");
int f083dff18()
{
    int v = 0;
    get083dff18(k1083dff18, k2083dff18, &v);
    void *x = find083dff18(gp083dff18 + 17);
    if (x) {
        long long t = v;
        set083dff18(x, &t);
        rel083dff18(x);
    }
    return 0;
}

extern char k1083e0388[] __asm__("d_09cda54c");
extern char k2083e0388[] __asm__("d_09cda53c");
extern char *gp083e0388 __asm__("d_09cda2d0");
void get083e0388(void *a, void *b, int *v) __asm__("FUN_0807c07c");
void *find083e0388(char *k) __asm__("FUN_0845bd9c");
void set083e0388(void *x, const long long *v) __asm__("FUN_0845c060");
void rel083e0388(void *x) __asm__("FUN_0845bdc8");
int f083e0388() __asm__("FUN_083e0388");
int f083e0388()
{
    int v = 0;
    get083e0388(k1083e0388, k2083e0388, &v);
    void *x = find083e0388(gp083e0388 + 17);
    if (x) {
        long long t = v;
        set083e0388(x, &t);
        rel083e0388(x);
    }
    return 0;
}

extern char k1083e0490[] __asm__("d_09cda4e4");
extern char k2083e0490[] __asm__("d_09cda4d4");
extern char *gp083e0490 __asm__("d_09cda2d0");
void get083e0490(void *a, void *b, int *v) __asm__("FUN_0807c07c");
void *find083e0490(char *k) __asm__("FUN_0845bd9c");
void set083e0490(void *x, const long long *v) __asm__("FUN_0845c200");
void rel083e0490(void *x) __asm__("FUN_0845bdc8");
int f083e0490() __asm__("FUN_083e0490");
int f083e0490()
{
    int v = 0;
    get083e0490(k1083e0490, k2083e0490, &v);
    void *x = find083e0490(gp083e0490 + 17);
    if (x) {
        long long t = v;
        set083e0490(x, &t);
        rel083e0490(x);
    }
    return 0;
}
