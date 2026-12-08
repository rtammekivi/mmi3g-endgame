/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
char *StarRec_PAL_strrchr(const char *s, int c) __asm__("FUN_080491d4");
int GPhoneParse_SkipSpaces(char **p, int *status) __asm__("FUN_08163984");
int GPhoneParse_Char(char **p, int *status, char c) __asm__("FUN_081639ac");

int GPhoneParse_QuotedText(char **p, int *status, char *buf, int max, char sep) __asm__("FUN_08163c4c");

int GPhoneParse_QuotedText(char **p, int *status, char *buf, int max, char sep)
{
    register int n __asm__("r11") = 0;
    int ret = 0;
    int quoted = 0;
    int more;
    char *q;

    if (*status != 1)
        return 0;
    if (**p == '"') {
        if (sep == 0) {
            (*p)++;
            q = StarRec_PAL_strrchr(*p, '"');
            if (q == 0)
                *status = 2;
            else
                while (q != *p) {
                    buf[n++] = **p;
                    if (n >= max) {
                        *status = 2;
                        n = 0;
                        break;
                    }
                    (*p)++;
                }
        } else {
            (*p)++;
            more = 1;
            while (more) {
                while ((quoted || **p != '"') && **p != 0 && n < max) {
                    quoted = 0;
                    buf[n] = **p;
                    n++;
                    (*p)++;
                }
                if (n >= max) {
                    *status = 2;
                    n = 0;
                    more = 0;
                } else if (**p == 0) {
                    while (n > 0 && **p != '"') {
                        if (**p == '\n' || **p == '\r' || **p == ' ' || **p == '\t' || **p == 0) {
                            n--;
                            (*p)--;
                        } else
                            break;
                    }
                    if (n == 0 && **p == '"')
                        ;
                    else if (n > 0 && **p == '"')
                        (*p)--;
                    else {
                        *status = 2;
                        n = 0;
                    }
                    more = 0;
                } else {
                    q = *p;
                    for (q++; *q != sep && *q != 0 && (*q == ' ' || *q == '\t'); q++)
                        ;
                    if (*q != sep)
                        quoted = 1;
                    else {
                        q++;
                        while (*q != '"' && *q != 0 && (*q == ' ' || *q == '\t'))
                            q++;
                        if (*q == 0)
                            more = 0;
                        else if (*q == '"') {
                            q++;
                            while (*q != '"' && *q != 0)
                                q++;
                            if (*q == '"')
                                more = 0;
                            else
                                quoted = 1;
                        } else {
                            while (*q != '"' && *q != 0)
                                q++;
                            if (*q == 0)
                                more = 0;
                            else if (*q == '"')
                                quoted = 1;
                        }
                    }
                }
            }
        }
        if (*status == 1) {
            (*p)++;
            GPhoneParse_SkipSpaces(p, status);
            ret = GPhoneParse_Char(p, status, sep);
        }
    } else
        *status = 2;
    buf[n] = 0;
    return ret;
}
