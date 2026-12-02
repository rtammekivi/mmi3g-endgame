/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btvnd.h"

unsigned short le16_get(const unsigned char *p) __asm__("FUN_081ea06c");
void btvnd_cmdDone(unsigned char ev, struct btvnd_cmd *c) __asm__("FUN_08212c00");

void btvnd_cmdDone(unsigned char ev, struct btvnd_cmd *c)
{
    int fail;
    int code;

    if ((ev ^ 1) == 0 && le16_get(c->buf->data + 1) == 0x0c03) {
        code = 1;
        if (c->status == 0) {
            btvnd_state = 1;
            fail = 0;
        } else {
            btvnd_state = 3;
            fail = 1;
        }
        btvnd_cb(code, fail);
    }
}
