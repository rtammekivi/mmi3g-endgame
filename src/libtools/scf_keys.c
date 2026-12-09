typedef struct SCF {
    char w0[64];
    struct {
        int w[5];
        int k20, k24;
    } e;
} SCF;

int StarRecSCF_GetAllKeys(SCF *h, int *a, int *b)
{
    int rc = 2;
    if (h != 0) {
        int k0 = h->e.k20;
        int k1 = h->e.k24;
        rc = 0;
        *a = k0;
        *b = k1;
    }
    return rc;
}
