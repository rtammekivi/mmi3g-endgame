/* asmtree-cflags: -gcc=3.4 -O0 */
struct o248_l { char p[248]; int f; };
struct o40_l { char p[40]; int f; };
int FUN_080bb1f4();
int FUN_08103e18();

void Srec_071(int v0, int v4) __asm__("FUN_080bcdcc");

void Srec_071(int v0, int v4)
{
    FUN_08103e18(((struct o40_l *)((struct o248_l *)v0)->f)->f, v4);
    FUN_080bb1f4(v0);
}
