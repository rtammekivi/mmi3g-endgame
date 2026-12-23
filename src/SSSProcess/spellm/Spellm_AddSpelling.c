/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "spellm.h"

void TtsData_FindPhone(struct Spellm *spellm, int key, unsigned short *first, unsigned short *second)
    __asm__("FUN_080cd632");
int Spellm_AddSpelling(struct Spellm *spellm, const char *text, int value, const char *key, int keySize)
    __asm__("FUN_080d4250");

int Spellm_AddSpelling(struct Spellm *spellm, const char *text, int value, const char *key, int keySize)
{
    unsigned short first;
    unsigned short second;
    unsigned int *wide;
    unsigned int *tmp;
    int err;
    int no;
    int size;
    int start;
    int length;
    int i;
    void *p;

    if (spellm == 0)
        return 1;
    if ((spellm->f168 & 1) != 0 || spellm->f92 != 0) {
        if (spellm->f76 > 120)
            return 5;
        err = Spellm_CheckReady(spellm);
        if (err != 0)
            return err;
    }
    if (text == 0 || value < 0 || value > 30000 || keySize < 0 || keySize > 5 || (key == 0 && keySize != 0))
        return 3;
    if (spellm->f820[1] != 0 && keySize != spellm->f820[0])
        return 3;
    no = spellm->f820[1];
    wide = spellm->wide;
    tmp = spellm->f124;
    err = Text_ToWide(text, wide, spellm->charset, 200);
    if (err != 0)
        return err;
    if ((spellm->f168 & 1) != 0) {
        err = Spellm_NormalizeText(spellm, &wide, &tmp);
        if (err != 0)
            return err;
    }
    if (spellm->f820[2] <= no + 1) {
        size = spellm->f820[2] * 3 / 2 + 200;
        char *keys;
        int *starts;
        int *values;

        keys = internStarRec_PAL_realloc(spellm->f836, size * keySize + 1);
        if (keys == 0)
            return 4;
        spellm->f836 = keys;
        starts = internStarRec_PAL_realloc(spellm->starts, size * 4);
        if (starts == 0)
            return 4;
        spellm->starts = starts;
        values = internStarRec_PAL_realloc(spellm->f848, size * 4);
        if (values == 0)
            return 4;
        spellm->f848 = values;
        spellm->f820[2] = size;
    }
    if (no == 0) {
        spellm->f820[0] = keySize;
        spellm->starts[0] = 0;
    }
    start = spellm->starts[no];
    if (spellm->f820[3] - start < 500) {
        size = spellm->f820[3] * 3 / 2 + 500;
        p = internStarRec_PAL_realloc(spellm->symbols, size * 4);
        if (p == 0)
            return 4;
        spellm->symbols = p;
        spellm->f820[3] = size;
    }
    i = 0;
    length = 0;
    for (; wide[i] != 0; i++) {
        if (spellm->f92 != 0) {
            TtsData_FindPhone(spellm, wide[i], &first, &second);
            if (first != 0x7fff)
                spellm->symbols[start + length++] = first;
            if (second != 0x7fff)
                spellm->symbols[start + length++] = second;
        } else {
            spellm->symbols[start + length++] = wide[i];
        }
        if (length >= spellm->f160)
            return 11;
    }
    if (length == 0)
        return 12;
    spellm->starts[no + 1] = start + length;
    for (i = 0; i < keySize; i++)
        spellm->f836[no * keySize + i] = key[i];
    spellm->f848[no] = value;
    spellm->f820[1]++;
    return 0;
}
