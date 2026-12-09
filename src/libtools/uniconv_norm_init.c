typedef struct Norm {
    void *f0;
    void *f4;
    void *f8;
    void *f12;
} Norm;

extern void *internStarRec_PAL_malloc(unsigned int size);

int UniConv_Normalization_Init(Norm **h)
{
    int rc = 0x501;
    Norm *p;

    if (h != 0) {
        p = internStarRec_PAL_malloc(16);
        rc = 0x510;
        if (p != 0) {
            rc = 0;
            *h = p;
            p->f0 = 0;
            p->f4 = 0;
            p->f8 = 0;
            p->f12 = 0;
        }
    }
    return rc;
}
