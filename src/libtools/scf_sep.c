typedef struct SCF {
    int w0, w4, w8;
    char sep;
} SCF;

int StarRecSCF_GetSeparator(SCF *h, char *out)
{
    int rc = 2;
    if (h != 0) {
        rc = 0;
        *out = h->sep;
    }
    return rc;
}
