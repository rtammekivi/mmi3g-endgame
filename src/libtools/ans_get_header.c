typedef struct AnsEnc {
    int w0[2];
    unsigned char *buf;
    int w12[8];
    unsigned int total;
} AnsEnc;

extern int StarRec_PAL_GetEndianess(void);
extern int StarRec_ANS_Encoder_GetHeaderSize(AnsEnc *h);

int StarRec_ANS_Encoder_GetHeader(AnsEnc *h, unsigned char **out, int *size)
{
    int rc = 0;
    unsigned int v;
    int n;

    if (h == 0)
        rc = 1;
    else if ((int)h->total < 1)
        rc = 1;
    else if (out == 0)
        rc = 1;
    else if (*out != 0)
        rc = 1;
    else if (size == 0)
        rc = 1;
    else if (*size != 0)
        rc = 1;
    else {
        h->buf[0] = 0x41;
        h->buf[1] = 0x4e;
        h->buf[2] = 0x53;
        h->buf[3] = 0;
        v = h->total;
        if (StarRec_PAL_GetEndianess() == 1) {
            h->buf[4] = v;
            h->buf[5] = v >> 8;
            h->buf[6] = v >> 16;
            h->buf[7] = v >> 24;
        } else {
            h->buf[4] = v >> 24;
            h->buf[5] = v >> 16;
            h->buf[6] = v >> 8;
            h->buf[7] = v;
        }
        *out = h->buf;
        n = StarRec_ANS_Encoder_GetHeaderSize(h);
        *size = n;
        if (n == 0)
            rc = 3;
    }
    return rc;
}
