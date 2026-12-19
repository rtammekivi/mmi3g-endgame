/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9R0831cf64C1Ev=0x08328944 _ZN9R08327ae8C1Ev=0x08328cc4 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct R0831cf64 {
    R0831cf64();
    R0831cf64(const R0831cf64 &o);
    int m;
};
void *get0831cf64(char *p) __asm__("FUN_0831c4d0");
int fill0831cf64(void *o, int b, R0831cf64 &r) __asm__("FUN_0831cf24");
R0831cf64 f0831cf64(char *self, int b) __asm__("FUN_0831cf64");
R0831cf64 f0831cf64(char *self, int b)
{
    R0831cf64 r;
    fill0831cf64(get0831cf64(self + 4), b, r);
    return r;
}

struct R08327ae8 {
    R08327ae8();
    R08327ae8(const R08327ae8 &o);
    int m;
};
void *get08327ae8(char *p) __asm__("FUN_08327aa6");
int fill08327ae8(void *o, int b, R08327ae8 &r) __asm__("FUN_08333a70");
R08327ae8 f08327ae8(char *self, int b) __asm__("FUN_08327ae8");
R08327ae8 f08327ae8(char *self, int b)
{
    R08327ae8 r;
    fill08327ae8(get08327ae8(self + 4), b, r);
    return r;
}
