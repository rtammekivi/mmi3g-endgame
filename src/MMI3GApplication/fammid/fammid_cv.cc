/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

void lk0828189c(void *m) __asm__("FUN_08235d80");
void ul0828189c(void *m, int line) __asm__("FUN_08235cfc");
void *ctx0828189c() __asm__("FUN_08281560");
char *find0828189c(void *c, int k) __asm__("FUN_08281800");
void cp0828189c(char *d, const char *s, int n) __asm__("FUN_08281584");
extern char m0828189c[] __asm__("d_09437b34");
int f0828189c(int *p, char *out) __asm__("FUN_0828189c");
int f0828189c(int *p, char *out)
{
    if (!p)
        return -1;
    lk0828189c(m0828189c);
    char *x = find0828189c(ctx0828189c(), *p);
    if (!x) {
        *out = 0;
    } else {
        cp0828189c(out, x + 4, 3);
        out[3] = 0;
    }
    ul0828189c(m0828189c, 461);
    return 0;
}

void lk08281914(void *m) __asm__("FUN_08235d80");
void ul08281914(void *m, int line) __asm__("FUN_08235cfc");
void *ctx08281914() __asm__("FUN_08281560");
char *find08281914(void *c, int k) __asm__("FUN_08281800");
void cp08281914(char *d, const char *s, int n) __asm__("FUN_08281584");
extern char m08281914[] __asm__("d_09437b60");
int f08281914(int *p, char *out) __asm__("FUN_08281914");
int f08281914(int *p, char *out)
{
    if (!p)
        return -1;
    lk08281914(m08281914);
    char *x = find08281914(ctx08281914(), *p);
    if (!x) {
        *out = 0;
    } else {
        cp08281914(out, x + 2, 2);
        out[2] = 0;
    }
    ul08281914(m08281914, 437);
    return 0;
}
