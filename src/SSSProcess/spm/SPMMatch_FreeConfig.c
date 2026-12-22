/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "match.h"

int SPMMatch_FreeConfig(struct SPMMultiListConfig **config) __asm__("FUN_08079358");

int SPMMatch_FreeConfig(struct SPMMultiListConfig **config)
{
    struct SPMNameNode *node;
    struct SPMNameNode *next;
    struct SPMMultiListConfig *nextConfig;
    int ret = 1;

    if (config == 0) {
        ret = 0;
    } else {
        node = (*config)->first;
        while (node != 0) {
            if (node->name != 0)
                internStarRec_PAL_free(node->name);
            next = node->next;
            internStarRec_PAL_free(node);
            node = next;
        }
        if ((*config)->name != 0) {
            internStarRec_PAL_free((*config)->name);
            (*config)->name = 0;
            nextConfig = (*config)->next;
            internStarRec_PAL_free(*config);
            *config = nextConfig;
        }
    }
    return ret;
}
