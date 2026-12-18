extern const char s_sml[] __asm__("s_0003e9cc") __attribute__((visibility("hidden")));

extern int StarRec_PAL_strcmp(const char *a, const char *b);
extern int StarRec_PAL_strlen(const char *s);

int FUN_0001dff0(int ver, const char *b, const char *c, const char *d, const char *e)
{
    int rc = 0;
    int n;

    if (c == 0 || e == 0 || StarRec_PAL_strcmp(e, s_sml) != 0)
        rc = 6;
    else if (ver == 1) {
        n = StarRec_PAL_strlen(c);
        if (n <= ver)
            rc = 6;
        else if (b != 0) {
            if (d == 0 || *d == 0) {
                if (n <= 3)
                    rc = 6;
            } else if ((StarRec_PAL_strlen(d) <= ver) | (n <= ver))
                rc = 6;
        }
    }
    return rc;
}
