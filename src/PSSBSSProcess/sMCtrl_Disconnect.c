/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MCtrl_inst {
    int busy;
    char pad4[0xd0 - 4];
    int fd0;
    char padd4[0x154 - 0xd4];
    int a2dpState;
    int f158;
    int avrcpState;
    int mediaState;
    int gapHandle1;
    int gapHandle2;
    int a2dpHandle;
    int avrcpHandle;
    char pad174[0x188 - 0x174];
    int f188;
};

struct MCtrl {
    void *owner;
    char pad4[8 - 4];
    int closing;
    void *mutex;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
int MCtrl_BssA2dpDisconnect_Call(struct MCtrl *m, struct MCtrl_inst *inst) __asm__("FUN_0822c7f0");
int MCtrl_BssAvrcpDisconnect_Call(struct MCtrl *m, struct MCtrl_inst *inst) __asm__("FUN_0822d3fc");
int MCtrl_MediaClose_Call(struct MCtrl *m, struct MCtrl_inst *inst) __asm__("FUN_0822d990");
int MCtrl_MediaOpen_Call(struct MCtrl *m, struct MCtrl_inst *inst, int reopen) __asm__("FUN_0822d640");
int MCtrl_BSSServiceDisconnected_Call(struct MCtrl *m, int handle, int reason, int connected) __asm__("FUN_0822de94");
int MCtrl_MediaDisconnected_Event(struct MCtrl *m, struct MCtrl_inst *inst) __asm__("FUN_0822e1b4");
int sMCtrl_Disconnect(struct MCtrl *m, struct MCtrl_inst *inst, int which) __asm__("FUN_08229da4");

extern const char msg_badInst[] __asm__("s_08390e14");
extern const char msg_waitFailed[] __asm__("s_08390e48");
extern const char msg_signalFailed[] __asm__("s_08390e8c");
extern const char msg_mediaDiscFailed[] __asm__("s_08390ed4");
extern const char msg_badState[] __asm__("s_08390f2c");

int sMCtrl_Disconnect(struct MCtrl *m, struct MCtrl_inst *inst, int which)
{
    int ret = 0;
    int avrcp = 0;
    int a2dp = 0;
    int state = 1;

    if (m == 0)
        ret = 1;
    else if (inst == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badInst);
    } else {
        switch (which) {
        case 0:
            a2dp = 1;
            if (inst->fd0 != 0)
                avrcp = 1;
            break;
        case 1:
            avrcp = 1;
            if (inst->fd0 != 0)
                a2dp = 1;
            break;
        default:
            a2dp = 0;
            avrcp = 0;
            break;
        }
        while (state != 0) {
            if (StarRec_PAL_MutexWait(m->mutex) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_waitFailed);
            } else {
                if (m->closing == 1)
                    state = 0;
                else if (m->closing == 2)
                    state = 0;
                if (StarRec_PAL_MutexSignal(m->mutex) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(m->owner, msg_signalFailed);
                }
            }
            switch (state) {
            case 0:
                break;
            case 1:
                if (inst->busy == 0)
                    state = 5;
                break;
            case 5:
                if (a2dp != 0 && inst->a2dpState == 1) {
                    MCtrl_BssA2dpDisconnect_Call(m, inst);
                    inst->a2dpState = 0;
                    inst->f158 = 0;
                    inst->a2dpHandle = -1;
                }
                state = 6;
                break;
            case 6:
                if (avrcp != 0 && inst->avrcpState == 1) {
                    MCtrl_BssAvrcpDisconnect_Call(m, inst);
                    inst->avrcpState = 0;
                    inst->avrcpHandle = -1;
                }
                state = 2;
                break;
            case 2:
                if (inst->mediaState == 1) {
                    if (inst->avrcpState == 0 && inst->a2dpState == 0) {
                        if (MCtrl_MediaClose_Call(m, inst) == 0)
                            inst->mediaState = 0;
                        else
                            ret = 1;
                    } else if (inst->mediaState == 1) {
                        if (MCtrl_MediaOpen_Call(m, inst, 1) != 0)
                            ret = 1;
                    }
                }
                state = 7;
                break;
            case 7:
                if (a2dp != 0) {
                    if (MCtrl_BSSServiceDisconnected_Call(m, inst->gapHandle1, inst->f188, ret ^ 1) == 0)
                        inst->gapHandle1 = -1;
                }
                state = 8;
                break;
            case 8:
                if (avrcp != 0 && inst->fd0 == 0) {
                    if (MCtrl_BSSServiceDisconnected_Call(m, inst->gapHandle2, inst->f188, ret ^ 1) == 0)
                        inst->gapHandle2 = -1;
                }
                state = 9;
                break;
            case 9:
                if (MCtrl_MediaDisconnected_Event(m, inst) != 0)
                    CDispatcher_SendError2Router(m->owner, msg_mediaDiscFailed);
                state = 0;
                break;
            default:
                ret = 1;
                state = 0;
                CDispatcher_SendError2Router(m->owner, msg_badState);
                break;
            }
        }
    }
    return ret;
}
