static int tef_data(int a, int b, int c, int d, int e, int f, int g, int h) __asm__("FUN_00015644");

int StarRecTEF_SetTEF33Data(int a, int b, int c, int d, int e, int f, int g)
{
    return tef_data(a, b, c, d, e, f, g, 0);
}
