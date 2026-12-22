#include <errno.h>
#include <stddef.h>
#include <stdint.h>
#include "fmod.h"

int _fmod_read_version(volatile uint32_t *reg, fmod_version_t *v)
{
    int i;

    for (i = 0; i < 8; i++) {
        *reg = i;
        v->b[i] = *reg;
    }
    v->id = (v->b[4] << 16) | (v->b[5] << 8) | v->b[6];
    return v->b[6] != 0 && v->b[6] != 0xff ? 0 : ESRCH;
}

const fmod_version_t *_fmod_find_version(const fmod_version_t *v, const fmod_version_t *known)
{
    const fmod_version_t *best = NULL;

    for (; known->b[6] != 0; known++) {
        if (known->b[0] != v->b[0])
            continue;
        if (known->b[2] == v->b[2] &&
            (*(const uint32_t *)&known->b[4] & 0xffffff) == (*(const uint32_t *)&v->b[4] & 0xffffff))
            return known;
        if (known->b[6] == 0xff && known->b[1] == v->b[1] && known->b[2] <= v->b[2])
            best = known;
    }
    return best;
}
