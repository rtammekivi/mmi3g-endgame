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

int StarRecSML_GetColumnScripts(SML *h, const char *name, char ***out, unsigned *cnt)
{
    int rc = 0;
    unsigned n = 0;
    unsigned char *s = 0;
    int len = -1;
    int a = 0;
    int b = 0;
    unsigned j = 0;
    unsigned char *word;
    char **fields;
    int r;

    if ((h == 0 || out == 0) || cnt == 0)
        rc = 2;
    else if (h->mode != 2)
        rc = 3;
    else {
        r = StarRecSCF_GetColumnDefinitionByName(h->scf, name, &a, &b);
        if (r != 0)
            rc = sml_err(r);
        if (rc == 0) {
            rc = sml_script_name(h, name);
            if (rc == 0) {
                if (sml_word_count(h, h->buf, &n) != 0)
                    rc = 4;
                if (rc == 0 && n != 0) {
                    if (n > h->cap) {
                        fields = internStarRec_PAL_realloc(h->fields, n * 4);
                        if (fields == 0)
                            rc = 7;
                        else {
                            h->fields = fields;
                            h->cap = n;
                        }
                    }
                    if (rc == 0) {
                        if (StarRecSCF_GetKeyInfo(h->scf, h->buf, &s, &len) == 0) {
                            if (s != 0 && len > 0) {
                    while (*s != 0) {
                        word = s;
                        while (*s != 0 && *s != ' ' && *s != '\t')
                            s++;
                        if (*s != 0) {
                            *s = 0;
                            h->fields[j] = (char *)word;
                            j++;
                            s++;
                            while (*s == ' ' || *s == '\t')
                                s++;
                        } else
                            h->fields[n - 1] = (char *)word;
                    }
                            }
                        } else
                            rc = 4;
                    }
                }
            }
        }
        *cnt = n;
        if (n != 0)
            *out = h->fields;
        else
            *out = 0;
    }
    return rc;
}
