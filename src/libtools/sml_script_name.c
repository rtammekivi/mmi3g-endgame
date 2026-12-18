typedef struct SML {
    void *scf;
    int f4, f8, f12, f16;
    char *buf;
    unsigned int cap;
} SML;

extern const char s_fmt[] __asm__("s_0003e9bc") __attribute__((visibility("hidden")));
extern const char s_script[] __asm__("s_0003e9c4") __attribute__((visibility("hidden")));

extern unsigned int StarRec_PAL_strlen(const char *s);
extern void *internStarRec_PAL_calloc(unsigned int n, unsigned int size);
extern void *internStarRec_PAL_realloc(void *p, unsigned int size);
extern int StarRec_PAL_sprintf(char *buf, const char *fmt, ...);

int FUN_0001df24(SML *h, const char *name)
{
    int rc = 0;
    unsigned int n;
    unsigned int len;
    unsigned int cap;
    char *p;

    if (h == 0 || name == 0) {
        rc = 4;
    } else {
        n = StarRec_PAL_strlen(name);
        if (n == 0) {
            rc = 8;
            goto out;
        }
        len = n + 8;
        if (h->buf == 0) {
            cap = 64;
            if (len > cap)
                cap = len;
            h->buf = internStarRec_PAL_calloc(cap, 1);
            if (h->buf == 0)
                rc = 7;
            else
                h->cap = cap;
        } else if (len > h->cap) {
            p = internStarRec_PAL_realloc(h->buf, len);
            if (p == 0)
                rc = 7;
            else {
                h->cap = len;
                h->buf = p;
            }
        }
        if (rc == 0 && StarRec_PAL_sprintf(h->buf, s_fmt, s_script, name) < 0)
            rc = 4;
    }
out:
    return rc;
}
