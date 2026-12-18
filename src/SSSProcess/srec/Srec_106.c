/* asmtree-cflags: -gcc=3.4 -O0 */
struct o216_l { char p[216]; int f; };
int FUN_080b2712();

void Srec_106(int v0, int v4) __asm__("FUN_080c032c");

void Srec_106(int v0, int v4)
{
    int v8;
    v8 = ((struct o216_l *)v0)->f;
    FUN_080b2712(v8, v4);
}
