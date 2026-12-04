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

extern struct id3_alias id3v2_aliases[] __asm__("d_082c4d68");
extern const char s_apic[] __asm__("s_082a4770");
extern const char s_albumart[] __asm__("s_082a4778");
extern const char s_tcon[] __asm__("s_082a46e8");
extern const char s_trck[] __asm__("s_082a4784");
extern const char s_track[] __asm__("s_082a478c");
extern const char s_tpos[] __asm__("s_082a4794");
extern const char s_disc[] __asm__("s_082a479c");

void mpega_utf16_to_utf8(const unsigned char *src, char *dst, int len, int le) __asm__("FUN_0808f5c0");
int mpega_parse_genre(struct id3_tags *t, char *s, int len) __asm__("FUN_08090960");
char *mpega_memdup(const void *src, int len) __asm__("FUN_08090860");

int mpega_parse_id3v2(struct id3_tags *t, int v4) __asm__("FUN_08090d60");

int mpega_parse_id3v2(struct id3_tags *t, int v4)
{
    char id[5];
    unsigned pos = 0;
    unsigned char *p;
    unsigned char *data;
    unsigned len;
    unsigned i;
    unsigned c;
    int k;
    int be = 0;

    if (t->count <= 97 && pos + 10 <= t->size) do {
        p = t->cur + pos;
        len = p[4] << 24 | p[5] << 16 | p[6] << 8 | p[7];
        if (len > t->size - pos - 10)
            len = t->size - pos - 10;
        for (c = 0; c <= 3; c++)
            if (!((p[c] >= 'A' && p[c] <= 'Z') || (p[c] >= '0' && p[c] <= '9')))
                break;
        data = p + 10;
        strncpy(id, (char *)p, 4);
        id[4] = 0;
        t->type[t->count] = FCC("BINA");
        t->value[t->count] = data;
        t->len[t->count] = len;
        if (id[0] == 'T' || id[0] == 'W' || strcmp(id, s_apic) == 0) {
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
                    if (data[1] == 0xff && data[2] == 0xfe)
                        t->type[t->count] = FCC("TXT2");
                    else if (data[1] == 0xfe && data[2] == 0xff)
                        t->type[t->count] = FCC("2TXT");
                    else {
                        t->len[t->count] = 0;
                        break;
                    }
                    t->value[t->count] += 3;
                    t->len[t->count] -= 3;
                }
                break;
            case 2:
                if (v4) {
                    if (len <= 1)
                        t->len[t->count] = 0;
                    else {
                        t->type[t->count] = FCC("2TXT");
                        t->value[t->count]++;
                        t->len[t->count]--;
                    }
                }
                break;
            case 3:
                if (v4) {
                    if (len <= 1)
                        t->len[t->count] = 0;
                    else {
                        t->type[t->count] = FCC("UTF8");
                        if (len >= 4 && data[1] == 0xef && data[2] == 0xbb && data[3] == 0xbf) {
                            t->value[t->count] += 4;
                            t->len[t->count] -= 4;
                        } else {
                            t->value[t->count]++;
                            t->len[t->count]--;
                        }
                    }
                }
                break;
            }
        }
        pos += len + 10;
        if (t->len[t->count] == 0 || (t->name[t->count] = strdup(id)) == NULL) {
            t->type[t->count] = 0;
            t->value[t->count] = 0;
            t->name[t->count] = 0;
            if (t->len[t->count] != 0)
                return 0;
            continue;
        }
        t->count++;
        if (strcmp(t->name[t->count - 1], s_apic) == 0) {
            unsigned char *q = t->value[t->count - 1];
            unsigned n = t->len[t->count - 1];
            if ((t->name[t->count] = strdup(s_albumart)) == NULL)
                return 0;
            while (n != 0 && *q) {
                q++;
                n--;
            }
            if (n != 0)
                q++;
            if (t->type[t->count - 1] == FCC("2TXT") || t->type[t->count - 1] == FCC("TXT2")) {
                while (n > 1 && (q[0] || q[1])) {
                    q += 2;
                    n -= 2;
                }
            } else {
                while (n != 0 && *q) {
                    q++;
                    n--;
                }
            }
            while (n != 0 && !*q) {
                q++;
                n--;
            }
            t->value[t->count] = q;
            t->owned[t->count] = 0;
            t->len[t->count] = n;
            t->type[t->count] = FCC("BINA");
            t->count++;
        } else if (strcmp(t->name[t->count - 1], s_tcon) == 0) {
            unsigned char *q = t->value[t->count - 1];
            int sz = t->len[t->count - 1];
            char *b;
            if (sz <= 1 || (b = calloc(1, sz + 1)) == NULL)
                return 0;
            if (t->type[t->count - 1] == FCC("2TXT")) {
                mpega_utf16_to_utf8(q, b, sz, be);
                t->type[t->count - 1] = FCC("UTF8");
            } else if (t->type[t->count - 1] == FCC("TXT2")) {
                mpega_utf16_to_utf8(q, b, sz, !be);
                t->type[t->count - 1] = FCC("UTF8");
            } else
                memcpy(b, q, sz);
            if (mpega_parse_genre(t, b, sz) == 0) {
                free(b);
                return 0;
            }
            free(b);
        } else if (strcmp(t->name[t->count - 1], s_trck) == 0) {
            unsigned char *q = t->value[t->count - 1];
            unsigned n = t->len[t->count - 1];
            char *s;
            char trk[6] = {0};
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
        } else if (strcmp(t->name[t->count - 1], s_tpos) == 0) {
            unsigned char *q = t->value[t->count - 1];
            unsigned n = t->len[t->count - 1];
            char *s;
            char tpa[6] = {0};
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
                if (strcmp(id3v2_aliases[i].from, t->name[t->count - 1]) == 0) {
                    if ((t->name[t->count] = strdup(id3v2_aliases[i].to)) == NULL)
                        return 0;
                    t->type[t->count] = t->type[t->count - 1];
                    if (t->type[t->count] == FCC("TXT1")) {
                        char *s = (char *)t->value[t->count - 1];
                        int k;
                        if (i >= 10 && i <= 12) {
                            for (k = 0; k < t->len[t->count - 1] && s[k]; k++)
                                ;
                            k++;
                            if (k == 4)
                                for (; k < t->len[t->count - 1] && s[k]; k++)
                                    ;
                            for (k = k - 1; k >= 0 && s[k] == ' '; k--)
                                ;
                            k++;
                            if ((t->value[t->count] = (unsigned char *)mpega_memdup(s, k + 1)) == NULL) {
                                free(t->name[t->count]);
                                t->name[t->count] = 0;
                                return 0;
                            }
                            t->value[t->count][k] = 0;
                            t->owned[t->count] = 1;
                            t->len[t->count] = k + 1;
                        } else {
                            for (k = 0; k < t->len[t->count - 1] && s[k]; k++)
                                ;
                            for (k = k - 1; k >= 0 && s[k] == ' '; k--)
                                ;
                            k++;
                            if ((t->value[t->count] = (unsigned char *)mpega_memdup(s, k + 1)) == NULL) {
                                free(t->name[t->count]);
                                t->name[t->count] = 0;
                                return 0;
                            }
                            t->value[t->count][k] = 0;
                            t->owned[t->count] = 1;
                            t->len[t->count] = k + 1;
                        }
                    } else {
                        t->value[t->count] = t->value[t->count - 1];
                        t->len[t->count] = t->len[t->count - 1];
                    }
                    t->count++;
                    break;
                }
            }
        }
    } while (t->count <= 97 && pos + 10 <= t->size);
    return 1;
}
