/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "starrec.h"

char *StarRecNet_GetRuleName(struct StarRecNet *net, int rule)
{
    int text = net->names[rule].text;

    return net->text + text;
}
