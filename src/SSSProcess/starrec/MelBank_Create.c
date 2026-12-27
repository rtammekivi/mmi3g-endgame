/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer  */
#include "signal.h"

static inline void MelBank_SetBands(struct MelBank *bank, int bands)
{
    if (bands >= 1 && bands <= 10)
        bank->bands = bands;
}

struct MelBank *MelBank_Create(void *data, int size, int owned)
{
    int remainder;
    struct MelBank *bank;
    int rest;

    bank = internStarRec_PAL_malloc(sizeof(struct MelBank));
    if (bank != 0) {
        bank->bands = -1;
        bank->owned = owned;
        bank->data = data;
        rest = size - 6;
        remainder = rest % 7;
        if (remainder == 0)
            MelBank_SetBands(bank, rest / 7);
    }
    if (bank == 0 || bank->bands <= 0)
        MelBank_Free(&bank);
    return bank;
}
