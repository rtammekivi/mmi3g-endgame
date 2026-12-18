int StarRec_PAL_strspn(const char *s, const char *set);
int StarRec_PAL_strcspn(const char *s, const char *set);

char *str_tok(char **pp, char *delims)
{
    char *tok;

    if (*pp == 0)
        return 0;
    tok = *pp + StarRec_PAL_strspn(*pp, delims);
    *pp = tok;
    if (*tok == 0)
        return 0;
    *pp += StarRec_PAL_strcspn(tok, delims);
    if (**pp != 0) {
        **pp = 0;
        (*pp)++;
    }
    return tok;
}

char *str_lower(char *s)
{
    char *p = s;
    char *r;

    if (p == 0) {
        r = 0;
    } else {
        while (*p != 0) {
            switch (*p) {
            case -60: *p = -28; break;
            case -42: *p = -10; break;
            case -36: *p = -4; break;
            case -53: *p = -21; break;
            case -49: *p = -17; break;
            case -57: *p = -25; break;
            case -47: *p = -15; break;
            case -64: *p = -32; break;
            case -63: *p = -31; break;
            case -62: *p = -30; break;
            case -56: *p = -24; break;
            case -55: *p = -23; break;
            case -54: *p = -22; break;
            case -52: *p = -20; break;
            case -51: *p = -19; break;
            case -50: *p = -18; break;
            case -46: *p = -14; break;
            case -45: *p = -13; break;
            case -44: *p = -12; break;
            case -39: *p = -7; break;
            case -38: *p = -6; break;
            case -37: *p = -5; break;
            default:
                if ((unsigned char)(*p - 'A') <= 25)
                    *p = *p + 32;
                break;
            }
            p++;
        }
        r = s;
    }
    return r;
}

char *STRINGS_Str2Upper(char *s)
{
    char *p = s;
    char *r;

    if (p == 0) {
        r = 0;
    } else {
        for (; *p != 0; p++) {
            if ((unsigned char)(*p - 'a') <= 25)
                *p = *p - 32;
        }
        r = s;
    }
    return r;
}

char *str_skip_ws(char *s) __asm__("FUN_000235b6");

char *str_skip_ws(char *s)
{
    char *p = s;
    while ((*p == ' ' || *p == '\t') && *p != 0)
        p++;
    return p;
}
