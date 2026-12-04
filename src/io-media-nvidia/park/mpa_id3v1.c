/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: strncmp=0x0804572c calloc=0x08045510 memcpy=0x0804524c strdup=0x080458d0 strlen=0x08045d20 itoa=0x08045384 */
int strncmp(const char *a, const char *b, unsigned n);
void *calloc(unsigned n, unsigned size);
void *memcpy(void *d, const void *s, unsigned n);
char *strdup(const char *s);
unsigned strlen(const char *s);
char *itoa(int v, char *buf, int radix);

#define TRIM(s, n) \
    { \
        char *t = (s); \
        int k; \
        for (k = (n); k >= 0 && t[k] == ' '; k--) \
            t[k] = 0; \
    }

struct strm_ops {
    int pad0[3];
    long long (*read)(void *, void *, long long);
};

struct strm {
    int f0;
    struct strm_ops *ops;
    int f8;
    void *h;
};

struct mpa_meta {
    int size;
    unsigned char *data;
    void *buf;
    char *name[100];
    char *value[100];
    int type[100];
    int len[100];
    int owned[100];
    int count;
};

extern const char *const mpa_genres[] __asm__("d_082c4b08");
extern const char str_empty[] __asm__("s_082a42c4");
extern const char str_tag[] __asm__("s_082a47b0");
extern const char str_name[] __asm__("s_082a4740");
extern const char str_artist[] __asm__("s_082a4734");
extern const char str_album[] __asm__("s_082a4728");
extern const char str_year[] __asm__("s_082a471c");
extern const char str_track[] __asm__("s_082a478c");
extern const char str_comment[] __asm__("s_082a46d8");
extern const char str_genre[] __asm__("s_082a4710");

int FUN_080920a0(struct mpa_meta *m, struct strm *st)
{
    char tag[3];
    unsigned char *data;
    char **names;
    int r;
    int i;
    char *v;
    unsigned g;

    if (st->ops->read(st->h, tag, 3) != 3)
        return 0;
    if ((r = strncmp(tag, str_tag, 3)) != 0)
        return 0;
    m->size = 137;
    m->buf = data = calloc(1, 137);
    m->data = data;
    if (!data)
        return 0;
    memcpy(data, tag, 3);

    if (st->ops->read(st->h, m->data + 3, 30) != 30)
        return 0;
    m->data[33] = r;
    v = (char *)data + 3;
    TRIM(v, 29);
    names = m->name;
    if ((names[m->count] = strdup(str_name)) == 0)
        return 0;
    m->type[m->count] = 0x54585430;
    m->value[m->count] = v;
    m->len[m->count] = strlen(v);
    m->count++;

    if (st->ops->read(st->h, m->data + 34, 30) != 30)
        return 0;
    m->data[64] = 0;
    v = (char *)data + 34;
    TRIM(v, 29);
    if ((names[m->count] = strdup(str_artist)) == 0)
        return 0;
    m->type[m->count] = 0x54585430;
    m->value[m->count] = v;
    m->len[m->count] = strlen(v);
    m->count++;

    if (st->ops->read(st->h, m->data + 65, 30) != 30)
        return 0;
    m->data[95] = 0;
    v = (char *)data + 65;
    TRIM(v, 29);
    if ((names[m->count] = strdup(str_album)) == 0)
        return 0;
    m->type[m->count] = 0x54585430;
    m->value[m->count] = v;
    m->len[m->count] = strlen(v);
    m->count++;

    if (st->ops->read(st->h, m->data + 96, 4) != 4)
        return 0;
    m->data[100] = 0;
    if ((names[m->count] = strdup(str_year)) == 0)
        return 0;
    m->type[m->count] = 0x54585430;
    m->value[m->count] = (char *)data + 96;
    m->len[m->count] = strlen((char *)data + 96);
    m->count++;

    if (st->ops->read(st->h, m->data + 101, 30) != 30)
        return 0;
    m->data[131] = 0;
    i = 29;
    if (data[129] == 0 && data[130] != 0)
        i = 27;
    v = (char *)data + 101;
    TRIM(v, i);
    if (data[129] == 0 && data[130] != 0) {
        if ((names[m->count] = strdup(str_track)) == 0)
            return 0;
        m->type[m->count] = 0x54585430;
        itoa(data[130], (char *)data + 133, 10);
        m->value[m->count] = (char *)data + 133;
        m->len[m->count] = strlen((char *)data + 133);
        m->count++;
    }
    if ((names[m->count] = strdup(str_comment)) == 0)
        return 0;
    m->type[m->count] = 0x54585430;
    m->value[m->count] = v;
    m->len[m->count] = strlen(v);
    m->count++;

    if (st->ops->read(st->h, m->data + 132, 1) != 1)
        return 0;
    if ((names[m->count] = strdup(str_genre)) == 0)
        return 0;
    m->type[m->count] = 0x54585430;
    g = data[132];
    if (g > 147) {
        if ((m->value[m->count] = strdup(str_empty)) == 0)
            return 0;
        m->len[m->count] = 1;
        m->owned[m->count] = 1;
    } else {
        m->value[m->count] = (char *)mpa_genres[g];
        m->len[m->count] = strlen(mpa_genres[g]);
    }
    m->count++;
    return 1;
}
