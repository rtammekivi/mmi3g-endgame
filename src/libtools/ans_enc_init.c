typedef struct AnsEnc {
    char *f0;
    char *f4;
    char *f8;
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
    int *f52;
    int *f56;
    short *f60;
    int *f64;
    int f68;
} AnsEnc;

extern void *internStarRec_PAL_calloc(unsigned int n, unsigned int size);
extern int StarRec_ANS_Encoder_DeInit(AnsEnc **out);

int StarRec_ANS_Encoder_Init(AnsEnc **out)
{
    AnsEnc *h = 0;
    int mask = 0;
    int rc = 0;
    int i;
    int *p;
    int *m;

    if (out == 0 || *out != 0)
        rc = 1;
    else {
        h = internStarRec_PAL_calloc(1, 72);
        if (h != 0) {
            h->f0 = 0;
            h->f4 = 0;
            h->f8 = 0;
            h->f48 = 0;
            h->f52 = 0;
            h->f56 = 0;
            h->f64 = 0;
            h->f12 = 0;
            h->f16 = 0;
            h->f20 = 0;
            h->f24 = 256;
            h->f28 = 4;
            h->f32 = 3;
            h->f36 = 0;
            h->f40 = 0;
            h->f44 = 0;
            h->f68 = 0;
            h->f48 = internStarRec_PAL_calloc(h->f24 + h->f32, 4);
            p = h->f48;
            if (p != 0) {
                h->f56 = p;
                for (i = 0; i < h->f32; i++)
                    p[i] = 0;
                h->f48 += h->f32;
                h->f52 = internStarRec_PAL_calloc(1, 4);
                if (h->f52 != 0) {
                    *h->f52 = 0;
                    h->f64 = internStarRec_PAL_calloc(33, 4);
                    m = h->f64;
                    if (m != 0) {
                        *m++ = mask;
                        for (i = 1; i <= 32; i++) {
                            mask = (mask << 1) | 1;
                            *m++ = mask;
                        }
                        h->f0 = internStarRec_PAL_calloc(1024, 1);
                        if (h->f0 != 0) {
                            h->f4 = h->f0;
                            h->f60 = internStarRec_PAL_calloc(h->f24, 2);
                            if (h->f60 != 0) {
                                h->f8 = internStarRec_PAL_calloc(1024, 1);
                                if (h->f8 == 0)
                                    rc = 2;
                            } else
                                rc = 2;
                        } else
                            rc = 2;
                    } else
                        rc = 2;
                } else
                    rc = 2;
            } else
                rc = 2;
            if (rc != 0) {
                if (StarRec_ANS_Encoder_DeInit(&h) != 0)
                    rc = 2;
            } else {
                *out = h;
                h = 0;
            }
        } else
            rc = 2;
    }
    return rc;
}
