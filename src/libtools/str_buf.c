int StarRec_PAL_strlen(const char *s);
char *StarRec_PAL_strcat(char *d, const char *s);
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n);
char *StarRec_PAL_strncat(char *d, const char *s, unsigned int n);
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size);
void *internStarRec_PAL_realloc(void *p, unsigned int size);

char *str_ncopy(char *dst, char *src, unsigned int n)
{
    unsigned int len;
    char *r;

    if (dst == 0 || src == 0)
        return 0;
    if (n == 0)
        return dst;
    len = StarRec_PAL_strlen(src);
    r = StarRec_PAL_strncpy(dst, src, n);
    if (r != 0 && len >= n)
        dst[n - 1] = 0;
    return r;
}

char *str_ncat(char *dst, char *src, unsigned int n)
{
    char *r;

    if (dst == 0 || src == 0)
        return 0;
    if (n == 0)
        return dst;
    r = StarRec_PAL_strncat(dst, src, n - StarRec_PAL_strlen(dst) - 1);
    if (r != 0)
        dst[n - 1] = 0;
    return r;
}

char *str_append(char **pbuf, char *add, unsigned int *psize)
{
    unsigned int cur;
    unsigned int need;

    if (pbuf == 0 || add == 0)
        return 0;
    cur = *pbuf != 0 ? StarRec_PAL_strlen(*pbuf) : 0;
    need = cur + StarRec_PAL_strlen(add);
    if (need >= *psize) {
        *psize = need + 1;
        if (*pbuf == 0)
            *pbuf = internStarRec_PAL_calloc(1, need + 1);
        else
            *pbuf = internStarRec_PAL_realloc(*pbuf, need + 1);
        if (*pbuf == 0)
            return 0;
    }
    return StarRec_PAL_strcat(*pbuf, add);
}

int str_isdigits(char *s)
{
    if (s == 0)
        return 0;
    while (*s != 0) {
        if ((unsigned char)(*s - '0') > 9)
            return 0;
        s++;
    }
    return 1;
}

int str_isint(char *s)
{
    int k;

    if (s == 0)
        return 0;
    k = (*s == '+') | (*s == '-');
    if (k)
        s++;
    return str_isdigits(s);
}
