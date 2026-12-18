/* asmtree-cflags: -gcc=3.4 -O0 */
struct o4536_l { char p[4536]; int f; };
struct o4660_l { char p[4660]; int f; };

int Srec_147(int v0) __asm__("FUN_080c738c");

int Srec_147(int v0)
{
    int v4;
    v4 = 0;
    if (((struct o4536_l *)v0)->f > 0) {
        v4 = (((struct o4660_l *)v0)->f == 0);
    }
    return v4;
}
