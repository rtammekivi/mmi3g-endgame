/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "spellm.h"

int Spellm_AddMatch(struct Spellm *spellm, unsigned int *text, short score, short f2, int f4, const char *key)
    __asm__("FUN_080d4f70");

#define IS_BETTER(a, b) \
    (matches[b].score < matches[a].score \
     || (matches[a].score == matches[b].score && matches[a].score >= 0 \
         && (matches[a].f4 > matches[b].f4 \
             || (matches[a].f4 == matches[b].f4 \
                 && Spellm_IsLess(spellm, a, b, matches[a].f8 > matches[b].f8) != 0))))

static inline int AddUnit(struct Spellm *spellm, unsigned int *text, short score, const char *key)
{
    int i;
    int unit = spellm->f108;
    int block = unit >> 3;
    int err = Spellm_GrowUnits(spellm, unit, spellm->f808);

    if (err != 0)
        return err;
    if (block > spellm->f816) {
        spellm->bits[block] = spellm->f808;
        spellm->f816 = block;
    }
    for (i = 0; text[i] != 0; i++)
        spellm->text[spellm->f808++] = text[i];
    text[i] = 0;
    spellm->f788[unit] = i;
    spellm->f784[unit] = score;
    if (spellm->bytesPerUnit < 0) {
        ((const char **)spellm->units)[unit] = key;
    } else {
        for (i = 0; i < spellm->bytesPerUnit; i++)
            spellm->units[spellm->bytesPerUnit * unit + i] = key[i];
    }
    return 0;
}

int Spellm_AddMatch(struct Spellm *spellm, unsigned int *text, short score, short f2, int f4, const char *key)
{
    if (spellm->f744 == 2) {
        return AddUnit(spellm, text, score, key);
    } else {
        int *heap = spellm->f756;
        int no = heap[0];
        int length = 0;
        int step;
        struct SpellmMatch *matches;
        int pos;
        int child;
        int next;
        int first;
        int second;
        int b;
        int best;
        int i;

        spellm->f752 = 0;
        if (spellm->f744 != 0) {
            char *out = (char *)spellm->f760 + no * spellm->f160;

            while (*text != 0) {
                *out++ = *text++;
                length++;
            }
            *out = 0;
        } else {
            unsigned int *out = (unsigned int *)spellm->f760 + no * spellm->f160;

            while (*text != 0) {
                *out++ = *text++;
                length++;
            }
            *out = 0;
        }
        spellm->f772[no].f16 = length;
        spellm->f772[no].score = score;
        spellm->f772[no].f2 = f2;
        spellm->f772[no].f4 = f4;
        spellm->f772[no].f8 = spellm->f108;
        if (spellm->bytesPerUnit == -1) {
            spellm->f772[no].f12 = (int)key;
        } else {
            char *keys = (char *)spellm->f780 + no * spellm->bytesPerUnit;

            spellm->f772[no].f12 = spellm->bytesPerUnit != 0 ? (int)keys : 0;
            for (i = 0; i < spellm->bytesPerUnit; i++)
                keys[i] = key[i];
        }
        matches = spellm->f772;
        step = 1;
        pos = 0;
        while (pos + step < spellm->f748) {
            child = pos + step;
            next = child + step;
            if (child > 1) {
                first = heap[child];
                second = heap[next];
            } else {
                first = heap[child];
                second = heap[next];
            }
            if (!IS_BETTER(first, second))
                child = next;
            next = heap[child];
            b = heap[pos];
            if (!IS_BETTER(next, b))
                break;
            step *= 2;
            heap[pos] = next;
            heap[child] = b;
            pos = child;
        }
        best = spellm->f772[heap[1]].score;
        if (best < spellm->f772[heap[2]].score)
            best = spellm->f772[heap[2]].score;
        if (best < 15000)
            spellm->f64 = best;
    }
    return 0;
}
