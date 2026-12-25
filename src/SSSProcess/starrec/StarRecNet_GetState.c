/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "starrec.h"

int StarRecNet_GetState(struct StarRecNet *net, int word)
{
    int state = 0;
    int total = net->ntotal;
    int found;
    int n;
    int i;

    if (word >= total || word < 0) {
        state = 0;
    } else if (net->nplain < word) {
        found = 0;
        n = net->nlocal + net->nglobal + net->nshared;
        i = 0;
        while (!found && i < n) {
            if (net->ranges[i].first <= word && net->ranges[i].first + net->ranges[i].count > word) {
                found = 1;
                state = (unsigned char)net->states[net->nplain + i];
            } else {
                i++;
            }
        }
        if (!found && i == n)
            state = 0;
    } else {
        state = (unsigned char)net->states[word];
    }
    return state;
}
