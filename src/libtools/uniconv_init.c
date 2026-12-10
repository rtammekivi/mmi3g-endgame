typedef struct UC {
    int cs;
    int width;
} UC;

extern int StarRecUniConv_Init2(void *a, int b, int c, unsigned short d, int e, int f, int g);

int StarRecUniConv_Init(void *a, int b, int c, unsigned short d, int e)
{
    return StarRecUniConv_Init2(a, b, c, d, e, 0, 0);
}

int StarRecUniConv_CharsetWidth(UC *h, short *out)
{
    int rc = 0x596;
    if (h != 0) {
        rc = 0x594;
        if (out != 0) {
            unsigned int w = h->width;
            rc = 0;
            if (w <= 1 || w == 3)
                *out = 1;
            else if (w == 2)
                *out = 2;
            else
                *out = 0;
        }
    }
    return rc;
}
