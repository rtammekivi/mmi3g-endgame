extern void *internStarRec_PAL_calloc(unsigned int n, unsigned int size);
extern void internStarRec_PAL_free(void *p);

typedef struct AnsD {
    int f0;
    int f4;
    void *f8;
    void *f12;
    unsigned int f16;
    int f20;
    int f24;
    int f28;
    int f32;
    int f36;
    int f40;
    int f44;
    int f48;
    int f52;
    int w56;
    int *f60;
    int w64;
    int *f68;
    int w72;
    int f76;
    int f80;
    int f84;
    int f88;
    int f92;
} AnsD;

int StarRec_ANS_Decoder_Reset(AnsD *h)
{
    int rc = 0;

    if (h == 0)
        rc = 1;
    else {
        int i;
        int *p, *q;

        h->f20 = rc;
        h->f88 = 1;
        h->f52 = -1;
        h->f24 = rc;
        h->f32 = 256;
        h->f36 = 3;
        q = h->f68;
        h->f28 = rc;
        h->f44 = rc;
        h->f76 = rc;
        h->f80 = rc;
        h->f84 = rc;
        h->f40 = rc;
        h->f92 = rc;
        h->f48 = rc;
        h->f60 = q;
        for (i = 0; i < h->f36; i++)
            *q++ = 0;
        h->f60 += h->f36;
        h->f0 = h->f4;
        if (h->f16 > 0x500) {
            if (h->f8 != 0) {
                h->f16 = 0x500;
                internStarRec_PAL_free(h->f8);
                h->f8 = 0;
                p = (int *)internStarRec_PAL_calloc(h->f16, 2);
                h->f8 = p;
                if (p == 0)
                    rc = 2;
                else
                    h->f12 = p;
            } else
                rc = 3;
        }
    }
    return rc;
}
