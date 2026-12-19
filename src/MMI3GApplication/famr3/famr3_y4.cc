/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

extern char gE086d0374[] __asm__("d_09a31390");
extern char vt086d0374[] __asm__("d_095c9534");
void init086d0374(void *p) __asm__("FUN_086d02b0");
void ct086d0374(int *self, int a, int b, int c, int x, int d, int e) __asm__("FUN_086d0374");
void ct086d0374(int *self, int a, int b, int c, int x, int d, int e)
{
    self[0] = (int)vt086d0374;
    self[1] = 2;
    self[2] = a;
    self[3] = (int)gE086d0374;
    self[4] = 0;
    self[5] = b;
    self[6] = c;
    self[7] = d;
    self[8] = e;
    self[9] = (int)gE086d0374;
    self[10] = (int)gE086d0374;
    self[11] = (int)gE086d0374;
    self[12] = (int)gE086d0374;
    self[13] = (int)gE086d0374;
    self[14] = (int)gE086d0374;
    init086d0374(self);
}
