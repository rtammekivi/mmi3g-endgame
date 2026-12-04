/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: _Ctype=0x083805a0 strtoul=0x08045378 strlen=0x08045d20 calloc=0x08045510 memcpy=0x0804524c free=0x08045e64 strcat=0x080455a0 strcmp=0x08045a50 strchr=0x08045d50 strstr=0x080456cc strdup=0x080458d0 */
extern const short *_Ctype;
unsigned long strtoul(const char *s, char **end, int base);
unsigned strlen(const char *s);
void *calloc(unsigned n, unsigned size);
void *memcpy(void *d, const void *s, unsigned n);
void free(void *p);
char *strcat(char *d, const char *s);
int strcmp(const char *a, const char *b);
char *strchr(const char *s, int c);
char *strstr(const char *s, const char *t);
char *strdup(const char *s);

struct mpa_meta {
    int pad0[2];
    void *buf;
    char *name[100];
    char *value[100];
    int x32c[100];
    int len[100];
    int owned[100];
    int count;
};

extern const char *const mpa_genres[] __asm__("d_082c4b08");
extern const char str_empty[] __asm__("s_082a42c4");
extern const char str_comma[] __asm__("s_082a474c");
extern const char str_rx[] __asm__("s_082a4750");
extern const char str_cr[] __asm__("s_082a4758");
extern const char str_remix[] __asm__("s_082a4760");
extern const char str_cover[] __asm__("s_082a4768");
extern const char str_genre[] __asm__("s_082a4710");

int FUN_08090960(struct mpa_meta *m, unsigned char *s, int len)
{
    char *end;
    char *out;
    int outlen;
    unsigned char *p;
    unsigned char *q;
    const char *name;
    char *buf;
    int n;
    int total;
    unsigned long g;

    out = 0;
    outlen = 0;
    p = s;
    while (*p == ' ' || (*p == '(' && p[1] != '(')) {
        if (*p == ' ') {
            p++;
            continue;
        }
        q = p + 1;
        if (_Ctype[(unsigned char)*q] & 0x20) {
            g = strtoul((char *)q, &end, 10);
            if (*end == ')') {
                p = (unsigned char *)end + 1;
                if (g <= 146)
                    name = mpa_genres[g];
                else
                    name = str_empty;
                n = strlen(name);
                if (out)
                    n = n + outlen + 2;
                buf = calloc(1, n + 1);
                if (buf) {
                    if (out) {
                        memcpy(buf, out, outlen);
                        free(out);
                        strcat(buf, str_comma);
                    }
                    strcat(buf, name);
                    out = buf;
                    outlen = n;
                } else {
                    free(out);
                    return 0;
                }
            } else
                p = q;
        } else if (strcmp((char *)p, str_rx) == 0 || strcmp((char *)p, str_cr) == 0) {
            name = str_cover;
            p = (unsigned char *)strchr((char *)p, ')') + 1;
            if (p[-2] == 'X')
                name = str_remix;
            n = strlen(name);
            if (out)
                n = n + outlen + 2;
            buf = calloc(1, n + 1);
            if (buf) {
                if (out) {
                    memcpy(buf, out, outlen);
                    strcat(buf, str_comma);
                    free(out);
                }
                strcat(buf, name);
                out = buf;
                outlen = n;
            } else {
                free(out);
                return 0;
            }
        } else
            p = q;
    }
    name = (char *)p + (*p == '(');
    if (out) {
        if (*name == 0 || strstr(out, name)) {
            m->value[m->count] = out;
            m->len[m->count] = outlen + 1;
        } else {
            total = strlen(name) + outlen + 3;
            buf = calloc(1, total);
            if (buf) {
                memcpy(buf, out, outlen);
                strcat(buf, str_comma);
                strcat(buf, name);
                free(out);
                m->value[m->count] = buf;
                m->len[m->count] = total;
            } else {
                free(out);
                return 0;
            }
        }
    } else {
        out = calloc(1, len);
        if (out) {
            memcpy(out, s, len);
            m->value[m->count] = out;
            m->len[m->count] = len;
        } else
            return 0;
    }
    if ((m->name[m->count] = strdup(str_genre)) == 0) {
        free(m->value[m->count]);
        return 0;
    }
    m->x32c[m->count] = m->x32c[m->count - 1];
    m->owned[m->count] = 1;
    m->count++;
    return 1;
}
