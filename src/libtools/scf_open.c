struct ScfHdr {
    char w[64];
    int conv;
};

extern int scf_open_core(void *a, int b, int c, int d, int e, int f) __asm__("FUN_00012e2c");
extern int StarRecUniConv_SetFlag(int h, int f);

int StarRecSCF_Open(void *a, int b, int c)
{
    return scf_open_core(a, b, c, 0, 0, 0);
}

int StarRecSCF_OpenWithErrorMessage(void **a, int b, int c, int d, int e, int f)
{
    int rc = scf_open_core(a, b, c, e, f, 0);

    if (rc == 0) {
        if ((d & 1) != 0) {
            if (a != 0) {
                struct ScfHdr *s = *a;
                int h = s->conv;
                if (h != 0) {
                    if (StarRecUniConv_SetFlag(h, 1) != 0)
                        rc = 4;
                }
            }
        }
    }
    return rc;
}

int StarRecSCF_OpenEx(void *a, int b, int c, int d)
{
    return StarRecSCF_OpenWithErrorMessage(a, b, c, d, 0, 0);
}

int StarRecSCF_OpenWithErrorMessage2(void **a, int b, int c, int d, int e, int f, int g)
{
    int rc = scf_open_core(a, b, c, e, f, g);

    if (rc == 0) {
        if ((d & 1) != 0) {
            if (a != 0) {
                struct ScfHdr *s = *a;
                int h = s->conv;
                if (h != 0) {
                    if (StarRecUniConv_SetFlag(h, 1) != 0)
                        rc = 4;
                }
            }
        }
    }
    return rc;
}
