/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

int f0808f93c(void *self, const unsigned short *a, const unsigned short *b) __asm__("FUN_0808f93c");
int f0808f93c(void *self, const unsigned short *a, const unsigned short *b)
{
    if (*a > *b)
        return -1;
    return *a < *b;
}

int f0808fd28(void *self, const unsigned short *a, const unsigned short *b) __asm__("FUN_0808fd28");
int f0808fd28(void *self, const unsigned short *a, const unsigned short *b)
{
    if (*a > *b)
        return -1;
    return *a < *b;
}
