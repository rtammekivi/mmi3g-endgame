typedef struct TEF {
    void *scf;
    int w4;
    int mode;
    int w12[7];
    char *msg;
    int msgsize;
} TEF;

extern int StarRecSCF_GetState(void *scf);
extern const char *StarRecSCF_GetErrorMessage(void *scf);
extern char *StarRec_PAL_strncpy(char *dst, const char *src, unsigned int n);

const char *StarRecTEF_GetErrorMessage(TEF *h)
{
    const char *m = 0;
    if (h != 0)
        m = h->msg;
    return m;
}

int StarRecTEF_GetState(TEF *h, int *out)
{
    int rc = 2;
    int r;
    char *dst;

    if (h != 0) {
        r = StarRecSCF_GetState(h->scf);
        if (r == 0) {
            if (h->mode == 2)
                *out = r;
            rc = 0;
        } else {
            dst = h->msg;
            StarRec_PAL_strncpy(dst, StarRecSCF_GetErrorMessage(h->scf), h->msgsize - 1);
        }
    } else
        rc = 3;
    return rc;
}
