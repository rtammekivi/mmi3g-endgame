/* asmtree-cflags: -gcc=3.4 -O0 */
struct o4_l { char p[4]; int f; };

int Srec_156(int v0, int v4) __asm__("FUN_080cbb2c");

int Srec_156(int v0, int v4)
{
    int v8;
    if (v0 != 0) {
        if (v4 > 0) {
            ((struct o4_l *)v0)->f = v4;
        } else {
            ((struct o4_l *)v0)->f = 7859;
        }
        v8 = 0;
    } else {
        v8 = 50448;
    }
    return v8;
}
