typedef struct UniConv {
    int w0;
    int kind;
    int w8[3];
    int checked;
    void *ctx;
    int w28[2];
    int (*from_utf8)(void *ctx, const char *s, char *out, unsigned len, unsigned *n);
    int w40;
    int (*size)(void *ctx, const char *s, unsigned *len);
} UniConv;
extern int check_text(UniConv *h, int pos, const char *s) __asm__("FUN_0001f73c");
extern int latin_size(const char *s, unsigned *len) __asm__("FUN_0001f8f0");
extern int ucs2_size(const char *s, unsigned *len) __asm__("FUN_0001f950");
extern int utf8_get(const char **p, unsigned *c) __asm__("FUN_0001f6a0");
extern unsigned StarRec_PAL_strlen(const char *s);
extern char *StarRec_PAL_strcpy(char *d, const char *s);
extern void *internStarRec_PAL_malloc(unsigned n);
extern void internStarRec_PAL_free(void *p);

static inline int utf8_to_latin(const char *str, char *out, unsigned *plen)
{
    int rc = 0;
    const char *s = str;
    int len = *plen;
    unsigned c;

    while (*s != 0 && rc == 0) {
        rc = utf8_get(&s, &c);
        if (rc == 0) {
            if (c > 255)
                c = 26;
            len--;
            if (len < 0)
                rc = 1409;
            else
                *out++ = c;
        }
    }
    if (rc == 0) {
        if (len <= 0)
            rc = 1409;
        *out = 0;
    }
    return rc;
}

static inline int utf8_to_ucs2(const char *str, unsigned short *out, unsigned *plen)
{
    int rc = 0;
    const char *s = str;
    int len = *plen;
    unsigned c;

    while (*s != 0 && rc == 0) {
        rc = utf8_get(&s, &c);
        if (rc == 0) {
            if (c > 0xffff)
                c = 0xfffd;
            len -= 2;
            if (len < 0)
                rc = 1428;
            else
                *out++ = c;
        }
    }
    if (len <= 1)
        rc = 1409;
    else
        *out = 0;
    return rc;
}

int StarRecUniConv_UTF8ToX(UniConv *h, const char *s, char **out, unsigned *len)
{
    int rc = 1430;
    unsigned need;

    if (h != 0) {
        need = 0;
        rc = 0;
        if (s != 0 && len != 0) {
            if ((h->checked ^ 1) & 1)
                rc = check_text(h, 1, s);
            if (rc == 0) {
                if (out == 0) {
                    if (h->kind == 1)
                        rc = latin_size(s, len);
                    else if (h->kind == 0)
                        *len = StarRec_PAL_strlen(s) + 1;
                    else if (h->kind == 2)
                        rc = ucs2_size(s, len);
                    else if (h->kind == 3) {
                        rc = h->size(h->ctx, s, len);
                        if (rc == 0)
                            *len += 1;
                    } else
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
                        else if (h->kind == 3) {
                            rc = h->size(h->ctx, s, &need);
                            if (rc == 0)
                                need += 1;
                        }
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
                                rc = utf8_to_latin(s, *out, len);
                            else if (h->kind == 0) {
                                char *r = StarRec_PAL_strcpy(*out, s);
                                if (r == 0) {
                                    rc = 1428;
                                    internStarRec_PAL_free(*out);
                                    *out = 0;
                                }
                            } else if (h->kind == 2)
                                rc = utf8_to_ucs2(s, (unsigned short *)*out, len);
                            else if (h->kind == 3) {
                                unsigned n;

                                rc = h->from_utf8(h->ctx, s, *out, *len - 1, &n);
                                if (rc == 0)
                                    (*out)[n] = 0;
                            }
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
