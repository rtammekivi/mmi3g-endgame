/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "spellm.h"

extern const unsigned char s_081617e0[];

int Tts_Compare(const unsigned char *a, const unsigned char *b, int size) __asm__("FUN_080d1a54");
int Spellm_SetPackedSpellings(struct Spellm *spellm, const unsigned char *data, int *ids) __asm__("FUN_080d90fc");
int Spellm_AddSpelling(struct Spellm *spellm, int id, unsigned int symbol, int size) __asm__("FUN_080d5214");
int Spellm_SetSpellings(struct Spellm *spellm, const unsigned char *data, int *ids) __asm__("FUN_080d93fc");

int Spellm_SetSpellings(struct Spellm *spellm, const unsigned char *data, int *ids)
{
    unsigned int symbol;
    unsigned int *text;
    unsigned char sum;
    unsigned char c;
    int done;
    int ret = 0;
    const unsigned char *in = data;
    int n;
    int i;
    int err;

    if (spellm == 0)
        return 1;
    err = Spellm_CheckReady(spellm);
    if (err != 0)
        return err;
    if (data == 0)
        return 3;
    *(int *)spellm->f116 = 0;
    if (spellm->rules.num == 0)
        return 2;
    if (spellm->stream != 0)
        return 2;
    if (Tts_Compare(s_081617e0, data, 8) != 0)
        return Spellm_SetPackedSpellings(spellm, data, ids);
    if (spellm->f876 != 0)
        return 2;
    spellm->f872 = 2;
    n = Tts_ReadInt(in + 8);
    if (n != 0 && spellm->f16 != n)
        return 3;
    sum = 0;
    i = 0;
    c = in[0];
    while (c != 0xff) {
        sum += c;
        c = in[++i];
    }
    if (in[i + 1] != sum)
        return 3;
    text = spellm->f136;
    in += 12;
    done = 0;
    do {
        n = *in++;
        if (Utf8_Read((const char **)&in, &symbol) == 0)
            return 5;
        if (Text_ToWide(in, text + n, 106, spellm->f160 - n - 1) != 0)
            return 5;
        while (*in++ != 0)
            ;
        if (*in == 0xff)
            done = 1;
        ret = Spellm_AddSpelling(spellm, ids != 0 ? *ids : 0, symbol, n);
        if (ret != 0)
            return ret;
        if (ids != 0)
            ids++;
    } while (!done);
    return 0;
}
