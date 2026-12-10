int StarRec_PAL_strlen(const char *s);
char *StarRec_PAL_strcpy(char *d, const char *s);
void *StarRec_PAL_memmove(void *d, const void *s, unsigned int n);
void *internStarRec_PAL_malloc(unsigned int size);
extern char *str_skip_ws(char *s) __asm__("FUN_000235b6");

#define WS(c) (c == 0 || c == '\n' || c == '\r' || c == ' ' || c == '\t')

char *str_rtrim(char *s)
{
    char *p = s + StarRec_PAL_strlen(s);

    while (WS(*p)) {
        if (p <= s)
            break;
        p--;
    }
    if (!WS(*p))
        p++;
    *p = 0;
    return s;
}

char *str_trim(char *s)
{
    return str_rtrim(str_skip_ws(s));
}

char *str_nospace(char *s)
{
    char *p = s;
    char *q;

    while (*p != 0) {
        if (*p == ' ') {
            q = p + 1;
            StarRec_PAL_memmove(p, q, StarRec_PAL_strlen(q) + 1);
        } else {
            p++;
        }
    }
    return s;
}

char *str_unescape(char *s)
{
    char *p = s;
    char *q;

    while (*p != 0) {
        if (*p == '\\') {
            q = p + 1;
            if (*q == '"')
                StarRec_PAL_memmove(p, q, StarRec_PAL_strlen(q) + 1);
        }
        p++;
    }
    return s;
}

char *str_escape(char *s)
{
    char *p = s;
    char *q;

    while (*p != 0) {
        if (*p == '"') {
            q = p + 1;
            StarRec_PAL_memmove(q, p, StarRec_PAL_strlen(p) + 1);
            *p = '\\';
            p = q;
        }
        p++;
    }
    return s;
}

char *STRINGS_Store(char *s)
{
    char *r = 0;

    if (s != 0) {
        r = internStarRec_PAL_malloc(StarRec_PAL_strlen(s) + 1);
        if (r != 0)
            StarRec_PAL_strcpy(r, s);
    }
    return r;
}
