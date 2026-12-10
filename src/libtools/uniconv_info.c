typedef struct UC {
    int cs;
    int w4, w8;
    int errpos0, errpos1;
    int flag;
} UC;

int StarRecUniConv_GetErrorPosition(UC *h, int *a, int *b)
{
    int rc = 0;
    if (h == 0)
        rc = 0x596;
    else if (a == 0 || b == 0)
        rc = 0x501;
    else {
        *a = h->errpos0;
        *b = h->errpos1;
    }
    return rc;
}

int StarRecUniConv_GetCharSet(UC *h, int *out)
{
    int rc = 0x596;
    if (h != 0) {
        rc = 0x501;
        if (out != 0) {
            *out = h->cs;
            rc = 0;
        }
    }
    return rc;
}

int StarRecUniConv_SetFlag(UC *h, int f)
{
    int rc = 0x596;
    if (h != 0) {
        h->flag = f;
        rc = 0;
    }
    return rc;
}
