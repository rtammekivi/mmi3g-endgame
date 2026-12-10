typedef struct SMLC {
    void *scf;
    int w4;
    void *p8;
    int w12;
    void *p16;
    void *p20;
} SMLC;

extern int sml_err(int rc) __asm__("FUN_0001ddec") __attribute__((const));
extern int StarRecSCF_Close(void *scf);
extern void internStarRec_PAL_free(void *p);

int StarRecSML_Close(SMLC *h)
{
    int rc = 2;

    if (h != 0) {
        rc = sml_err(StarRecSCF_Close(h->scf));
        if (h->p8 != 0) {
            internStarRec_PAL_free(h->p8);
            h->p8 = 0;
        }
        if (h->p16 != 0) {
            internStarRec_PAL_free(h->p16);
            h->p16 = 0;
        }
        if (h->p20 != 0) {
            internStarRec_PAL_free(h->p20);
            h->p20 = 0;
        }
        internStarRec_PAL_free(h);
    }
    return rc;
}
