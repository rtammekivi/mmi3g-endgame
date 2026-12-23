/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "spellm.h"

struct SpellmNode {
    int from;
    int to;
    int unit;
    short value;
    int first;
    int next;
};

int WideText_Length(const unsigned int *text) __asm__("FUN_080d2cdc");
void TtsData_FindPhone(struct Spellm *spellm, int key, unsigned short *first, unsigned short *second)
    __asm__("FUN_080cd632");
int Spellm_AddRule(struct Spellm *spellm, const char *word, int value) __asm__("FUN_080d39a8");

static inline void Spellm_SortRules(struct Spellm *spellm)
{
    struct SpellmRules *rules = &spellm->rules;
    struct SpellmNode *list = (struct SpellmNode *)rules->list;
    short *state = spellm->f188;
    short *map = spellm->f192;
    struct SpellmNode tmp;
    int no = 2;
    int id;
    int pos;
    int i;
    int k;

    map[1] = 1;
    map[rules->f4] = rules->f4;
    for (i = 2; i <= rules->f4; i++)
        state[i] = 0;
    state[1] = 1;
    while (no < rules->f4) {
        for (i = 2; i <= rules->f4; i++) {
            if (state[i] == -1)
                state[i] = 0;
        }
        for (i = 0; i < rules->num; i++) {
            if (state[list[i].from] != 1)
                state[list[i].to] = -1;
        }
        for (i = 2; i <= rules->f4; i++) {
            if (state[i] == 0) {
                map[i] = no++;
                state[i] = 1;
            }
        }
    }
    for (i = 0; i < rules->num; i++) {
        list[i].from = map[list[i].from];
        list[i].to = map[list[i].to];
    }
    pos = 0;
    for (id = 1; id <= rules->f4; id++) {
        for (k = pos; k < rules->num; k++) {
            if (list[k].to == id) {
                tmp = list[pos];
                list[pos] = list[k];
                list[k] = tmp;
                if (k > pos)
                    k--;
                pos++;
            }
        }
    }
}

int Spellm_AddRule(struct Spellm *spellm, const char *word, int value)
{
    unsigned short units[2];
    unsigned int *text;
    unsigned int *tmpText;
    struct SpellmRules *rules;
    struct SpellmNode *list;
    int *buf;
    int ret;
    int err;
    int from;
    int to;
    unsigned short sum;
    int found;
    int first;
    int n;
    int i;
    int j;
    int k;
    int pos = 0;
    short *starts;
    short *ends;
    int m;
    int p;
    int q;
    int id;
    int next;

    if (spellm == 0)
        return 1;
    err = Spellm_CheckReady(spellm);
    if (err != 0)
        return err;
    if (word == 0 || value < 0 || value > 100)
        return 3;
    if (spellm->stream != 0)
        return 2;
    value = 0;
    n = 0;
    rules = &spellm->rules;
    list = (struct SpellmNode *)rules->list;
    buf = spellm->f116;
    text = spellm->wide;
    tmpText = spellm->f124;
    ret = Text_ToWide(word, text, spellm->f52, spellm->f160 - 1);
    if (ret != 0)
        return ret;
    if ((spellm->f168 & 2) != 0) {
        ret = Spellm_NormalizeText(spellm, &text, &tmpText);
        if (ret != 0)
            return ret;
    }
    if (text[0] == 0)
        return 12;
    if (WideText_Length(text) >= spellm->f160)
        return 11;
    while (text[pos] != 0) {
        TtsData_FindPhone(spellm, text[pos++], &units[0], &units[1]);
        for (k = 0; k < 2; k++) {
            if (units[k] <= spellm->f76 && n < spellm->f160 - 1)
                buf[n++] = units[k] * 3;
        }
    }
    if (n == 0) {
        ret = 12;
        goto done;
    }
    if (spellm->f36 != 0) {
        if (n >= spellm->f160 - 1)
            n = spellm->f160 - 2;
        buf[n++] = spellm->f76 * 3 - 3;
    }
    if (rules->num != 0) {
        n--;
        first = 0;
        from = 1;
        to = rules->f4;
        sum = 0;
        for (; first < n; first++) {
            found = 0;
            for (i = 0; i < rules->num; i++) {
                if (list[i].from == from && list[i].unit == buf[first] && list[i].to != rules->f4) {
                    int ok = 1;

                    if (spellm->f200 == 0) {
                        for (j = 0; j < rules->num; j++)
                            ok = ok && (list[i].to != list[j].to || i == j);
                    }
                    if (ok) {
                        from = list[i].to;
                        found = 1;
                        sum += list[i].value;
                        break;
                    }
                }
            }
            if (!found)
                break;
        }
        for (; n > first; n--) {
            int found = 0;
            int i;

            for (i = 0; i < rules->num; i++) {
                if (list[i].to == to && list[i].unit == buf[n] && list[i].from != 1 && list[i].from != from) {
                    int ok = 1;
                    int j;

                    if (spellm->f200 == 0) {
                        for (j = 0; j < rules->num; j++)
                            ok = ok && (list[i].from != list[j].from || i == j);
                    } else {
                        ok = !Spellm_HasRule(spellm, list[i].from, from);
                    }
                    if (ok) {
                        to = list[i].from;
                        found = 1;
                        sum += list[i].value;
                        break;
                    }
                }
            }
            if (!found)
                break;
        }
        if (spellm->f184 < rules->num + n - first + 1) {
            ret = 8;
            goto done;
        }
        for (; first <= n; n--) {
            struct SpellmNode *node = &list[rules->num++];
            int j;

            node->to = to;
            node->value = first == n ? value - sum : 0;
            node->unit = buf[n];
            if (first < n) {
                for (j = 0; j < rules->num; j++) {
                    if (list[j].to == rules->f4)
                        list[j].to++;
                }
                node->from = rules->f4++;
            } else {
                node->from = from;
            }
            to = node->from;
        }
    } else {
        if (n > spellm->f184) {
            ret = 8;
            goto done;
        }
        rules->num = n;
        rules->f4 = n + 1;
        for (k = 0; k < n; k++) {
            list[k].from = k + 1;
            list[k].unit = buf[k];
            list[k].value = k == 0 ? value : 0;
            list[k].to = k + 2;
        }
    }
    Spellm_SortRules(spellm);
    starts = spellm->f188;
    ends = spellm->f192;
    for (m = 0; m < spellm->f184 + 2; m++) {
        starts[m] = -1;
        ends[m] = -2;
    }
    for (m = 0; m < rules->num; m++) {
        id = ((struct SpellmNode *)rules->list)[m].to;
        if (starts[id] < 0)
            starts[id] = m;
        ends[id] = m;
    }
    for (p = 0; p <= rules->num; p++) {
        id = p == rules->num ? 1 : ((struct SpellmNode *)rules->list)[p].to;
        next = -1;
        for (q = rules->num - 1; q >= 0; q--) {
            if (((struct SpellmNode *)rules->list)[q].from == id) {
                ((struct SpellmNode *)rules->list)[q].next = next;
                next = q;
            }
        }
        if (p == rules->num)
            spellm->f196 = next;
        else
            ((struct SpellmNode *)rules->list)[p].first = next;
    }
done:
    TtsUtil_1812(spellm);
    return ret;
}
