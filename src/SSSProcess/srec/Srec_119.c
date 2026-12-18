/* asmtree-cflags: -gcc=3.4 -O0 -nopad */
struct o20_l { char p[20]; int f; };
int FUN_080c1128();

int Srec_119(int v0) __asm__("FUN_080c114c");

int Srec_119(int v0)
{
    return ((v0 != 0) && (((struct o20_l *)v0)->f != 0)) && (FUN_080c1128(v0) != 0);
}

int Srec_120(int v0) __asm__("FUN_080c118c");

int Srec_120(int v0)
{
    return ((int)((unsigned)v0 >> 1) & 1);
}
