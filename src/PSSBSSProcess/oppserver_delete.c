/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "oppserver.h"

void oppserver_delete(struct oppserver *self) __asm__("FUN_081e27bc");

void oppserver_delete(struct oppserver *self)
{
    do {
        SCP_CHECK_SELF(self, 395, return)
    } while (oppserver_busy);
    if (self->buf) {
        internStarRec_PAL_free(self->buf);
        self->buf = 0;
    }
    StarRec_PAL_memset(self, 0, sizeof *self);
    internStarRec_PAL_free(self);
}
