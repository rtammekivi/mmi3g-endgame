/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "spellm.h"

struct SpellmEntry {
    int f0[2];
    int start;
    int id;
    int f16;
};

void Spellm_SortMatches(struct Spellm *spellm) __asm__("FUN_080d4b8c");
int Spellm_GetSpelling(struct Spellm *spellm, int index, void **text, int *start, int *id) __asm__("FUN_080d9574");

static inline int Text_FromWide(const unsigned int *in, void *out, int charset)
{
    if (charset == 4) {
        char *p = out;

        while (*in != 0)
            *p++ = *in++;
        *p = 0;
    } else if (charset == 1000) {
        short *p = out;

        while (*in != 0)
            *p++ = *in++;
        *p = 0;
    } else if (charset == 106) {
        char *p = out;

        while (*in != 0) {
            if (Utf8_Write(*in++, &p) != 0)
                return 5;
        }
        *p = 0;
    }
    return 0;
}

static inline int Spellm_GetUnit(struct Spellm *spellm, int index, void **text, int *start, int *id)
{
    int i;
    int n;
    int err;

    if (index >= spellm->f108)
        return 3;
    if (start != 0)
        *start = index;
    err = Spellm_GrowUnits(spellm, spellm->f108, spellm->f808);
    if (err != 0)
        return err;
    if (text != 0) {
        char *p;
        unsigned char c;

        n = spellm->bits[index >> 3];
        for (i = (index >> 3) * 8; i < index; i++)
            n += (unsigned char)spellm->f788[i];
        p = spellm->text + n + (unsigned char)spellm->f788[index];
        c = *p;
        *p = 0;
        err = Text_FromAscii((unsigned char *)spellm->text + n, spellm->f128, spellm->f60);
        *p = c;
        if (err != 0)
            return 5;
        *text = spellm->f128;
    }
    if (id != 0) {
        if (spellm->bytesPerUnit < 0)
            *id = ((int *)spellm->units)[index];
        else
            *id = (int)(spellm->units + index * spellm->bytesPerUnit);
    }
    return 0;
}

int Spellm_GetSpelling(struct Spellm *spellm, int index, void **text, int *start, int *id)
{
    int i;
    int err;

    if (spellm == 0)
        return 1;
    if (spellm->f108 == 0)
        return 2;
    if (index < 0 || (text == 0 && start == 0 && id == 0))
        return 3;
    if (spellm->f744 == 2) {
        return Spellm_GetUnit(spellm, index, text, start, id);
    } else {
        if (index >= spellm->f44)
            return 3;
        Spellm_SortMatches(spellm);
        i = spellm->f764[index];
        if (text != 0) {
            if (spellm->f744 != 0)
                err = Text_FromAscii((unsigned char *)spellm->f760 + i * spellm->f160, spellm->f128, spellm->f60);
            else
                err = Text_FromWide((unsigned int *)spellm->f760 + i * spellm->f160, spellm->f128, spellm->f60);
            if (err != 0)
                return 5;
            *text = spellm->f128;
        }
        if (start != 0)
            *start = ((struct SpellmEntry *)spellm->f772)[i].start;
        if (id != 0)
            *id = ((struct SpellmEntry *)spellm->f772)[i].id;
    }
    return 0;
}
