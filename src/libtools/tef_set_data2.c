static int tef_data(int a, int b, int c, int d, int e, int f, int g, int h) __asm__("FUN_00015644");

int StarRecTEF_SetTEFData2(int a, int b, int c, int d)
{
    int v = d;

    return tef_data(a, b, c, 1, (int)&v, 0, 0, 1);
}
