typedef struct Norm {
    void *f0;
    void *f4;
    void *f8;
    void *f12;
} Norm;

extern void internStarRec_PAL_free(void *ptr);
extern int UniConv_Normalization(Norm *h, const char *a, void **out, void *c);
extern unsigned int StarRec_PAL_strlen(const char *s);

int UniConv_Normalization_Deinit(Norm *h)
{
    if (h == 0)
        return 0x501;
    internStarRec_PAL_free(h->f4);
    internStarRec_PAL_free(h->f8);
    internStarRec_PAL_free(h->f12);
    internStarRec_PAL_free(h);
    return 0;
}

int UniConv_Normalization_Copy(Norm *h, const char *a, char *buf, unsigned int size, void *c)
{
    const char *str;
    int rc;
    unsigned int len;

    if (buf == 0)
        return 0x501;
    rc = UniConv_Normalization(h, a, (void **)&str, c);
    if (rc == 0) {
        len = StarRec_PAL_strlen(str);
        if (len >= size)
            return 0x581;
        buf[len] = 0;
        if (len != 0) {
            do {
                len--;
                buf[len] = str[len];
            } while (len != 0);
        }
    }
    return rc;
}
