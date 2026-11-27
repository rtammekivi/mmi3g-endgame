#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "mpega_tags.h"

extern char *id3_genres[];
extern const char s_genre[] __asm__("s_081f6d08");
extern const char s_rx[] __asm__("s_081f6d48");
extern const char s_cr[] __asm__("s_081f6d50");
extern const char s_remix[] __asm__("s_081f6d58");
extern const char s_cover[] __asm__("s_081f6d60");
#define S_EMPTY ((const char *)0x081f68bc)
#define S_SEP ((const char *)0x081f6d44)

int mpega_parse_genre(struct mpega_tags *t, char *s, int len)
{
    char *out = NULL;
    int olen = 0;
    char *end;
    char *e;
    unsigned char *p = s;
    char *nw;
    const char *name;
    int l;
    int size;
    unsigned long n;
    unsigned char *q;
    unsigned char *r;

    while (*p == ' ' || (*p == '(' && p[1] != '(')) {
        if (*p == ' ') {
            p++;
            continue;
        }
        q = p + 1;
        if (isdigit(*q)) {
            n = strtoul((char *)q, &end, 10);
            if (*end == ')') {
                p = end + 1;
                if (n <= 146)
                    name = id3_genres[n];
                else
                    name = S_EMPTY;
                l = strlen(name);
                if (out)
                    l = l + olen + 2;
                if ((nw = calloc(1, l + 1)) != NULL) {
                    if (out) {
                        memcpy(nw, out, olen);
                        free(out);
                        strcat(nw, S_SEP);
                    }
                    strcat(nw, name);
                    out = nw;
                    olen = l;
                    continue;
                }
                free(out);
                return 0;
            }
        } else if (strcmp((char *)p, s_rx) == 0 || strcmp((char *)p, s_cr) == 0) {
            name = s_cover;
            e = strchr((char *)p, ')');
            p = (unsigned char *)e + 1;
            if (p[-2] == 'X')
                name = s_remix;
            l = strlen(name);
            if (out)
                l = l + olen + 2;
            if ((nw = calloc(1, l + 1)) != NULL) {
                if (out) {
                    memcpy(nw, out, olen);
                    strcat(nw, S_SEP);
                    free(out);
                }
                strcat(nw, name);
                out = nw;
                olen = l;
                continue;
            }
            free(out);
            return 0;
        }
        p = q;
    }
    r = p + (*p == '(');
    if (out) {
        if (*r == 0 || strstr(out, (char *)r) != NULL) {
            t->value[t->count] = out;
            t->c[t->count] = olen + 1;
        } else {
            size = strlen((char *)r) + olen + 3;
            if ((nw = calloc(1, size)) != NULL) {
                memcpy(nw, out, olen);
                strcat(nw, S_SEP);
                strcat(nw, (char *)r);
                free(out);
                t->value[t->count] = nw;
                t->c[t->count] = size;
            } else {
                free(out);
                return 0;
            }
        }
    } else {
        if ((out = calloc(1, len)) == NULL)
            return 0;
        memcpy(out, s, len);
        t->value[t->count] = out;
        t->c[t->count] = len;
    }
    if ((t->name[t->count] = strdup(s_genre)) == NULL) {
        free(t->value[t->count]);
        return 0;
    }
    t->b[t->count] = t->b[t->count - 1];
    t->owned[t->count] = 1;
    t->count++;
    return 1;
}
