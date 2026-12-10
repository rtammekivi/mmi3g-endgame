typedef struct SML {
    void *scf;
} SML;

extern int sml_err(int rc) __asm__("FUN_0001ddec") __attribute__((const));
extern int StarRecSCF_GetKeyInfo(void *h, const char *key, char **a, int *b);

int FUN_0001de6c(SML *h, const char *key, int *count)
{
    int rc = 0;
    char *p = 0;
    int len = -1;
    int inspace = 1;
    int n = 0;
    int r;
    if ((h != 0 && count != 0) && key != 0) {
        r = StarRecSCF_GetKeyInfo(h->scf, key, &p, &len);
        if (r == 0) {
            if (rc < len) {
                int k = len;
                do {
                    if (*(unsigned char *)p == 32 || *(unsigned char *)p == 9) {
                        if (inspace == 0)
                            inspace = 1;
                    } else if (inspace != 0) {
                        n++;
                        inspace = 0;
                    }
                    p++;
                } while (--k != 0);
            }
        } else if (r != 10)
            rc = sml_err(r);
        *count = n;
    } else
        rc = 2;
    return rc;
}
