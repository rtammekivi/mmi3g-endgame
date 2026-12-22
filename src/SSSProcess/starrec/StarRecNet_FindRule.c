/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "starrec.h"

void StarRecNet_FindRule(struct StarRecNet *net, const char *name, int *rule, int *kind)
{
    const char *text = net->text;
    int n = net->nlocal + net->nglobal + net->nshared;
    struct StarRecName *names = net->names;
    int last = -1;
    int i;

    for (i = 0; i < n; i++) {
        if (last != names[i].text) {
            last = names[i].text;
            if (StarRec_PAL_strcmp(name, text + last) == 0)
                break;
        }
    }
    if (i < net->nlocal) {
        *rule = i;
        *kind = 5;
    } else if (i < net->nlocal + net->nglobal) {
        *rule = i;
        *kind = 7;
    } else if (i < n) {
        *rule = i;
        *kind = 11;
    } else {
        *rule = -1;
        *kind = -1;
    }
}
