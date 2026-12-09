extern int tef_open(int a, int b, int c, int d, int e, int f, int g, int h) __asm__("FUN_00015e00");

int StarRecTEF_Open(int a, int b, int c)
{
    return tef_open(a, b, c, 0, 0, 0, 1, 0);
}

int StarRecTEF_OpenEx(int a, int b, int c, int d)
{
    return tef_open(a, b, c, d, 0, 0, 1, 0);
}

int StarRecTEF_OpenWithErrorMessage(int a, int b, int c, int d, int e, int f)
{
    return tef_open(a, b, c, d, e, f, 1, 0);
}

int StarRecTEF_OpenUniversal(int a, int b, int c, int d, int e, int f)
{
    return tef_open(a, b, c, d, e, f, 0, 0);
}

int StarRecTEF_OpenUniversal2(int a, int b, int c, int d, int e, int f, int g)
{
    return tef_open(a, b, c, d, e, f, 0, g);
}
