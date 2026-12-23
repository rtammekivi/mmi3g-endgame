extern void *internStarRec_PAL_malloc(unsigned n);
extern void internStarRec_PAL_free(void *p);

int convert_malloc(const void *in, void **out, int (*size)(const void *, int *),
                   int (*fn)(const void *, void *, int)) __asm__("FUN_000209fc");

int convert_malloc(const void *in, void **out, int (*size)(const void *, int *), int (*fn)(const void *, void *, int))
{
    register int (*conv)(const void *, void *, int) __asm__("r13") = fn;
    register const void *src __asm__("r11") = in;
    int n;
    int rc = size(src, &n);

    if (rc == 0) {
        void *p;
        register int r __asm__("r8");

        if (out == 0)
            return 0x501;
        p = internStarRec_PAL_malloc(n);
        *out = p;
        if (p == 0)
            return 0x510;
        r = conv(src, p, n);
        if (r != 0) {
            internStarRec_PAL_free(*out);
            *out = 0;
        }
        return r;
    }
    return rc;
}
