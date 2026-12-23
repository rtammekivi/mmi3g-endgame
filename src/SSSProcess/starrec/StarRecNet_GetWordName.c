/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "starrec.h"

extern char s_08179ef4[], s_08179f00[], s_08179f4c[];

int StarRec_PAL_sprintf(char *dest, const char *format, ...);
char *StarRec_PAL_strncpy(char *dest, const char *src, unsigned int size);
struct SrecRule {
    void *tree;
    int used;
    int size;
    int *offsets;
    char *names;
    void *slots;
    int nslots;
};

char *StarRecNet_GetWordName(struct StarRecNet *net, int word) __asm__("FUN_08103f58");

char *StarRecNet_GetWordName(struct StarRecNet *net, int word)
{
    int total = net->f12;
    int n;

    if (word > total || word < 0)
        return s_08179ef4;
    if (word >= net->nplain) {
        n = net->nlocal + net->nglobal + net->nshared;
        if (word >= net->f24) {
            if (n > 0) {
                struct StarRecRange *ranges;
                struct SrecRule *rules;
                int found;
                int i;

                word -= net->f24 - net->nplain;
                ranges = net->ranges;
                if (word >= ranges[0].first && word < net->ntotal) {
                    rules = (struct SrecRule *)net->rules;
                    found = 0;
                    i = 0;
                    while (i < n && !found) {
                        if (ranges[i].first <= word && ranges[i].first + ranges[i].count > word)
                            found = 1;
                        else
                            i++;
                    }
                    if (!found && i == n)
                        return s_08179ef4;
                    if (net->flags[word] & 2) {
                        word -= ranges[i].first;
                        return rules[i].names + rules[i].offsets[word];
                    } else {
                        char number[20];
                        char *name = net->text + net->names[i].text;
                        int len = StarRec_PAL_strlen(name);
                        int size;
                        char *p;
    
                        StarRec_PAL_sprintf(number, s_08179f4c, word - ranges[i].first);
                        size = StarRec_PAL_strlen(number);
                        if (len + size + 2 > net->nameSize) {
                            net->nameSize += 300;
                            net->name = internStarRec_PAL_realloc(net->name, net->nameSize);
                        }
                        StarRec_PAL_memset(net->name, 0, net->nameSize);
                        p = net->name;
                        StarRec_PAL_strncpy(p, name, len);
                        p += len;
                        *p++ = '[';
                        StarRec_PAL_strncpy(p, number, size);
                        p[size] = ']';
                        return net->name;
                    }
                }
                return s_08179ef4;
            }
        } else if (word <= net->nwords) {
            return s_08179f00;
        }
    }
    return net->words + net->wordOffsets[word];
}
