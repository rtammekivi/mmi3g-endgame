typedef struct TEFC {
    void *scf;
    int w4[9];
    void *p40;
    int w44;
    void *p48;
    int w52[2];
    void *p60;
    int w64;
    void *p68;
    void *p72;
} TEFC;

extern int free_buf_b(void *p) __asm__("FUN_00017950");
extern int StarRecSCF_Close(void *scf);
extern void internStarRec_PAL_free(void *p);

int StarRecTEF_Close(TEFC *h)
{
    int rc = 0;

    if (h != 0) {
        internStarRec_PAL_free(h->p40);
        h->p40 = 0;
        internStarRec_PAL_free(h->p60);
        h->p60 = 0;
        internStarRec_PAL_free(h->p68);
        h->p68 = 0;
        internStarRec_PAL_free(h->p48);
        h->p48 = 0;
        free_buf_b(h->p72);
        StarRecSCF_Close(h->scf);
        internStarRec_PAL_free(h);
    } else
        rc = 3;
    return rc;
}
