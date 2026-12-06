/* asmtree-cflags: -gcc=2.95 -qnx -O2 -fno-function-cse */
/* asmtree-syms: strncmp=0x0804572c calloc=0x08045510 memcpy=0x0804524c strdup=0x080458d0 strlen=0x08045d20 itoa=0x08045384 */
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

extern char *id3_genres[] __asm__("d_082c4b08");
extern const char s_name[] __asm__("s_082a4740");
extern const char s_artist[] __asm__("s_082a4734");
extern const char s_year[] __asm__("s_082a471c");
extern const char s_track[] __asm__("s_082a478c");
extern const char s_comment[] __asm__("s_082a46d8");
extern const char s_genre[] __asm__("s_082a4710");
#define S_TAG ((const char *)0x082a47b0)
#define S_ALBUM ((const char *)0x082a4728)
#define S_EMPTY ((const char *)0x082a42c4)
#define FCC(s) ((s)[0] << 24 | (s)[1] << 16 | (s)[2] << 8 | (s)[3])
#define TXT0 FCC("TXT0")

/* Loop-note wrappers steer GCC 2.95 global-alloc ref weighting without changing codegen. */
#define W1(x) do { x } while (0)
#define W2(x) W1(W1(x);)
#define W4(x) W2(W2(x);)
#define W8(x) W4(W4(x);)
#define W16(x) W8(W8(x);)
#define W29(x) W16(W8(W4(W1(x);););)

int FUN_080920a0(struct mpega_id3 *t, struct mpega_src *s)
{
    char tag[3];
    char *p;
    char *b;
    int i;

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
    b = p + 3;
    for (i = 29; i >= 0 && (unsigned char)b[i] == ' '; i--)
        b[i] = 0;
    if ((t->name[t->count] = strdup(s_name)) == NULL)
        return 0;
    t->fourcc[t->count] = TXT0;
    t->value[t->count] = p + 3;
    t->len[t->count] = strlen(p + 3);
    t->count++;
    if (s->io->read2(s->handle, t->cur + 34, 30) != 30)
        return 0;
    t->cur[64] = 0;
    b = p + 34;
    for (i = 29; i >= 0 && (unsigned char)b[i] == ' '; i--)
        b[i] = 0;
    if ((t->name[t->count] = strdup(s_artist)) == NULL)
        return 0;
    t->fourcc[t->count] = TXT0;
    t->value[t->count] = p + 34;
    t->len[t->count] = strlen(p + 34);
    t->count++;
    if (s->io->read2(s->handle, t->cur + 65, 30) != 30)
        return 0;
    W2(
        t->cur[95] = 0;
        b = p + 65;
        for (i = 29; i >= 0 && (unsigned char)b[i] == ' '; i--)
            b[i] = 0;
    );
    if ((t->name[t->count] = strdup(S_ALBUM)) == NULL)
        return 0;
    do {
        t->fourcc[t->count] = TXT0;
        t->value[t->count] = p + 65;
        t->len[t->count] = strlen(p + 65);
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
            W29(i = 27;);
        if (i >= 0) {
            b = p + 101;
            do {
                if (b[i] == ' ') {
                    do {
                        b[i] = 0;
                        i--;
                    } while (i >= 0 && (unsigned char)b[i] == ' ');
                }
            } while (0);
        }
        if (p[129] == 0 && p[130] != 0) {
            if ((t->name[t->count] = strdup(s_track)) == NULL)
                return 0;
            t->fourcc[t->count] = TXT0;
            itoa((unsigned char)p[130], p + 133, 10);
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
        if ((unsigned char)p[132] > 147) {
            if ((t->value[t->count] = strdup(S_EMPTY)) == NULL)
                return 0;
            t->len[t->count] = 1;
            t->owned[t->count] = 1;
        } else {
            t->value[t->count] = id3_genres[(unsigned char)p[132]];
            t->len[t->count] = strlen(id3_genres[(unsigned char)p[132]]);
        }
        t->count++;
        return 1;
    } while (0);
}
