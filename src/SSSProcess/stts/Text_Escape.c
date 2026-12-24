/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

static inline int Text_Match(const char *tag, const char **pos)
{
    int i = 0;
    int ret = 1;

    while ((*pos)[i] != 0 && (*pos)[i] == tag[i])
        i++;
    if (tag[i] == 0) {
        *pos += i;
        ret = 0;
    }
    return ret;
}

int Text_Escape(const char *text, char *out, struct EscapeMap *map)
{
    const char *pos = text;
    int i;
    int found;

    while (*pos != 0) {
        found = -1;
        for (i = 0; i < map->count; i++) {
            if (Text_Match(map->codes[i], &pos) == 0) {
                found = i;
                break;
            }
        }
        if (found >= 0)
            out += StarRec_PAL_sprintf(out, map->formats[found]);
        else
            *out++ = *pos++;
    }
    *out = 0;
    return 0;
}
