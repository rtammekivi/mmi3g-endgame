/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fomit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdaPv=0x0807e79c */

struct S080af978 { int a, b; char *c; void clear() __asm__("FUN_080af978"); };
void S080af978::clear()
{
    delete[] c;
    c = 0;
}

struct S080afab8 { int a, b; char *c; void clear() __asm__("FUN_080afab8"); };
void S080afab8::clear()
{
    delete[] c;
    c = 0;
}
