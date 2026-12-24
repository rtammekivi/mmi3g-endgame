/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "spellm.h"

struct SpellmNode {
    int from;
    int unit;
    int cost;
    int f12;
    int f16;
    int next;
};

#define MIN(a, b) ((a) < (b) ? (a) : (b))

int TtsUtil_1827(struct Spellm *spellm, int a1) __asm__("FUN_080d2e18");
void TtsData_FindPhone(struct Spellm *spellm, int key, unsigned short *first, unsigned short *second)
    __asm__("FUN_080cd632");
int Spellm_AddMatch(struct Spellm *spellm, int *word, short score, short total, int symbol,
    int id) __asm__("FUN_080d4f70");
int Spellm_MatchWord(struct Spellm *spellm, int id, int symbol, int size) __asm__("FUN_080d5214");

int Spellm_MatchWord(struct Spellm *spellm, int id, int symbol, int size)
{
    unsigned short units[2];
    int stride;
    unsigned char *table;
    unsigned char *prevCosts;
    unsigned char *costs;
    unsigned short *cur;
    unsigned short *rows;
    unsigned short *text;
    int num;
    int width;
    struct SpellmRules *rules;
    short *first;
    short *last;
    int max;
    unsigned short *limit;
    int maxLength;
    unsigned int best;
    int length;
    int *done;
    int *bad;
    int final;
    int *word;
    int i;
    int start;
    unsigned short *prev;
    unsigned short *cell;
    unsigned short *starts;
    unsigned short score;
    int before;
    int row;
    int j;
    int k;
    int n;
    int u;
    struct SpellmNode *node;
    int from;
    int cost;
    int last76;
    unsigned short skip;
    unsigned short stay;
    unsigned short same;
    int m;
    int p;
    int ret;

    ret = TtsUtil_1827(spellm, -1);
    if (ret != 0)
        return ret;
    if (spellm->f108 > 5000000)
        return 5;
    word = spellm->f136;
    starts = spellm->f140;
    start = starts[size];
    text = spellm->f132;
    rows = spellm->f144;
    cur = rows;
    num = spellm->rules.num;
    stride = spellm->f184 + 1;
    table = spellm->f96;
    last76 = spellm->f76 - 1;
    width = spellm->f100[0];
    limit = (unsigned short *)&spellm->f64;
    maxLength = spellm->f160;
    bad = &spellm->f68;
    done = &spellm->f100[1];
    rules = &spellm->rules;
    final = rules->f4;
    max = last76 * 3;
    first = spellm->f188;
    last = spellm->f192;
    n = start;
    while (word[size] != 0) {
        TtsData_FindPhone(spellm, word[size++], &units[0], &units[1]);
        for (u = 0; u < 2; u++) {
            if (units[u] <= spellm->f76 && n < maxLength - 1)
                text[n++] = units[u];
        }
        starts[size] = n;
    }
    text[n] = last76 + 1;
    word[size] = 0;
    row = start;
    if (row == 0) {
        if (n == 0)
            *done = 0;
        prevCosts = table + width * text[0];
        prev = rows;
        prev[0] = row;
        cell = prev + 1;
        for (i = 0; i < num; cell++, i++) {
            node = &((struct SpellmNode *)rules->list)[i];
            cost = node->cost;
            from = node->from;
            if (from == 1) {
                if (cost > max)
                    *cell = 0;
                else
                    *cell = prevCosts[cost + 1];
            } else {
                *cell = 15001;
                k = last[from];
                for (j = first[from]; j <= k; j++) {
                    if (cost > max)
                        stay = prev[j + 1];
                    else
                        stay = prev[j + 1] + prevCosts[cost + 1];
                    if (stay < *cell)
                        *cell = stay;
                }
            }
        }
        row++;
        *bad = maxLength + 1;
    } else {
        if (row > *bad)
            goto check;
        *bad = maxLength + 1;
    }
    if (row < *done)
        *done = row;
    length = n;
    for (before = row - 1; row <= length; before = row, row++) {
        *done = row;
        prevCosts = table + width * text[before];
        prev = rows + stride * before;
        cur = rows + stride * row;
        *cur = prev[0] + prevCosts[width - 1];
        costs = table + width * text[row];
        cell = cur;
        for (i = 0, best = *cur; i < num; i++) {
            node = &((struct SpellmNode *)rules->list)[i];
            cost = node->cost;
            from = node->from;
            if (from == 1) {
                if (cost > max) {
                    stay = cur[0];
                    same = 15001;
                    skip = same;
                } else {
                    skip = prev[0] + prevCosts[cost];
                    stay = cur[0] + costs[cost + 1];
                    same = prev[i + 1] + prevCosts[cost + 2];
                }
            } else {
                m = first[from] + 1;
                k = last[from];
                same = prev[i + 1] + prevCosts[cost + 2];
                skip = prev[m] + prevCosts[cost];
                stay = cur[m] + costs[cost + 1];
                while (m++ <= k) {
                    skip = MIN(skip, (unsigned short)(prev[m] + prevCosts[cost]));
                    stay = MIN(stay, (unsigned short)(cur[m] + costs[cost + 1]));
                }
            }
            cell++;
            if (skip >= stay) {
                if (stay <= same) {
                    *cell = stay;
                } else {
                    *cell = same;
                    if (*cell < best)
                        best = *cell;
                }
            } else {
                if (skip < same)
                    *cell = skip;
                else
                    *cell = same;
                if (*cell < best)
                    best = *cell;
            }
        }
        if (*limit < best) {
            *bad = row;
            goto check;
        }
    }
    goto rate;
check:
    if (spellm->f36 == 0) {
        spellm->f108++;
        return 0;
    }
rate:
    score = 15001;
    p = *done;
    prev = rows + stride * p + 1;
    m = first[final];
    k = last[final];
    do {
        for (j = m; j <= k; j++) {
            if (prev[j] < score)
                score = prev[j];
        }
        p--;
        prev -= stride;
    } while (p >= 0 && spellm->f36 != 0);
    if (score <= *limit) {
        if (spellm->f48 != 0 && symbol != 0) {
            unsigned int extra = (unsigned int)(spellm->f48 * symbol) >> 10;

            if (extra > 15000)
                extra = 15000;
            score += extra;
            if (score > *limit)
                goto out;
            ret = Spellm_AddMatch(spellm, word, score, score, symbol, id);
        } else {
            ret = Spellm_AddMatch(spellm, word, score, score, symbol, id);
        }
        if (ret != 0)
            return ret;
    }
out:
    spellm->f108++;
    return 0;
}
