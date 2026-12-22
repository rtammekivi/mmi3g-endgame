/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "codecs.h"

struct QueueStatus {
    int count;
    int f4[2];
};

struct AnsPlayer {
    void *queue;
    int f4;
    int f8;
    int f12;
    int f16;
    int f20;
    int f24;
    int f28[5];
    int state;
};

int MsgQueue_GetStatus(void *queue, struct QueueStatus *status);
int MsgQueue_ReceiveMsg(void *queue, int *msg);
void *memset(void *p, int c, unsigned int size);
int DecoderAns_Notify(struct AnsPlayer *player, int *msg, int event) __asm__("FUN_080a1f90");
int DecoderAns_Flush(struct AnsPlayer *player) __asm__("FUN_080a1fc8");

int DecoderAns_Flush(struct AnsPlayer *player)
{
    int ret = 0;
    int event = 0;
    int last = 2;
    struct QueueStatus status;
    int msg = 0;
    int i;

    memset(&status, 0, sizeof(status));
    if (player == 0 || player->queue == 0)
        ret = 1;
    else {
        if (MsgQueue_GetStatus(player->queue, &status) != 0)
            ret = 8;
        else {
            if (player->state == 4) {
                event = 3;
                last = 4;
            }
            if (status.count != 0) {
                for (i = 0; i < status.count && ret == 0; i++) {
                    if (MsgQueue_ReceiveMsg(player->queue, &msg) != 0)
                        ret = 8;
                    else if (msg != 0)
                        ret = DecoderAns_Notify(player, &msg, event);
                }
            }
        }
        if (ret == 0) {
            ret = DecoderAns_Notify(player, &player->f4, last);
            if (ret == 0) {
                player->f4 = 0;
                player->f8 = 0;
                player->f12 = 0;
                player->state = 0;
                player->f20 = 0;
                player->f24 = 0;
            }
        }
    }
    return ret;
}
