/* asmtree-cflags: -gcc=3.4 -O0 */
int FUN_080487dc();
int FUN_0804ad98();
int FUN_080b3308();

void Srec_002(int v0) __asm__("FUN_080b3358");

void Srec_002(int v0)
{
    int v4;
    FUN_0804ad98((int)&v4, v0, 2);
    FUN_080487dc(((int)&v4 + 2), 0, 2);
    FUN_080b3308((int)&v4);
}
