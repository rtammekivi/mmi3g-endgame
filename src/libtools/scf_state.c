typedef struct SCF {
    int w0, w4, w8, w12;
    int f16;
    int f20;
} SCF;

int StarRecSCF_GetState(SCF *h, int *a, int *b)
{
    int rc = 2;
    if (h != 0) {
        *a = h->f20;
        rc = 0;
        *b = h->f16;
    }
    return rc;
}
