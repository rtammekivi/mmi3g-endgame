static int tef_get_hdr(int a, int b, int c, int d, int e, int f) __asm__("FUN_00015a58");
static int tef_set_hdr(int a, int b, int c, int d, int e, int f, int g, int h) __asm__("FUN_00015afc");

int StarRecTEF_GetHeaderInformation(int a, int b, int c, int d, int e)
{
    return tef_get_hdr(a, b, c, d, e, 0);
}

int StarRecTEF_GetHeaderInformation33(int a, int b, int c, int d, int e, int f)
{
    return tef_get_hdr(a, b, c, d, e, f);
}

int StarRecTEF_SetHeaderInformation(int a, int b, int c, int d, unsigned char e, unsigned char f)
{
    return tef_set_hdr(a, b, c, d, e, 0, f, 2);
}

int StarRecTEF_SetHeaderInformation33(int a, int b, int c, int d, unsigned char e, unsigned char f, unsigned char g)
{
    return tef_set_hdr(a, b, c, d, e, f, g, 3);
}
