/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

void *nw093a7110(unsigned) __asm__("FUN_0807e738");
void ct093a7110(void *, char *, int, int, int) __asm__("FUN_093b6680");
void ad093a7110(char *, void *) __asm__("FUN_093a5d78");
void *f093a7110(char *self, int a, int b) __asm__("FUN_093a7110");
void *f093a7110(char *self, int a, int b)
{
    int k = *(int *)(self + 16) + 17;
    void *r = nw093a7110(52);
    if (r)
        ct093a7110(r, self, a, b, k);
    ad093a7110(self, r);
    return r;
}

void *nw093a7500(unsigned) __asm__("FUN_0807e738");
void ct093a7500(void *, char *, int, int, int) __asm__("FUN_093afeb8");
void ad093a7500(char *, void *) __asm__("FUN_093a5d78");
void *f093a7500(char *self, int a, int b) __asm__("FUN_093a7500");
void *f093a7500(char *self, int a, int b)
{
    int k = *(int *)(self + 16) + 17;
    void *r = nw093a7500(88);
    if (r)
        ct093a7500(r, self, a, b, k);
    ad093a7500(self, r);
    return r;
}
