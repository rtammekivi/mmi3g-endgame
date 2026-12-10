typedef struct AnsF {
    unsigned char *f0;
    unsigned char *cur;
    unsigned char *f8;
    int w12[13];
    int w64;
    int fill;
} AnsF;

extern int ans_flush(AnsF *h, unsigned char **buf, int *len, int a, int b) __asm__("FUN_00035390");

int StarRec_ANS_Encoder_GetFooter(AnsF *h, unsigned char **buf, int *len)
{
    int rc = 0;

    if (h == 0)
        rc = 1;
    else if (buf == 0)
        rc = 1;
    else if (len == 0)
        rc = 1;
    else if (*len != 0)
        rc = 1;
    else if (ans_flush(h, buf, len, 0, 31) != 0)
        rc = 3;
    else {
        int n = h->fill;

        if (n > 0) {
            int i;

            for (i = 0; i < n; i++)
                h->f8[i] = h->f0[i];
            *len = n;
            *buf = h->f8;
            h->cur = h->f0;
            h->fill = 0;
        }
    }
    return rc;
}
