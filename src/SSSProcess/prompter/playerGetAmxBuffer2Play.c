/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "player.h"

int playerAbortWaitCb(struct PromptInst *inst) __asm__("FUN_08061bfc");
int playerAmxBufferCb(void *data) __asm__("FUN_08065170");

int playerGetAmxBuffer2Play(void **io, struct PlayDec *dec, unsigned int kind)
{
    int ret = 0;
    struct PlayCbData *data;

    if (io == 0 || *io != 0) {
        ret = 1;
    } else if (dec == 0 || dec->inst == 0 || dec->blockSize == 0 || dec->channel == 0 ||
        dec->buf != 0 || dec->channel->getBuffer == 0 || dec->channel->releaseBuffer == 0 || dec->aoWindowSema == 0) {
        ret = 1;
    } else {
        data = internStarRec_PAL_calloc(1, sizeof(struct PlayCbData));
        if (data == 0) {
            ret = 2;
        } else {
            switch (kind) {
            case 0:
                data->f20 = 0;
                data->cb = 0;
                data->aoWindowSema = dec->aoWindowSema;
                data->inst = dec->inst;
                data->f20 = dec->f48;
                data->f12 = dec->f40;
                data->f16 = ++dec->f52;
                break;
            case 3:
                data->cb = 0;
                data->inst = 0;
                data->aoWindowSema = dec->aoWindowSema;
                data->f12 = 0;
                break;
            case 4:
            case 5:
                data->cb = playerAbortWaitCb;
                data->inst = dec->inst;
                data->aoWindowSema = dec->aoWindowSema;
                data->f12 = 0;
                break;
            case 9:
            case 10:
                data->cb = 0;
                data->inst = 0;
                data->aoWindowSema = 0;
                data->f12 = 0;
                break;
            default:
                ret = 4;
                break;
            }
            if (ret == 0) {
                if (dec->channel->getBuffer(dec->channel, kind, playerAmxBufferCb, data, (void **)&dec->buf,
                                            dec->blockSize) != 0)
                    ret = 2;
                else if (StarRec_IoMemInit(io, (void *)dec->buf, dec->blockSize, 0, 3, 2) != 0)
                    ret = 4;
            }
        }
        if (ret != 0) {
            if (data != 0)
                internStarRec_PAL_free(data);
            if (dec->buf != 0) {
                dec->channel->releaseBuffer(dec->channel, (void *)dec->buf);
                dec->buf = 0;
            }
        }
    }
    return ret;
}
