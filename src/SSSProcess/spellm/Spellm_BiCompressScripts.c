/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "spellm.h"

int Spellm_BiCompressScripts(struct Spellm *spellm, const char **scripts, int num)
{
    char *symbols;
    int i;
    int j;
    int ret;
    int off;

    if (spellm == 0)
        return 1;
    if ((unsigned int)num > 1000 || (num != 0 && scripts == 0))
        return 3;
    for (i = 0; i < num; i++) {
        if (scripts[i] == 0)
            return 3;
    }
    symbols = internStarRec_PAL_malloc(num * 8);
    if (symbols == 0)
        return 4;
    Tts_Fill(symbols, 0, num * 8);
    i = 0;
    if (i < num) {
        off = 0;
        do {
            ret = Text_ToWide(scripts[i], spellm->wide, spellm->charset, 200);
            if (ret == 0) {
                j = 0;
                for (;;) {
                    if (spellm->wide[j] == 0)
                        break;
                    if (j > 6 || spellm->wide[j] > 255) {
                        ret = 3;
                        break;
                    }
                    symbols[off + j] = spellm->wide[j];
                    j++;
                }
                if (j <= 0)
                    ret = 3;
            }
            if (ret != 0) {
                internStarRec_PAL_free(symbols);
                return ret;
            }
            i++;
            off += 8;
        } while (i < num);
    }
    spellm->numExtraSymbols = num;
    internStarRec_PAL_free(spellm->extraSymbols);
    spellm->extraSymbols = symbols;
    return 0;
}
