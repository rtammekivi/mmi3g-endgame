/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

int lbf08820278(char *, int *) __asm__("FUN_0881fee4");
char *at08820278(char *, int) __asm__("FUN_0881fe14");
int cmp08820278(char *, char *, int *) __asm__("FUN_0881fe5c");
void ins08820278(char *, int, int, int *) __asm__("FUN_08820110");
int f08820278(char *self, int *key) __asm__("FUN_08820278");
int f08820278(char *self, int *key)
{
    int r = 0;
    int i = lbf08820278(self, key);
    if (*(int *)(self + 20) || i >= *(int *)self || cmp08820278(self + 24, at08820278(self, i), key)) {
        ins08820278(self, i, 1, key);
        r = 1;
    }
    return r;
}

int lbf0896526c(char *, int *) __asm__("FUN_08965218");
char *at0896526c(char *, int) __asm__("FUN_08963148");
int cmp0896526c(char *, char *, int *) __asm__("FUN_08961cd4");
void ins0896526c(char *, int, int, int *) __asm__("FUN_08964e94");
int f0896526c(char *self, int *key) __asm__("FUN_0896526c");
int f0896526c(char *self, int *key)
{
    int r = 0;
    int i = lbf0896526c(self, key);
    if (*(int *)(self + 48) || i >= *(int *)self || cmp0896526c(self + 52, at0896526c(self, i), key)) {
        ins0896526c(self, i, 1, key);
        r = 1;
    }
    return r;
}

int lbf08966394(char *, int *) __asm__("FUN_08965884");
char *at08966394(char *, int) __asm__("FUN_08963ccc");
int cmp08966394(char *, char *, int *) __asm__("FUN_08965188");
void ins08966394(char *, int, int, int *) __asm__("FUN_0896622c");
int f08966394(char *self, int *key) __asm__("FUN_08966394");
int f08966394(char *self, int *key)
{
    int r = 0;
    int i = lbf08966394(self, key);
    if (*(int *)(self + 20) || i >= *(int *)self || cmp08966394(self + 24, at08966394(self, i), key)) {
        ins08966394(self, i, 1, key);
        r = 1;
    }
    return r;
}
