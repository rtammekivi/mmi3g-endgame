/* asmtree-cflags: -gcc=2.95 -qnx -O2 -fno-builtin */
/* asmtree-syms: memcpy=0x0804524c calloc=0x08045510 strncpy=0x0804575c strdup=0x080458d0 memset=0x08045954 strcmp=0x08045a50 strlen=0x08045d20 strchr=0x08045d50 free=0x08045e64 */
#include <stdlib.h>
#include <string.h>

#define FCC(s) ((s)[0] << 24 | (s)[1] << 16 | (s)[2] << 8 | (s)[3])

struct id3_tags {
    unsigned size;
    unsigned char *cur;
    char *buf;
    char *name[100];
    unsigned char *value[100];
    int type[100];
    int len[100];
    int owned[100];
    int count;
};

struct id3_alias {
    const char *from;
    const char *to;
};

extern struct id3_alias id3v22_aliases[] __asm__("d_082c4d68");
extern const char s_pic[] __asm__("s_082a47a4");
extern const char s_albumart[] __asm__("s_082a4778");
extern const char s_tco[] __asm__("s_082a4718");
extern const char s_trk[] __asm__("s_082a47a8");
extern const char s_track[] __asm__("s_082a478c");
extern const char s_tpa[] __asm__("s_082a47ac");
extern const char s_disc[] __asm__("s_082a479c");

void mpega_utf16_to_utf8(const unsigned char *src, char *dst, int len, int le) __asm__("FUN_0808f5c0");
int mpega_parse_genre(struct id3_tags *t, char *s, int len) __asm__("FUN_08090960");

int FUN_080918a0(struct id3_tags *t)
{
    char id[4];
    char trk[6];
    char tpa[6];
    unsigned pos = 0;
    unsigned char *p;
    unsigned char *data;
    unsigned len;
    unsigned i;
    unsigned c;
    int k;
    int be = 0;

    if (t->count <= 97 && pos + 6 <= t->size) do {
        p = t->cur + pos;
        len = p[3] << 16 | p[4] << 8 | p[5];
        if (len > t->size - pos - 6)
            len = t->size - pos - 6;
        for (c = 0; c <= 2; c++)
            if (!((p[c] >= 'A' && p[c] <= 'Z') || (p[c] >= '0' && p[c] <= '9')))
                break;
        data = p + 6;
        strncpy(id, (char *)p, 3);
        id[3] = 0;
        t->type[t->count] = FCC("BINA");
        t->value[t->count] = data;
        t->len[t->count] = len;
        if (id[0] == 'T' || id[0] == 'W' || strcmp(id, s_pic) == 0) {
            switch (*data) {
            case 0:
                if (len <= 1)
                    t->len[t->count] = 0;
                else {
                    t->type[t->count] = FCC("TXT1");
                    t->value[t->count]++;
                    t->len[t->count]--;
                }
                break;
            case 1:
                if (len <= 3)
                    t->len[t->count] = 0;
                else {
                    int k = 3;
                    if (data[1] == 0xff && data[2] == 0xfe)
                        t->type[t->count] = FCC("TXT2");
                    else if (data[1] == 0xfe && data[2] == 0xff)
                        t->type[t->count] = FCC("2TXT");
                    else {
                        k = 0;
                        t->type[t->count] = FCC("2TXT");
                    }
                    t->value[t->count] += k;
                    t->len[t->count] -= k;
                }
                break;
            }
        }
        pos += len + 6;
        if (t->len[t->count] == 0 || (t->name[t->count] = strdup(id)) == NULL) {
            t->type[t->count] = 0;
            t->value[t->count] = 0;
            t->name[t->count] = 0;
            if (t->len[t->count] != 0)
                return 0;
            continue;
        }
        t->count++;
        if (strcmp(t->name[t->count - 1], s_pic) == 0) {
            unsigned char *q = t->value[t->count - 1];
            int n = t->len[t->count - 1];
            if ((t->name[t->count] = strdup(s_albumart)) == NULL)
                return 0;
            t->type[t->count] = FCC("BINA");
            while (*q && n > 0) {
                q++;
                n--;
            }
            while (!*q && n > 0) {
                q++;
                n--;
            }
            t->value[t->count] = q;
            t->owned[t->count] = 0;
            t->len[t->count] = n;
            t->count++;
        } else if (strcmp(t->name[t->count - 1], s_tco) == 0) {
            unsigned char *q = t->value[t->count - 1];
            int n = t->len[t->count - 1];
            char *b;
            if (n <= 1 || (b = calloc(1, n + 1)) == NULL)
                return 0;
            if (t->type[t->count - 1] == FCC("2TXT")) {
                mpega_utf16_to_utf8(q, b, n, be);
                t->type[t->count - 1] = FCC("UTF8");
            } else if (t->type[t->count - 1] == FCC("TXT2")) {
                mpega_utf16_to_utf8(q, b, n, !be);
                t->type[t->count - 1] = FCC("UTF8");
            } else
                memcpy(b, q, n);
            if (mpega_parse_genre(t, b, n) == 0) {
                free(b);
                return 0;
            }
            free(b);
        } else if (strcmp(t->name[t->count - 1], s_trk) == 0) {
            unsigned char *q = t->value[t->count - 1];
            unsigned n = t->len[t->count - 1];
            char *s;
            memset(trk, 0, sizeof(trk));
            if (n > 5)
                n = 5;
            strncpy(trk, (char *)q, n);
            if ((s = strchr(trk, '/')) != NULL)
                *s = 0;
            if ((t->name[t->count] = strdup(s_track)) == NULL)
                return 0;
            t->type[t->count] = t->type[t->count - 1];
            t->value[t->count] = q;
            k = t->count;
            t->len[k] = strlen(trk);
            t->owned[t->count] = 0;
            t->count++;
        } else if (strcmp(t->name[t->count - 1], s_tpa) == 0) {
            unsigned char *q = t->value[t->count - 1];
            unsigned n = t->len[t->count - 1];
            char *s;
            memset(tpa, 0, sizeof(tpa));
            if (n > 5)
                n = 5;
            strncpy(tpa, (char *)q, n);
            if ((s = strchr(tpa, '/')) != NULL)
                *s = 0;
            if ((t->name[t->count] = strdup(s_disc)) == NULL)
                return 0;
            t->type[t->count] = t->type[t->count - 1];
            t->value[t->count] = q;
            k = t->count;
            t->len[k] = strlen(tpa);
            t->owned[t->count] = 0;
            t->count++;
        } else {
            for (i = 0; i <= 22; i++) {
                if (strcmp(id3v22_aliases[i].from, t->name[t->count - 1]) == 0) {
                    if ((t->name[t->count] = strdup(id3v22_aliases[i].to)) == NULL)
                        return 0;
                    t->type[t->count] = t->type[t->count - 1];
                    t->value[t->count] = t->value[t->count - 1];
                    t->len[t->count] = t->len[t->count - 1];
                    t->count++;
                    break;
                }
            }
        }
    } while (t->count <= 97 && pos + 6 <= t->size);
    return 1;
}
