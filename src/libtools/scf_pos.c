typedef struct SCF {
    int w[6];
    int pos;
} SCF;

int StarRecSCF_GetStreamPos(SCF *h, int *out)
{
    int rc = 2;
    if (h != 0) {
        rc = 0;
        *out = h->pos;
    }
    return rc;
}
