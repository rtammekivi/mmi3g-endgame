/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "amxsvccomp.h"

void sAmxSvcComp_FreeLinks(struct AmxLink **links)
{
    struct AmxLink *link;

    if (links != 0) {
        while (*links != 0) {
            link = *links;
            if (link->input != 0)
                internStarRec_PAL_free(link->input);
            if (link->output != 0)
                internStarRec_PAL_free(link->output);
            *links = link->next;
            internStarRec_PAL_free(link);
        }
    }
}
