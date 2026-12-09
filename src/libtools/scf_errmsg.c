typedef struct SCF {
    char w0[64];
    struct {
        int w0, w4;
        const char *msg;
    } e;
} SCF;

const char *StarRecSCF_GetErrorMessage(SCF *h)
{
    const char *m = 0;
    if (h != 0)
        m = h->e.msg;
    return m;
}
