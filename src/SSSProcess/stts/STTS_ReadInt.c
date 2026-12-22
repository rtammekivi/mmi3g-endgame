/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

extern char s_08164b7c[];

int STTS_ReadInt(const char *name, int *value, const char **pos)
{
    char format[100];

    StarRec_PAL_sprintf(format, s_08164b7c, name);
    if (StarRec_PAL_sscanf(*pos, format, value) != 1)
        return 0;
    while (**pos != 0 && **pos != ',')
        (*pos)++;
    if (**pos == ',')
        (*pos)++;
    while (**pos == ' ')
        (*pos)++;
    return 1;
}
