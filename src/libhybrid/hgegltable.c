#include "hgegli.h"

int hgeglTable16Full(void **t)
{
    unsigned i;

    if (t == 0)
        return 0;
    for (i = 0; i <= 15; i++) {
        if (t[i] == 0)
            return 0;
    }
    return 1;
}

int hgeglTable15Full(void **t)
{
    unsigned i;

    if (t == 0)
        return 0;
    for (i = 0; i <= 14; i++) {
        if (t[i] == 0)
            return 0;
    }
    return 1;
}

void hgeglLoadVG(HGEGLState *s, int which)
{
    if (s->vg == 0)
        hgeglLoadGLES(s, 1);
}
