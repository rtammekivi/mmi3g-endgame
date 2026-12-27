/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "spellm.h"

typedef unsigned char u8;
typedef unsigned short u16;

struct SpellmTLM {
    struct Spellm *spellm;
    struct Spellm *owner;
    int nunits;
    int nunits2;
    u16 *scores;
    u16 *scores2;
    int *units;
    int *units2;
    int *order;
    int *order2;
    int nmatches;
    int nmatches2;
    const u8 *kinds;
    int kindUnits[4];
    int *pairs;
    int *pairs2;
    u16 *oldScores;
    u16 *oldScores2;
    int npairs;
    int npairs2;
    int *keys;
    int *names;
    int *sorted;
    int *index;
    int *results;
    int *groups2;
    int *names2;
    char *used;
    int maxResults;
    int maxMatches;
    const u8 **positions;
    int *rows;
    int *bitPositions;
    u8 *halves;
    u8 *codes;
    int maxRows;
    int nrows;
    const u8 *f160;
    int *unitScores;
    int base[16];
    unsigned int mask[16];
    int language;
    int language2;
    int f304;
    int codeSize;
    int f312;
    int f316;
    int bits[16];
    const u8 *deltas;
    const u8 *codeData;
};

struct SpellmEntry {
    short f0;
    short score;
    int f4;
    int unit;
    int id;
    int f16;
};

int SpellTables_Free(struct SpellmTLM *tlm) __asm__("FUN_080d97a8");
void Tts_Sort(int *keys, int *order, int from, int to) __asm__("FUN_080d987c");
void Tts_MinPairs(const int *pairs, int count, u16 *values, u16 *old) __asm__("FUN_080d995c");
void Tts_JoinResults(struct SpellmTLM *tlm, int *count, int numPairs, const int *pairs, const u16 *pairCosts,
                     int *groups, int *names, int *scores, int *index, const u16 *groupCosts, const u16 *nameCosts,
                     int *limit) __asm__("FUN_080d9b3c");
int Spellm_GetSpelling(struct Spellm *spellm, int index, void **text, int *start, int *id) __asm__("FUN_080d9574");
int Spellm_TwoListMatch_Step4(struct SpellmTLM *tlm, struct Spellm *spellm, int **pairs) __asm__("FUN_080da518");

#define READ_32(p) ((p)[0] + ((p)[1] << 8) + ((p)[2] << 16) + ((p)[3] << 24))

static inline int Spellm_TwoListMatch_Step3(struct SpellmTLM *tlm, struct Spellm *spellm)
{
    void *text;
    int err;
    int unit;
    int i;

    if (tlm == 0)
        return 1;
    err = Spellm_GetSpelling(spellm, 0, &text, 0, 0);
    if (err != 0) {
        if (SpellTables_Free(tlm))
            return 5;
        return err;
    }
    if (tlm->scores2 != (u16 *)spellm->f876 || (unsigned int)spellm->f744 > 1) {
        if (SpellTables_Free(tlm))
            return 5;
        return 2;
    }
    tlm->owner = spellm;
    for (i = 0; i < tlm->nunits2; i++)
        tlm->scores2[i] = 30000;
    if ((tlm->order2 = internStarRec_PAL_malloc(spellm->f44 * 4)) == 0
        || (tlm->units2 = internStarRec_PAL_malloc(spellm->f44 * 4)) == 0)
        return SpellTables_Free(tlm) ? 5 : 4;
    for (i = 0; i < spellm->f44; i++) {
        unit = ((struct SpellmEntry *)spellm->f772)[spellm->f764[i]].unit;
        if (unit == 0xffffff)
            break;
        tlm->order2[i] = i;
        tlm->units2[i] = unit;
    }
    tlm->nmatches2 = i;
    Tts_Sort(tlm->units2, tlm->order2, 0, i - 1);
    return 0;
}

static inline int Spellm_TwoListMatch_Join(struct SpellmTLM *tlm, int **pairs)
{
    int bits[16];
    int limit;
    int count;
    int *scores;
    int *groups;
    int *names;
    int maxResults;
    int *index;
    int *result;
    int unit;
    int bitpos;
    int value;
    int half;
    const u8 *p;
    unsigned int code;
    int row;
    int kind;
    unsigned int score;
    const u8 *q;
    int lo;
    int hi;
    int mid;
    int key;
    int name;
    int first;
    int last;
    int middle;
    int i;
    int n;

    count = 0;
    limit = 29998;
    if (tlm == 0)
        return 3;
    if (pairs == 0) {
        if (SpellTables_Free(tlm))
            return 5;
        return 3;
    }
    maxResults = tlm->maxResults;
    if (tlm->owner != 0 && (tlm->owner->f872 != 1 || tlm->owner->crc != tlm->language2)) {
        if (SpellTables_Free(tlm))
            return 5;
        return 3;
    }
    index = tlm->index;
    scores = tlm->results;
    groups = tlm->groups2;
    names = tlm->names2;
    if (tlm->nmatches2 != 0) {
        if (tlm->kindUnits[0] != 0 || tlm->kindUnits[1] != 0 || tlm->kindUnits[2] != 0 || tlm->kindUnits[3] != 0) {
            n = 0;
            for (i = 0;; i++) {
                int next;
                int byte = tlm->kinds[i >> 2];

                switch (i & 3) {
                case 0:
                    kind = byte >> 6;
                    break;
                case 1:
                    kind = byte >> 4 & 3;
                    break;
                case 2:
                    kind = byte >> 2 & 3;
                    break;
                case 3:
                    kind = byte & 3;
                    break;
                }
                if (tlm->units2[n] == i) {
                    next = tlm->kindUnits[kind];
                    tlm->units2[n] = next;
                    tlm->scores2[next] =
                        tlm->owner != 0
                            ? ((struct SpellmEntry *)tlm->owner->f772)[tlm->owner->f764[tlm->order2[n]]].score
                            : tlm->unitScores[i];
                    n++;
                    if (n == tlm->nmatches2)
                        break;
                }
                tlm->kindUnits[kind]++;
            }
            Tts_Sort(tlm->units2, tlm->order2, 0, tlm->nmatches2 - 1);
        } else {
            if (tlm->owner == 0)
                return 5;
            for (i = 0; i < tlm->nmatches2; i++)
                tlm->scores2[tlm->units2[i]] =
                    ((struct SpellmEntry *)tlm->owner->f772)[tlm->owner->f764[tlm->order2[i]]].score;
        }
    }
    Tts_MinPairs(tlm->pairs2, tlm->npairs2, tlm->scores2, tlm->oldScores2);
    for (i = 0; i < tlm->maxMatches; i++)
    {
        index[i] = i;
        scores[i] = 30000;
    }
    row = 0;
    code = 15;
    for (i = 0; i < 16; i++)
        bits[i] = tlm->bits[i];
    for (;;) {
        while (code == 15) {
            value = -1;
            if (row == tlm->nrows)
                goto done;
            unit = tlm->rows[row];
            bitpos = tlm->bitPositions[row];
            half = tlm->halves[row];
            code = tlm->codes[row];
            p = tlm->positions[row];
            row++;
        }
        if (tlm->scores[unit] < 30000) {
            q = tlm->deltas + (bitpos >> 3);
            value += ((unsigned int)READ_32(q) >> (bitpos & 7) & tlm->mask[code]) + tlm->base[code];
            score = tlm->scores2[value] + tlm->scores[unit];
            if ((int)score < limit) {
                groups[index[count]] = unit;
                names[index[count]] = value;
                scores[count] = score;
                count++;
                if (count == tlm->maxMatches) {
                    Tts_Sort(scores, index, 0, count - 1);
                    count = tlm->maxResults;
                    limit = scores[count - 1];
                }
            }
        }
        bitpos += bits[code];
        if (half)
            code = *p++ & 15;
        else
            code = *p >> 4;
        half = !half;
    }
done:
    Tts_Sort(scores, index, 0, count - 1);
    if (count > tlm->maxResults)
        count = tlm->maxResults;
    Tts_JoinResults(tlm, &count, tlm->npairs, tlm->pairs, tlm->oldScores, groups, names, scores, index, tlm->scores,
                    tlm->scores2, &limit);
    Tts_JoinResults(tlm, &count, tlm->npairs2, tlm->pairs2, tlm->oldScores2, names, groups, scores, index, tlm->scores2,
                    tlm->scores, &limit);
    result = internStarRec_PAL_malloc(maxResults * 8);
    if (result == 0)
        return SpellTables_Free(tlm) ? 5 : 4;
    for (i = 0; i < maxResults; i++) {
        if (i < count) {
            lo = 0;
            hi = tlm->nmatches - 1;
            key = groups[index[i]];
            while (lo != hi) {
                mid = (lo + hi) >> 1;
                if (tlm->units[mid] < key)
                    lo = mid + 1;
                else
                    hi = mid;
            }
            if (tlm->units[lo] != key)
                return 5;
            result[2 * i] = tlm->order[lo];
            name = names[index[i]];
            last = tlm->nmatches2 - 1;
            first = 0;
            while (first != last) {
                middle = (first + last) >> 1;
                if (tlm->units2[middle] < name)
                    first = middle + 1;
                else
                    last = middle;
            }
            if (tlm->units2[first] != name)
                return 5;
            result[2 * i + 1] = tlm->order2[first];
        } else {
            result[2 * i] = 0xffffff;
            result[2 * i + 1] = 0xffffff;
        }
    }
    *pairs = result;
    SpellTables_Free(tlm);
    return 0;
}

int Spellm_TwoListMatch_Step4(struct SpellmTLM *tlm, struct Spellm *spellm, int **pairs)
{
    int err = Spellm_TwoListMatch_Step3(tlm, spellm);

    if (err == 0)
        err = Spellm_TwoListMatch_Join(tlm, pairs);
    return err;
}
