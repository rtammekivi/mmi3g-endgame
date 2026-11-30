#include <stdlib.h>
#include <string.h>
#include <stdint.h>

struct mpega_io {
    void *f0;
    void *f4;
    int64_t (*read)(void *h, void *buf, int64_t len);
    int64_t (*read2)(void *h, void *buf, int64_t len);
};

struct mpega_src {
    char *path;
    struct mpega_io *io;
    void *f8;
    void *handle;
};

struct mpega_id3 {
    int size;
    char *cur;
    char *buf;
    char *name[100];
    char *value[100];
    int fourcc[100];
    int len[100];
    int owned[100];
    int count;
};

extern char *id3_genres[];
extern const char s_name[] __asm__("s_081f6d38");
extern const char s_artist[] __asm__("s_081f6d2c");
extern const char s_album[] __asm__("s_081f6d20");
extern const char s_year[] __asm__("s_081f6d14");
extern const char s_track[] __asm__("s_081f6d84");
extern const char s_comment[] __asm__("s_081f6cd0");
extern const char s_genre[] __asm__("s_081f6d08");
#define S_TAG ((const char *)0x081f6da8)
#define S_EMPTY ((const char *)0x081f68bc)
#define FCC(s) ((s)[0] << 24 | (s)[1] << 16 | (s)[2] << 8 | (s)[3])
#define TXT0 FCC("TXT0")

int mpega_parse_id3v1(struct mpega_id3 *t, struct mpega_src *s)
{
    char tag[3];
    char *p;
    char *q;
    int i;
    unsigned char g;

    if (s->io->read2(s->handle, tag, 3) != 3 || strncmp(tag, S_TAG, 3) != 0)
        return 0;
    t->size = 0x89;
    p = calloc(1, t->size);
    t->cur = t->buf = p;
    if (p == NULL)
        return 0;
    memcpy(p, tag, 3);
    if (s->io->read2(s->handle, t->cur + 3, 30) != 30)
        return 0;
    t->cur[33] = 0;
    {
        char *b = p + 3;
        int j;
        for (j = 29; j >= 0 && b[j] == ' '; j--)
            b[j] = 0;
        q = b;
    }
    if ((t->name[t->count] = strdup(s_name)) == NULL)
        return 0;
    t->fourcc[t->count] = TXT0;
    t->value[t->count] = q;
    t->len[t->count] = strlen(q);
    t->count++;
    if (s->io->read2(s->handle, t->cur + 34, 30) != 30)
        return 0;
    t->cur[64] = 0;
    {
        char *b = p + 34;
        int j;
        for (j = 29; j >= 0 && b[j] == ' '; j--)
            b[j] = 0;
        q = b;
    }
    if ((t->name[t->count] = strdup(s_artist)) == NULL)
        return 0;
    t->fourcc[t->count] = TXT0;
    t->value[t->count] = q;
    t->len[t->count] = strlen(q);
    t->count++;
    if (s->io->read2(s->handle, t->cur + 65, 30) != 30)
        return 0;
    t->cur[95] = 0;
    {
        char *b = p + 65;
        int j;
        for (j = 29; j >= 0 && b[j] == ' '; j--)
            b[j] = 0;
        q = b;
    }
    if ((t->name[t->count] = strdup(s_album)) == NULL)
        return 0;
    t->fourcc[t->count] = TXT0;
    t->value[t->count] = q;
    t->len[t->count] = strlen(q);
    t->count++;
    if (s->io->read2(s->handle, t->cur + 96, 4) != 4)
        return 0;
    t->cur[100] = 0;
    if ((t->name[t->count] = strdup(s_year)) == NULL)
        return 0;
    t->fourcc[t->count] = TXT0;
    t->value[t->count] = p + 96;
    t->len[t->count] = strlen(p + 96);
    t->count++;
    if (s->io->read2(s->handle, t->cur + 101, 30) != 30)
        return 0;
    t->cur[131] = 0;
    i = 29;
    if (p[129] == 0 && p[130] != 0)
        i = 27;
    q = p + 101;
    for (; i >= 0 && q[i] == ' '; i--)
        q[i] = 0;
    if (p[129] == 0 && p[130] != 0) {
        if ((t->name[t->count] = strdup(s_track)) == NULL)
            return 0;
        t->fourcc[t->count] = TXT0;
        itoa(p[130], p + 133, 10);
        t->value[t->count] = p + 133;
        t->len[t->count] = strlen(p + 133);
        t->count++;
    }
    if ((t->name[t->count] = strdup(s_comment)) == NULL)
        return 0;
    t->fourcc[t->count] = TXT0;
    t->value[t->count] = p + 101;
    t->len[t->count] = strlen(p + 101);
    t->count++;
    if (s->io->read2(s->handle, t->cur + 132, 1) != 1)
        return 0;
    if ((t->name[t->count] = strdup(s_genre)) == NULL)
        return 0;
    t->fourcc[t->count] = TXT0;
    g = p[132];
    if (g > 147) {
        if ((t->value[t->count] = strdup(S_EMPTY)) == NULL)
            return 0;
        t->len[t->count] = 1;
        t->owned[t->count] = 1;
    } else {
        t->value[t->count] = id3_genres[g];
        t->len[t->count] = strlen(id3_genres[g]);
    }
    t->count++;
    return 1;
}
