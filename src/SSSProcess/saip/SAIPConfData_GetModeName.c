/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

int SAIPConfData_GetModeName(struct SAIPConfData *conf, int no, const char **name)
{
    int ret = 1;
    int i = 0;
    int found = 0;
    const char **p;
    const char **modes;

    if (conf == 0)
        ret = 5;
    else if (name == 0)
        ret = 4;
    else {
        modes = conf->modeList->modes;
        if (modes == 0)
            ret = 3;
        else {
            p = modes;
            do {
                if (*p != 0) {
                    if (i == no) {
                        found = 1;
                        *name = *p;
                    } else {
                        i++;
                        p++;
                    }
                } else
                    ret = 6;
            } while (ret == 1 && !found);
        }
    }
    return ret;
}
