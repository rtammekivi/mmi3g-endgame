static int tef_data(int a, int b, int c, int d, int e, int f, int g, int h) __asm__("FUN_00015644");

int StarRecTEF_SetTEF33Data2(int a, int b, int c, int d, int e)
{
    int v[2];

    v[0] = d;
    v[1] = e;
    return tef_data(a, b, c, 1, (int)&v[0], 1, (int)&v[1], 1);
}
