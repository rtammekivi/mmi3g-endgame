/* asmtree-cflags: -gcc=3.4 -O0 */
int FUN_0804a190();

int Srec_009(int v0, int v4, int v8, int v12) __asm__("FUN_080b3a30");

int Srec_009(int v0, int v4, int v8, int v12)
{
    int v16;
    switch (FUN_0804a190(v0, v4, 0, 0, v8, v12)) {
    case 0:
        v16 = 0;
        break;
    case 5:
        v16 = 4;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 6:
    case 7:
        v16 = 1;
        break;
    default:
        v16 = 1;
    }
    return v16;
}
