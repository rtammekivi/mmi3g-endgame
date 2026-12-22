/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "codecs.h"

struct QueueStatus {
    int count;
    int f4[2];
};

struct WbdPlayer {
    void *queue;
    int f4;
    int f8;
    int f12;
    int f16[3];
    void *done;
    int f32;
    int state;
};

int StarRec_PAL_SemaTryWait(void *sema);
int MsgQueue_GetStatus(void *queue, struct QueueStatus *status);
int MsgQueue_ReceiveMsg(void *queue, int *msg);
void *memset(void *p, int c, unsigned int size);
int DecoderWbd_Notify(struct WbdPlayer *player, int *msg, int event) __asm__("FUN_080a2f04");
int DecoderWbd_Flush(struct WbdPlayer *player) __asm__("FUN_080a2f3c");

int DecoderWbd_Flush(struct WbdPlayer *player)
{
    int ret = 0;
    int event = 0;
    int last = 2;
    struct QueueStatus status;
    int msg = 0;
    int i;

    memset(&status, 0, sizeof(status));
    if (player == 0)
        ret = 1;
    else if (player->state != 3 && player->state != 4)
        ret = 2;
    else if (MsgQueue_GetStatus(player->queue, &status) != 0)
        ret = 10;
    else {
        if (player->state == 4) {
            event = 3;
            last = 4;
        }
        if (status.count != 0) {
            for (i = 0; i < status.count && ret == 0; i++) {
                if (MsgQueue_ReceiveMsg(player->queue, &msg) != 0)
                    ret = 10;
                else if (msg != 0)
                    ret = DecoderWbd_Notify(player, &msg, event);
            }
        }
        if (ret == 0) {
            ret = DecoderWbd_Notify(player, &player->f4, last);
            if (ret == 0) {
                player->f4 = 0;
                player->f8 = 0;
                player->f12 = 0;
                player->state = 0;
                while (StarRec_PAL_SemaTryWait(player->done) != 1)
                    ;
            }
        }
    }
    return ret;
}
