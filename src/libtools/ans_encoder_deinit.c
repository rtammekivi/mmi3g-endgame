typedef struct AnsEnc {
    void *f0;
    int f4;
    void *f8;
    int f12[10];
    void *f52;
    void *f56;
    void *f60;
    void *f64;
    int f68;
} AnsEnc;

extern void internStarRec_PAL_free(void *p);

int StarRec_ANS_Encoder_DeInit(AnsEnc **h)
{
    int rc = 0;
    AnsEnc *e = 0;

    if (h == 0 || *h == 0)
        rc = 1;
    else {
        e = *h;
        if (e->f56 != 0) {
            internStarRec_PAL_free(e->f56);
            e->f56 = 0;
        }
        if (e->f52 != 0) {
            internStarRec_PAL_free(e->f52);
            e->f52 = 0;
        }
        if (e->f64 != 0) {
            internStarRec_PAL_free(e->f64);
            e->f64 = 0;
        }
        if (e->f0 != 0) {
            internStarRec_PAL_free(e->f0);
            e->f0 = 0;
        }
        if (e->f8 != 0) {
            internStarRec_PAL_free(e->f8);
            e->f8 = 0;
        }
        if (e->f60 != 0) {
            internStarRec_PAL_free(e->f60);
            e->f60 = 0;
        }
        internStarRec_PAL_free(e);
        *h = 0;
    }
    return rc;
}
