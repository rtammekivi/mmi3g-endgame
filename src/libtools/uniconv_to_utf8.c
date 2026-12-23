typedef struct UniConv {
    int w0;
    int kind;
    int w8[3];
    int checked;
    void *ctx;
    int w28[3];
    int (*to_utf8)(void *ctx, const char *s, unsigned n, char *out, unsigned len);
    int w44;
    int (*size)(void *ctx, const char *s, unsigned n, unsigned *len);
} UniConv;
extern int check_text(UniConv *h, int pos, const char *s) __asm__("FUN_0001f73c");
extern int latin_size(const char *s, unsigned *len) __asm__("FUN_0001f924");
extern int ucs2_size(const char *s, unsigned *len) __asm__("FUN_0001f988");
extern int utf8_put(unsigned c, char **p, unsigned *n) __asm__("FUN_0001f810");
extern unsigned StarRec_PAL_strlen(const char *s);
extern void *internStarRec_PAL_malloc(unsigned n);
extern int UCS2_To_UTF8(const char *s, char *out, unsigned len);

static inline int latin_to_utf8(const char *s, char *out, unsigned len)
{
    int rc = 0;
    char *p = out;
    unsigned n = len;

    while (*s != 0 && rc == 0 && n > 1)
        rc = utf8_put((unsigned char)*s++, &p, &n);
    if (rc == 0)
        *p = 0;
    return rc;
}

int StarRecUniConv_XToUTF8(UniConv *h, const char *s, char **out, unsigned *len)
{
    int rc = 1430;
    unsigned need;

    if (h != 0) {
        need = 0;
        rc = 0;
        if (s != 0 && len != 0) {
            if ((h->checked ^ 1) & 1)
                rc = check_text(h, 0, s);
            if (rc == 0) {
                if (out == 0) {
                    if (h->kind == 1)
                        rc = latin_size(s, len);
                    else if (h->kind == 0)
                        *len = StarRec_PAL_strlen(s) + 1;
                    else if (h->kind == 2)
                        rc = ucs2_size(s, len);
                    else if (h->kind == 3)
                        rc = h->size(h->ctx, s, StarRec_PAL_strlen(s), len);
                    else
                        rc = 1429;
                } else if (*out == 0 && *len != 0) {
                    rc = 1428;
                } else {
                    if (*len == 0) {
                        if (h->kind == 1)
                            rc = latin_size(s, &need);
                        else if (h->kind == 0)
                            need = StarRec_PAL_strlen(s) + 1;
                        else if (h->kind == 2)
                            rc = ucs2_size(s, &need);
                        else if (h->kind == 3)
                            rc = h->size(h->ctx, s, StarRec_PAL_strlen(s), &need);
                    }
                    if (rc == 0) {
                        if (*len == 0) {
                            *out = internStarRec_PAL_malloc(need);
                            if (*out == 0)
                                rc = 1296;
                            else
                                *len = need;
                        }
                        if (rc == 0) {
                            if (h->kind == 1)
                                rc = latin_to_utf8(s, *out, *len);
                            else if (h->kind == 0) {
                                unsigned n = *len;
                                const char *p = s;
                                char *q = *out;

                                while (*p != 0) {
                                    if (--n == 0)
                                        break;
                                    *q++ = *p++;
                                }
                                if (n != 0)
                                    *q = 0;
                                else
                                    rc = 1409;
                            } else if (h->kind == 2)
                                rc = UCS2_To_UTF8(s, *out, *len);
                            else if (h->kind == 3)
                                rc = h->to_utf8(h->ctx, s, StarRec_PAL_strlen(s), *out, *len);
                        }
                    }
                }
            }
        } else {
            rc = 1428;
        }
    }
    return rc;
}
