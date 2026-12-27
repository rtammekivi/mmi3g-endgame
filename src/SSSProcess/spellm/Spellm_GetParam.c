/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "spellm.h"

int Spellm_GetParam(struct Spellm *spellm, int param, void *value) __asm__("FUN_080d4cfc");

int Spellm_GetParam(struct Spellm *spellm, int param, void *value)
{
    int *size = value;
    int ret;
    int saved;
    int rc;
    int *number = value;
    void **pointer = value;
    int first;
    unsigned int flags;
    int score;
    int last;

    if (spellm == 0)
        return 1;
    if (value == 0)
        return 3;
    switch (param) {
    case 1:
        *number = spellm->f36;
        break;
    case 2:
        *number = spellm->f40;
        break;
    case 3:
        *number = spellm->f44;
        break;
    case 4:
        *number = spellm->f52;
        break;
    case 7:
        *pointer = spellm->f92;
        break;
    case 8:
        *number = spellm->f160 - 1;
        break;
    case 9:
        *number = spellm->f184;
        break;
    case 5:
        *number = spellm->charset;
        break;
    case 6:
        *number = spellm->f60;
        break;
    case 18:
        *number = spellm->f48;
        break;
    case 10:
        ret = Spellm_UpdateList(spellm, 1);
        if (ret != 0)
            return ret;
        *size = spellm->f4;
        break;
    case 11:
        ret = Spellm_UpdateList(spellm, 1);
        if (ret != 0)
            return ret;
        *size = spellm->startLang;
        break;
    case 12:
        ret = Spellm_UpdateList(spellm, 1);
        if (ret != 0)
            return ret;
        *size = spellm->f8;
        break;
    case 13:
        ret = Spellm_UpdateList(spellm, 1);
        if (ret != 0)
            return ret;
        *size = spellm->f16;
        break;
    case 14:
        *size = 0x60700;
        break;
    case 15:
        *size = 0x60701;
        break;
    case 16:
        *size = 0x10200;
        break;
    case 17:
        ret = Spellm_UpdateList(spellm, 1);
        if (ret != 0)
            return ret;
        *size = spellm->f0;
        break;
    case 19:
        if (spellm->f108 == 0 || spellm->f744 == 2)
            return 2;
        score = 1000;
        Spellm_SortMatches(spellm);
        first = spellm->f764[0];
        last = spellm->f764[spellm->f44 - 1];
        if (spellm->f772[last].f16 != 0) {
            score = spellm->f772[last].score - spellm->f772[first].score;
            if (score > 1000)
                score = 1000;
        }
        *number = score;
        break;
    case 20:
        *number = spellm->f164;
        break;
    case 21:
        *number = spellm->f168;
        break;
    case 22:
        *number = spellm->f172;
        break;
    case 23:
        *number = spellm->f176;
        break;
    case 24:
        *pointer = spellm->f176 < 0 ? &spellm->compare : 0;
        break;
    case 25:
        *number = spellm->f200;
        break;
    case 26:
        *number = 0;
        break;
    case 27:
        *number = spellm->f220;
        break;
    case 28:
        *number = spellm->f740;
        break;
    case 29:
        flags = spellm->f172;
        if ((int)flags < 0) {
            flags = -spellm->f172;
        } else {
            ret = Spellm_UpdateList(spellm, 1);
            if (ret != 0)
                return ret;
            flags = spellm->f4 - 1;
        }
        *number = flags >> 2 & 1;
        break;
    case 30:
        if (spellm->f172 < 0) {
            flags = spellm->f172;
        } else {
            ret = Spellm_UpdateList(spellm, 1);
            if (ret != 0)
                return ret;
            flags = spellm->f4 - 1;
        }
        *number = flags & 1;
        break;
    case 31:
        *number = spellm->f744;
        break;
    case 32:
    case 33:
        saved = spellm->f172;
        spellm->f172 = param == 33 ? -1 : -4;
        rc = Spellm_UpdateList(spellm, 1);
        spellm->f172 = saved;
        if (spellm->f136 != 0 && Spellm_UpdateList(spellm, 1) != 0)
            return 5;
        if (rc != 0 && rc != 16)
            return rc;
        *number = rc == 0;
        break;
    default:
        return 3;
    }
    return 0;
}
