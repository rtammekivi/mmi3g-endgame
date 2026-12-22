/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "player.h"

int playerSendAmxBuffer2Play(void **io, struct PlayDec *dec)
{
    int ret = 0;
    unsigned int len = 0;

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
    } else if (dec->channel->sendBuffer == 0) {
        ret = 1;
    } else if (StarRec_IoTell(*io, &len) != 0 || StarRec_IoSeek(*io, 0, 0) != 0 ||
               dec->channel->sendBuffer(dec->channel, (void *)dec->buf, len, 100) != 0) {
        ret = 4;
    } else {
        dec->buf = 0;
        StarRec_IoMemClose(io);
    }
    return ret;
}
