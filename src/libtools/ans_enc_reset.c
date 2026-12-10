typedef struct AnsEnc {
    int f0;
    int f4;
    int f8;
    int f12;
    int f16;
    int f20;
    int f24;
    int f28;
    int f32;
    int f36;
    int f40;
    int f44;
    int *f48;
    int w52;
    int *f56;
    int w60;
    int f64;
    int f68;
} AnsEnc;

int StarRec_ANS_Encoder_Reset(AnsEnc *h)
{
    int rc = 0;

    if (h == 0)
        rc = 1;
    else {
        int i;
        int *p;

        h->f12 = 0;
        h->f24 = 256;
        h->f28 = 4;
        h->f32 = 3;
        h->f68 = 0;
        h->f16 = 0;
        h->f20 = 0;
        h->f36 = 0;
        h->f40 = 0;
        h->f44 = 0;
        h->f48 = h->f56;
        p = h->f48;
        for (i = 0; i < h->f32; i++)
            *p++ = 0;
        h->f48 += h->f32;
        h->f4 = h->f0;
    }
    return rc;
}
