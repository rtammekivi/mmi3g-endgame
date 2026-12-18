typedef struct TEFH {
    void *scf;
    int w4, w8;
    unsigned char b12, b13;
    char p14[26];
    char *msg;
    int msglen;
} TEFH;

extern int StarRecSCF_GetHeaderInformation(void *scf, void *a, void *b, void *c, void *d, void *e, void *f);
extern char *StarRecSCF_GetErrorMessage(void *scf);
extern char *StarRec_PAL_strncpy(char *d, const char *s, unsigned n);

int tef_get_header(TEFH *h, void *a, void *b, void *c, unsigned char *d, unsigned char *e) __asm__("FUN_00015a58");

int tef_get_header(TEFH *h, void *a, void *b, void *c, unsigned char *d, unsigned char *e)
{
    int l[3];
    int rc = 0;
    int r;

    if (h != 0) {
        r = StarRecSCF_GetHeaderInformation(h->scf, &l[0], &l[1], &l[2], a, b, c);
        if (r == 0) {
            *d = h->b12;
            if (e != 0)
                *e = h->b13;
        } else {
            StarRec_PAL_strncpy(h->msg, StarRecSCF_GetErrorMessage(h->scf), h->msglen - 1);
            if (r == 3)
                rc = 5;
            else
                rc = 2;
        }
    } else
        rc = 3;
    return rc;
}
