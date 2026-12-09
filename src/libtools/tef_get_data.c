static int tef_data(int a, int b, int c, int d, int e, int f, int g, int h) __asm__("FUN_00014f94");

int StarRecTEF_GetTEFData(int a, int b, int c, int d, int e)
{
    return tef_data(a, b, c, d, e, 0, 0, 0);
}
