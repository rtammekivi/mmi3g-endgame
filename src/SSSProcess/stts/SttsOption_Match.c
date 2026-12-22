/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

int SttsOption_Match(const char *name, const char **pos) __asm__("FUN_080ddaa4");

int SttsOption_Match(const char *name, const char **pos)
{
    int i = 0;
    int ret = 0;

    if (name == 0 || pos == 0 || *pos == 0)
        ret = 1;
    else {
        while ((*pos)[i] != 0 && (*pos)[i] == name[i])
            i++;
        if (name[i] == 0) {
            if ((*pos)[i] != 0 && (*pos)[i] != ',' && (*pos)[i] != ' ')
                ret = 1;
            else {
            while ((*pos)[i] == ' ')
                i++;
            if ((*pos)[i] == ',')
                i++;
            while ((*pos)[i] == ' ')
                i++;
            *pos += i;
            }
        } else
            ret = 1;
    }
    return ret;
}
