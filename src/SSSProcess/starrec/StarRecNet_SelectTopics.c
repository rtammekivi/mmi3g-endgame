/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "starrec.h"

#define IS_SEPARATOR(c) ((_Ctype[c] & 0x144) || (c) == ',' || (c) == '|')

struct SrecTopic {
    int name;
    int first;
    int f8;
    int ncands;
    int f16;
};

struct SrecTopicWord {
    int rule;
    int f4;
};

struct SrecModels {
    char r0[188];
    int f188[4];
    unsigned int ntopics;
    char *names;
    struct SrecTopic *topics;
    int nactive;
    unsigned int *active;
    int f224[2];
    int *list;
    int nlist;
    int useNames;
    int useList;
    int f248;
    struct SrecTopicWord *words;
};

int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int size);
unsigned int hexstr2uint(const char *text);
int StarRecNet_CountCands(struct StarRecNet *net, int rule) __asm__("FUN_081021c4");
void StarRecNet_Activate(struct StarRecNet *net, int word, int rule) __asm__("FUN_081023b4");
int StarRecNet_Build(struct SrecModels *models, struct StarRecNet *net, void *spans) __asm__("FUN_08102fdc");
int StarRecNet_SelectTopics(const char *text, struct StarRecNet *net, struct SrecModels *models, void *spans)
    __asm__("FUN_0810df30");

int StarRecNet_SelectTopics(const char *text, struct StarRecNet *net, struct SrecModels *models, void *spans)
{
    int err = 0;
    char *names = models->names;
    struct SrecTopic *topics = models->topics;
    unsigned int *active;
    unsigned int num;
    struct SrecTopicWord *words = models->words;
    unsigned int n;
    unsigned int len;
    unsigned int topic;
    const char *s;
    const char *start;
    int total;
    int count;
    int last;
    int i;
    unsigned int j;
    int k;

    STARREC_FREE(models->active);
    num = 0;
    if (models->useList) {
        for (i = 0; i < models->nlist; i++)
            if (models->list[i] >= 0)
                num++;
    }
    if (!models->useList || models->useNames) {
        for (s = text; *s != 0;) {
            while (*s != 0 && IS_SEPARATOR(*s))
                s++;
            start = s;
            while (*s != 0 && !IS_SEPARATOR(*s))
                s++;
            if (start != s)
                num++;
        }
        if (num == 0)
            return 0xcd81;
    }
    active = internStarRec_PAL_calloc(num, sizeof(int));
    if (active == 0)
        return 0xcd10;
    n = 0;
    if (models->useList) {
        int m;

        for (m = 0; m < models->nlist; m++) {
            if (models->list[m] >= 0)
                active[n++] = models->list[m];
        }
    }
    if (!models->useList || models->useNames) {
        num = models->ntopics;
        for (s = text; *s != 0;) {
            while (*s != 0 && IS_SEPARATOR(*s))
                s++;
            start = s;
            while (*s != 0 && !IS_SEPARATOR(*s))
                s++;
            if (start != s) {
                int found;

                len = s - start;
                topic = num;
                if (names != 0) {
                    for (topic = 0; topic < num; topic++) {
                        if (StarRec_PAL_strlen(names + topics[topic].name) == len
                            && StarRec_PAL_strncmp(names + topics[topic].name, start, len) == 0)
                            break;
                    }
                }
                if (topic == num) {
                    int isNumber = 1;
                    unsigned int pos;

                    for (pos = 0; pos < len && isNumber; pos++) {
                        if (isNumber)
                            isNumber = _Ctype[start[pos]] & 1;
                    }
                    topic = hexstr2uint(start);
                    if (!isNumber || topic >= num) {
                        internStarRec_PAL_free(active);
                        return 0xcd82;
                    }
                }
                found = 0;
                for (j = 0; j < n; j++)
                    found = found || topic == active[j];
                if (!found)
                    active[n++] = topic;
            }
        }
    }
    models->active = active;
    models->nactive = num = n;
    total = topics[0].first;
    for (n = 0; n < num; n++) {
        topic = active[n];
        count = topics[topic].ncands;
        if (count <= 0) {
            last = topics[topic + 1].first;
            count = -count;
            for (k = topics[topic].first; k < last; k++)
                count += StarRecNet_CountCands(net, words[k].rule);
        }
        total += count;
    }
    err = StarRecNet_SetMaxCands(net, total);
    if (err == 0) {
        last = topics[0].first;
        for (k = 2; k < last; k++)
            StarRecNet_Activate(net, words[k].rule, k);
        for (n = 0; n < num; n++) {
            topic = active[n];
            last = topics[topic + 1].first;
            for (k = topics[topic].first; k < last; k++)
                StarRecNet_Activate(net, words[k].rule, k);
        }
        err = StarRecNet_Build(models, net, spans);
    }
    return err;
}
