/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "dun.h"

int DUNTERM_DeInit(struct dun_module **self) __asm__("FUN_081d1194");

int DUNTERM_DeInit(struct dun_module **self)
{
    int ret = 0;
    unsigned i;
    struct dun_module *m;

    StarRec_PAL_TimerDeInit(&dun_timer);
    if (self == 0)
        return 1;
    m = *self;
    if (m == 0) {
        ret = 1;
    } else {
        if (m->instances != 0) {
            for (i = 0; i < m->count; i++)
                dun_FreeInstanceData(&m->instances[i]);
            internStarRec_PAL_free(m->instances);
            m->instances = 0;
        }
        StarRec_StrCodecMgrDeInit(&m->codec);
        internStarRec_PAL_free(m);
        m = 0;
        *self = m;
    }
    return ret;
}
