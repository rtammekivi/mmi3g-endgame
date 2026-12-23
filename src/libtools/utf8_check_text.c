typedef struct UniConv {
    int w0;
    int kind;
    int w8;
    int line;
    int col;
} UniConv;

extern int utf8_get(const char **p, unsigned *c) __asm__("FUN_0001f6a0");
int check_text(UniConv *h, int pos, const char *s) __asm__("FUN_0001f73c");

int check_text(UniConv *h, int pos, const char *s)
{
    int rc = 0;
    int line = 1;
    int bad = 0;
    int col = 1;
    const char *p;
    unsigned c = 0;

    if (h == 0)
        rc = 1430;
    else if (s == 0)
        rc = 1428;
    else {
        int kind = h->kind;

        if (pos != 0)
            kind = 0;
        if (kind == 0) {
            p = s;
            while (*p != 0 && bad == 0) {
                if (*s == '\n') {
                    p = s + 1;
                    col = 1;
                    line++;
                } else if (utf8_get(&p, &c) != 0) {
                    bad = 1;
                    rc = 1411;
                } else {
                    col++;
                }
                s = p;
            }
        }
        if (bad == 0)
            h->line = 0;
        else
            h->line = line;
        if (bad == 0)
            h->col = 0;
        else
            h->col = col;
    }
    return rc;
}
