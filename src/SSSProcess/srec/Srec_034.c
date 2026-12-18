/* asmtree-cflags: -gcc=3.4 -O0 -nopad */
struct o588_l { char p[588]; int f; };
struct o592_l { char p[592]; int f; };

int Srec_034(int v0) __asm__("FUN_080b8854");

int Srec_034(int v0)
{
    return (((struct o592_l *)v0)->f != 0) && (((struct o588_l *)v0)->f != 0);
}
