/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "player.h"

int playerReleaseAmxBuffer(void **io, struct PlayDec *dec)
{
    int ret = 0;

    if (io == 0) {
        ret = 1;
    } else if (*io == 0) {
        ret = 1;
    } else if (dec == 0) {
        ret = 1;
    } else if (dec->channel == 0) {
        ret = 1;
    } else if (dec->buf == 0) {
        ret = 1;
    } else if (dec->channel->releaseBuffer == 0) {
        ret = 1;
    } else if (dec->channel->releaseBuffer(dec->channel, (void *)dec->buf) != 0) {
        ret = 4;
    } else {
        if (StarRec_IoMemClose(io) != 0)
            ret = 4;
        dec->buf = 0;
    }
    return ret;
}
