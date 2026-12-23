typedef struct SML {
    void *scf;
    int sorted_cnt;
    char **fields;
    unsigned cap;
    char **sorted;
    char *buf;
    unsigned bufcap;
    int mode;
} SML;

extern int sml_err(int rc) __asm__("FUN_0001ddec") __attribute__((const));
extern int sml_script_name(SML *h, const char *name) __asm__("FUN_0001df24");
extern int sml_word_count(SML *h, const char *key, unsigned *n) __asm__("FUN_0001de6c");
extern int StarRecSCF_GetColumnDefinitionByName(void *scf, const char *name, int *a, int *b);
extern int StarRecSCF_GetKeyInfo(void *scf, const char *key, unsigned char **value, int *len);
extern void *internStarRec_PAL_realloc(void *p, unsigned n);
extern const char s_script[] __asm__("s_0003e9c4") __attribute__((visibility("hidden")));
extern const char s_sort[] __asm__("s_0003e9d4") __attribute__((visibility("hidden")));
extern int StarRecSCF_CheckNextLine(void *scf);
extern int StarRecSCF_GetAllKeys(void *scf, char ***keys, unsigned *n);
extern int StarRec_PAL_strncmp(const char *a, const char *b, unsigned n);
extern void *internStarRec_PAL_calloc(unsigned n, unsigned size);

static inline int sml_check_keys(SML *h)
{
    char **keys = 0;
    unsigned n = 0;
    int a = 0;
    int b = 0;
    int rc = 0;
    unsigned i = 0;
    const char *key;
    int r;

    if (StarRecSCF_GetAllKeys(h->scf, &keys, &n) != 0)
        rc = 4;
    else {
        while (i < n && rc == 0) {
            key = keys[i];
            if (StarRec_PAL_strncmp(key, s_script, 7) == 0) {
                r = StarRecSCF_GetColumnDefinitionByName(h->scf, key + 7, &a, &b);
                if (r != 0) {
                    if (r == 10)
                        rc = 6;
                    else
                        rc = sml_err(r);
                }
            } else if (StarRec_PAL_strncmp(key, s_sort, 4) != 0)
                rc = 6;
            i++;
        }
    }
    return rc;
}

int StarRecSML_CheckNextLine(SML *h)
{
    int rc = 0;
    unsigned n = 0;
    unsigned char *s = 0;
    int len = -1;
    int a = 0;
    int b = 0;
    unsigned j = 0;
    unsigned char *word;
    int r;

    if (h == 0)
        rc = 2;
    else {
        r = StarRecSCF_CheckNextLine(h->scf);
        if (r != 0)
            rc = sml_err(r);
        else if (h->mode == 1) {
            rc = sml_check_keys(h);
            if (rc == 0) {
                if (sml_word_count(h, s_sort, &n) != 0)
                    rc = 4;
                else if (n != 0) {
                    h->sorted_cnt = n;
                    h->sorted = internStarRec_PAL_calloc(n, 4);
                    if (h->sorted == 0)
                        rc = 7;
                    else if (StarRecSCF_GetKeyInfo(h->scf, s_sort, &s, &len) == 0) {
                        if (s != 0 && len > 0) {
                    while (*s != 0) {
                        word = s;
                        while (*s != 0 && *s != ' ' && *s != '\t')
                            s++;
                        if (*s != 0) {
                            *s = 0;
                            h->sorted[j] = (char *)word;
                            j++;
                            s++;
                            while (*s == ' ' || *s == '\t')
                                s++;
                        } else
                            h->sorted[n - 1] = (char *)word;
                    }
                        }
                        for (j = 0; j < n && rc == 0; j++) {
                            r = StarRecSCF_GetColumnDefinitionByName(h->scf, h->sorted[j], &a, &b);
                            if (r != 0)
                                rc = sml_err(r);
                        }
                        h->mode = 2;
                    } else
                        rc = 4;
                } else {
                    h->mode = 2;
                    h->sorted_cnt = 0;
                }
            }
            h->mode = 2;
        }
    }
    return rc;
}
