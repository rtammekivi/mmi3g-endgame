/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

void g085164fc(int *, int *) __asm__("FUN_08516474");
void f085164fc(int *d, int *s) __asm__("FUN_085164fc");
void f085164fc(int *d, int *s)
{
    int v = *s++;
    *d = v;
    g085164fc(d + 1, s);
}

void g08590794(int *, int *) __asm__("FUN_08078b38");
void f08590794(int *d, int *s) __asm__("FUN_08590794");
void f08590794(int *d, int *s)
{
    int v = *s++;
    *d = v;
    g08590794(d + 1, s);
}

void g085ee2c8(int *, int *) __asm__("FUN_085f0268");
void f085ee2c8(int *d, int *s) __asm__("FUN_085ee2c8");
void f085ee2c8(int *d, int *s)
{
    int v = *s++;
    *d = v;
    g085ee2c8(d + 1, s);
}
