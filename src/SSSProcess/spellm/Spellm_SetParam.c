/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "spellm.h"

int WideText_CompareLength(const unsigned int *a, const unsigned int *b) __asm__("FUN_080d3140");
int WideText_CompareMapped0(const unsigned int *a, const unsigned int *b) __asm__("FUN_080d328c");
int WideText_CompareMapped1(const unsigned int *a, const unsigned int *b) __asm__("FUN_080d32a4");
int WideText_CompareMapped2(const unsigned int *a, const unsigned int *b) __asm__("FUN_080d32bc");
int Spellm_SetParam(struct Spellm *spellm, int param, void *pointer, int value) __asm__("FUN_080d45d0");

#define IS_CHARSET(value) ((value) == 4 || (value) == 1000 || (value) == 106)

int Spellm_SetParam(struct Spellm *spellm, int param, void *pointer, int value)
{
    int reset = 0;

    if (spellm == 0)
        return 1;
    switch (param) {
    case 1:
        if (pointer != 0 || (unsigned int)value > 1)
            return 3;
        spellm->f36 = value;
        reset = 1;
        break;
    case 2:
        if (pointer != 0 || value < 0 || value > 15 || ((value & 1) == 0 && value != 0)
            || ((value & 8) != 0 && (value & 4) == 0))
            return 3;
        spellm->f40 = value;
        reset = 1;
        break;
    case 3:
        if (pointer != 0 || value <= 0 || value > 2000000)
            return 3;
        spellm->f44 = value;
        reset = 1;
        break;
    case 7:
        if (value != 0)
            return 3;
        spellm->f92 = pointer;
        reset = 1;
        break;
    case 8:
        if (pointer != 0 || value <= 9 || value > 200)
            return 3;
        spellm->f160 = value + 1;
        reset = 1;
        break;
    case 9:
        if (pointer != 0 || value <= 9 || value > 1000)
            return 3;
        spellm->f184 = value;
        reset = 1;
        break;
    case 5:
        if (pointer != 0 || !IS_CHARSET(value))
            return 3;
        spellm->charset = value;
        break;
    case 4:
        if (pointer != 0 || !IS_CHARSET(value))
            return 3;
        spellm->f52 = value;
        break;
    case 6:
        if (pointer != 0 || !IS_CHARSET(value))
            return 3;
        spellm->f60 = value;
        break;
    case 18:
        if (pointer != 0 || value < 0 || value > 3000)
            return 3;
        spellm->f48 = value;
        break;
    case 20:
        if (pointer != 0 || value <= 9 || value > 15000)
            return 3;
        spellm->f164 = value;
        reset = 1;
        break;
    case 21:
        if (pointer != 0 || value < 0 || value > 3)
            return 3;
        spellm->f168 = value;
        reset = 1;
        break;
    case 22:
        if (pointer != 0 || value < -13)
            return 3;
        spellm->f172 = value;
        reset = 1;
        break;
    case 23:
        if (pointer != 0 || value < 0 || value > 4)
            return 3;
        spellm->f176 = value;
        switch (value) {
        case 0:
            spellm->compare = WideText_CompareLength;
            break;
        case 1:
            spellm->compare = WideText_CompareMapped0;
            break;
        case 2:
            spellm->compare = WideText_CompareMapped1;
            break;
        case 3:
            spellm->compare = WideText_CompareMapped2;
            break;
        case 4:
            spellm->compare = WideText_Compare;
            break;
        }
        reset = 1;
        break;
    case 24:
        if (value != 0 || pointer == 0 || *(void **)pointer == 0)
            return 3;
        spellm->compare = *(void **)pointer;
        spellm->f176 = -1;
        reset = 1;
        break;
    case 25:
        if (pointer != 0 || value < 0 || value > 1)
            return 3;
        spellm->f200 = value;
        reset = 1;
        break;
    case 27:
        if (pointer != 0 || value <= 0xffff || value > 0x4000000)
            return 3;
        spellm->f220 = value;
        break;
    case 28:
        if (pointer != 0 || value < 0 || value > 1)
            return 3;
        spellm->f740 = value;
        break;
    case 31:
        if (pointer != 0 || value < 0 || value > 2)
            return 3;
        spellm->f744 = value;
        reset = 1;
        break;
    default:
        return 3;
    }
    if (reset != 0)
        Spellm_FreeData(spellm, 1);
    return 0;
}
