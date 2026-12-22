/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "starrec.h"

int StarRecTree_CountLinks(struct StarRecTree *tree, int link)
{
    struct StarRecLink *links;
    int n;

    if (link < 0)
        return 0;
    if (link >= tree->maxLinks)
        return -1;
    links = tree->links;
    for (n = 0; link != -1; n++)
        link = links[link].next;
    return n;
}
