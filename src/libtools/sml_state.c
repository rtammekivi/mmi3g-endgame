typedef struct SML {
    void *scf;
    int sorted_cnt;
    void *p8;
    int f12;
    void **sorted;
    int w20, w24;
    int mode;
} SML;

extern int sml_err(int rc) __asm__("FUN_0001ddec") __attribute__((const));
extern int StarRecSCF_GetState(void *scf);

int StarRecSML_GetState(SML *h, int *out)
{
    int rc = 0;
    int r;
    if (h == 0)
        rc = 2;
    else {
        r = StarRecSCF_GetState(h->scf);
        if (r == 0) {
            if (h->mode == 2)
                *out = 0;
        } else
            rc = sml_err(r);
    }
    return rc;
}
