/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: strlen=0x08045d20 memcpy=0x0804524c */
struct xwriter {
    int (*write)(void *arg, const char *s, int n);
    void *arg;
    int indent;
    int total;
};

extern const char str_spaces[] __asm__("s_082a1804");

unsigned strlen(const char *s);
void *memcpy(void *d, const void *s, unsigned n);
void xml_error(struct xwriter *w, const char *fmt, ...) __asm__("FUN_08080400") __attribute__((noreturn));

void xml_write(struct xwriter *w, const char *s, int n) __asm__("FUN_08080480");

void xml_write(struct xwriter *w, const char *s, int n)
{
    char buf[30];
    const char *p;
    int k;
    unsigned c;

    if (n == 0)
        n = strlen(s);
    while (n) {
        for (p = s, k = 0; *p && k < n; p++, k++)
            if (w->indent && *p == '\n') {
                k++;
                break;
            }
        if (k == 0)
            return;
        k = w->write(w->arg, s, k);
        if (k == -1)
            xml_error(w, 0);
        w->total += k;
        s += k;
        n -= k;
        if (k && s[-1] == '\n') {
            memcpy(buf, str_spaces, 30);
            for (k = 0; k < w->indent; k += c) {
                c = w->indent - k;
                if (c > 29)
                    c = 29;
                xml_write(w, buf, c);
            }
        }
    }
}
