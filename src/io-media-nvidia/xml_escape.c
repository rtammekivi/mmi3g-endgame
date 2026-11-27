/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: strlen=0x08045d20 mbtowc=0x08045e28 __get_errno_ptr=0x08045684 sprintf=0x08045aec strcpy=0x08044fb8 */
extern const char str_amp[] __asm__("s_082a17b0");
extern const char str_lt[] __asm__("s_082a17b8");
extern const char str_gt[] __asm__("s_082a17c0");
extern const char str_apos[] __asm__("s_082a17c8");
extern const char str_quot[] __asm__("s_082a17d0");
extern const char fmt_hex[] __asm__("s_082a17d8");

typedef unsigned wchar_t;

unsigned strlen(const char *s);
int mbtowc(wchar_t *wc, const char *s, unsigned n);
int *__get_errno_ptr(void);
int sprintf(char *buf, const char *fmt, ...);
char *strcpy(char *d, const char *s);

int xml_escape(const char *s, int n, char *out, unsigned max) __asm__("FUN_0807f700");

int xml_escape(const char *s, int n, char *out, unsigned max)
{
    char buf[20];
    wchar_t wc;
    unsigned len;
    unsigned k;
    const char *str;
    unsigned need;

    if (n == 0)
        n = strlen(s);
    if ((int)max > 0)
        *out = 0;
    mbtowc(0, 0, 0);
    len = 0;
    if (n) do {
        k = mbtowc(&wc, s, n);
        if (k == 0 || k == -2)
            break;
        if (k == -1)
            return -1;
        s += k;
        n -= k;
        switch (wc) {
        case '&':
            str = str_amp;
            k = 5;
            break;
        case '<':
            str = str_lt;
            k = 4;
            break;
        case '>':
            str = str_gt;
            k = 4;
            break;
        case '\'':
            str = str_apos;
            k = 6;
            break;
        case '"':
            str = str_quot;
            k = 6;
            break;
        default:
            if (wc <= 31 && wc != 9 && wc != 10 && wc != 13) {
                *__get_errno_ptr() = 22;
                return -1;
            }
            str = buf;
            if (wc <= 126) {
                buf[0] = wc;
                buf[1] = 0;
                k = 1;
            } else
                k = sprintf(buf, fmt_hex, wc);
            break;
        }
        need = len + 1;
        if (max - need >= k)
            strcpy(out + len, str);
        len += k;
    } while (n);
    return len;
}
