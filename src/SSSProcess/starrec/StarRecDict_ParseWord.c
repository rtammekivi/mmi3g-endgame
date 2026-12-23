/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "starrec.h"

extern const char s_08179f18[], s_08179f1c[];

int StarRec_PAL_strncmp(const char *a, const char *b, int size);
void StarRecDict_ParseWord(struct StarRecDict *dict, int word, int *first, int *last, int *rule) __asm__("FUN_081032d4");

void StarRecDict_ParseWord(struct StarRecDict *dict, int word, int *first, int *last, int *rule)
{
    int found = 0;
    const char *name = dict->words + dict->wordOffsets[word];
    int len = StarRec_PAL_strlen(name);
    const char *end = name + len;
    const char *p;
    int from;
    int to;
    int i;
    int n;

    if (StarRec_PAL_strcmp(end - 3, s_08179f18) == 0) {
        from = 0;
        to = -1;
        len -= 8;
    } else if (StarRec_PAL_strcmp(end - 3, s_08179f1c) == 0) {
        from = 0;
        to = -2;
        len -= 8;
    } else {
        p = end - 2;
        to = 0;
        i = 1;
        while (*p >= '0' && *p <= '9') {
            to += i * (*p - '0');
            i *= 10;
            p--;
        }
        while (*p == '.')
            p--;
        from = 0;
        i = 1;
        while (*p >= '0' && *p <= '9') {
            from += i * (*p - '0');
            i *= 10;
            p--;
        }
        to++;
        len = p - name;
    }
    *first = from;
    *last = to;
    n = dict->nshared + dict->nglobal + dict->nlocal;
    for (i = 0; !found && i < n; i++) {
        if (len == StarRec_PAL_strlen(dict->text + dict->names[i].text)
            && StarRec_PAL_strncmp(name, dict->text + dict->names[i].text, len) == 0) {
            *rule = i;
            found = 1;
        }
    }
}
