/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

void *nw093a723c(unsigned) __asm__("FUN_0807e738");
void ct093a723c(void *, int, char *, int, int) __asm__("FUN_093b0550");
void ad093a723c(char *, void *) __asm__("FUN_093a5d78");
void *f093a723c(char *self, int a, int b) __asm__("FUN_093a723c");
void *f093a723c(char *self, int a, int b)
{
    int k = *(int *)(self + 16) + 17;
    void *r = nw093a723c(84);
    if (r)
        ct093a723c(r, a, self, b, k);
    ad093a723c(self, r);
    return r;
}

void *nw093a744c(unsigned) __asm__("FUN_0807e738");
void ct093a744c(void *, int, char *, int, int) __asm__("FUN_093b163c");
void ad093a744c(char *, void *) __asm__("FUN_093a5d78");
void *f093a744c(char *self, int a, int b) __asm__("FUN_093a744c");
void *f093a744c(char *self, int a, int b)
{
    int k = *(int *)(self + 16) + 17;
    void *r = nw093a744c(48);
    if (r)
        ct093a744c(r, a, self, b, k);
    ad093a744c(self, r);
    return r;
}
