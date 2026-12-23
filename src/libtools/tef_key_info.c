typedef struct TEF {
    void *scf;
    int w4;
    int mode;
    unsigned char pho;
    unsigned char pseudo;
    int w16[6];
    char *msg;
    int msgsize;
} TEF;

extern int StarRecSCF_GetKeyInfo(void *scf, const char *key, char **out, int *len);
extern const char *StarRecSCF_GetErrorMessage(void *scf);
extern char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n);
extern char *StarRec_PAL_strcpy(char *d, const char *s);
extern int StarRec_PAL_strcmp(const char *a, const char *b);
extern int StarRec_PAL_strlen(const char *s);
extern void *internStarRec_PAL_malloc(unsigned int n);
extern char *str_ncopy(char *dst, const char *src, unsigned int n);
extern const char *scf_charset_name(unsigned char c) __asm__("FUN_00014e78") __attribute__((const));
extern const char s_phonetic_alphabet_pho[] __asm__("s_0003e730") __attribute__((visibility("hidden")));
extern const char s_phonetic_alphabet_pseudo[] __asm__("s_0003e75c") __attribute__((visibility("hidden")));
int tef_key_info(TEF *h, const char *key, char **out, int *len) __asm__("FUN_00016d9c");

int tef_key_info(TEF *h, const char *key, char **out, int *len)
{
    int size = *len;
    int rc = 2;

    if (h != 0) {
        int r = StarRecSCF_GetKeyInfo(h->scf, key, out, len);

        if (r != 0) {
            StarRec_PAL_strncpy(h->msg, StarRecSCF_GetErrorMessage(h->scf), h->msgsize - 1);
            if (r == 10) {
                const char *v = 0;

                if (StarRec_PAL_strcmp(key, s_phonetic_alphabet_pho) == 0)
                    v = scf_charset_name(h->pho);
                else if (StarRec_PAL_strcmp(key, s_phonetic_alphabet_pseudo) == 0)
                    v = scf_charset_name(h->pseudo);
                rc = 12;
                if (v != 0) {
                    if (size < 0) {
                        *len = -1;
                        *out = (char *)v;
                        rc = 0;
                    } else if (size == 0) {
                        char *p;

                        rc = 4;
                        *out = p = internStarRec_PAL_malloc(StarRec_PAL_strlen(v) + 1);
                        if (p != 0) {
                            StarRec_PAL_strcpy(p, v);
                            *len = StarRec_PAL_strlen(v);
                            rc = 0;
                        }
                    } else {
                        str_ncopy(*out, v, size);
                        *len = StarRec_PAL_strlen(v);
                        rc = 0;
                    }
                }
            }
        } else
            rc = 0;
    } else
        rc = 3;
    return rc;
}
