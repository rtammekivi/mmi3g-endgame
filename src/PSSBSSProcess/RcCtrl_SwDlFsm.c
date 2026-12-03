/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct RcCtrl {
    void *owner;
    char pad4[0x14 - 4];
    void *device;
};

struct RcSwdlTimer {
    void *handle;
    int id;
    struct RcCtrl *rc;
    struct RcSlot *slot;
};

struct RcSwdl {
    void *mutex;
    int state;
    int lastCmd;
    void *req;
    unsigned int retries;
    int pad14;
    struct RcSwdlTimer timer;
};

struct RcSlot {
    char name[0xc8];
    struct RcSwdl swdl;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
int StarRec_PAL_TimerStart(void *handle, int ms, int (*cb)(int id, struct RcSwdlTimer *t), struct RcSwdlTimer *t, int *id) __asm__("FUN_08046b00");
int StarRec_PAL_TimerStop(void *handle, int id) __asm__("FUN_0804855c");
int RcCtrl_SendGCFResp(struct RcCtrl *rc, void *gcf, const char *name, const char *value) __asm__("FUN_08102de0");
int RcCtrl_RcSwdl_Evnt(struct RcCtrl *rc, struct RcSlot *slot, int mode) __asm__("FUN_0810455c");
int RcCtrl_RcSwdl_DeviceDisconnect(struct RcCtrl *rc, void *device) __asm__("FUN_08104610");
int RcCtrl_RcSwdl_Connection(struct RcCtrl *rc, struct RcSlot *slot, int connect) __asm__("FUN_0810471c");
int sRcCtrl_SwDlTimerCallback(int id, struct RcSwdlTimer *t) __asm__("FUN_08104de4");
int RcCtrl_RcSwdl_Call(struct RcCtrl *rc, struct RcSlot *slot, int mode) __asm__("FUN_0811d090");

extern const char *const cmdNames[] __asm__("d_082f4280");
extern const char *const stateNames[] __asm__("d_082f4268");
extern const char msg_mutexWait[] __asm__("s_082f3f38");
extern const char fmt_enter[] __asm__("s_082f3f70");
extern const char msg_callFailed[] __asm__("s_082f3f9c");
extern const char name_swdlReq[] __asm__("s_082f3fcc");
extern const char s_ERROR[] __asm__("s_082f3fdc");
extern const char msg_respFailed[] __asm__("s_082f3fec");
extern const char msg_finished[] __asm__("s_082f401c");
extern const char fmt_timerStart[] __asm__("s_082f4044");
extern const char msg_timerStop[] __asm__("s_082f4078");
extern const char msg_sppClosed[] __asm__("s_082f40a8");
extern const char msg_ignored[] __asm__("s_082f4100");
extern const char msg_disconnect[] __asm__("s_082f4114");
extern const char msg_requestSpp[] __asm__("s_082f414c");
extern const char msg_connFailed[] __asm__("s_082f417c");
extern const char s_OK[] __asm__("s_082f41bc");
extern const char fmt_unexpected[] __asm__("s_082f41c8");
extern const char msg_mutexSignal[] __asm__("s_082f420c");
extern const char fmt_leave[] __asm__("s_082f4244");

int RcCtrl_SwDlFsm(struct RcCtrl *rc, struct RcSlot *slot, int cmd) __asm__("FUN_08104990");

int RcCtrl_SwDlFsm(struct RcCtrl *rc, struct RcSlot *slot, int cmd)
{
    int ret = 1;
    int again;
    int r;
    char buf[200];

    if (slot == 0)
        return 1;
    if (rc == 0)
        return 1;
    if (StarRec_PAL_MutexWait(slot->swdl.mutex) != 0)
        CDispatcher_SendError2Router(rc->owner, msg_mutexWait);
    else {
        do {
            again = 0;
            StarRec_PAL_sprintf(buf, fmt_enter, slot->name, cmdNames[cmd], stateNames[slot->swdl.state]);
            CDispatcher_SendInfo2Router(rc->owner, buf);
            switch (cmd) {
            default:
                if (slot->swdl.state != 0 && RcCtrl_RcSwdl_Call(rc, slot, 0) != 0)
                    CDispatcher_SendError2Router(rc->owner, msg_callFailed);
            case 1:
                slot->swdl.state = 0;
                if (slot->swdl.req != 0) {
                    if (RcCtrl_SendGCFResp(rc, slot->swdl.req, name_swdlReq, s_ERROR) != 0)
                        CDispatcher_SendError2Router(rc->owner, msg_respFailed);
                    slot->swdl.req = 0;
                }
                CDispatcher_SendInfo2Router(rc->owner, msg_finished);
                ret = 0;
                break;
            case 2:
                if (slot->swdl.state == 0) {
                    slot->swdl.lastCmd = cmd;
                    slot->swdl.state = 1;
                    if (RcCtrl_RcSwdl_Call(rc, slot, 1) != 0) {
                        CDispatcher_SendError2Router(rc->owner, msg_callFailed);
                        cmd = 0;
                        again = 1;
                    } else {
                        slot->swdl.state = 2;
                        slot->swdl.timer.rc = rc;
                        slot->swdl.timer.slot = slot;
                        if ((r = StarRec_PAL_TimerStart(slot->swdl.timer.handle, 60000, sRcCtrl_SwDlTimerCallback,
                                                        &slot->swdl.timer, &slot->swdl.timer.id)) != 0) {
                            StarRec_PAL_sprintf(buf, fmt_timerStart, r);
                            CDispatcher_SendError2Router(rc->owner, buf);
                            cmd = 0;
                            again = 1;
                        }
                    }
                }
                ret = 0;
                break;
            case 3:
                if (slot->swdl.state == 0) {
                    slot->swdl.lastCmd = cmd;
                    if (RcCtrl_RcSwdl_Connection(rc, slot, 0) != 0) {
                        CDispatcher_SendError2Router(rc->owner, msg_connFailed);
                        cmd = 0;
                        again = 1;
                    } else {
                        slot->swdl.state = 2;
                        slot->swdl.timer.rc = rc;
                        slot->swdl.timer.slot = slot;
                        if ((r = StarRec_PAL_TimerStart(slot->swdl.timer.handle, 60000, sRcCtrl_SwDlTimerCallback,
                                                        &slot->swdl.timer, &slot->swdl.timer.id)) != 0) {
                            StarRec_PAL_sprintf(buf, fmt_timerStart, r);
                            CDispatcher_SendError2Router(rc->owner, buf);
                            cmd = 0;
                            again = 1;
                        } else
                            ret = 0;
                    }
                }
                break;
            case 4:
                if (slot->swdl.state == 2) {
                    slot->swdl.state = 3;
                    cmd = 5;
                    again = 1;
                    if (StarRec_PAL_TimerStop(slot->swdl.timer.handle, slot->swdl.timer.id) != 0) {
                        cmd = 0;
                        CDispatcher_SendError2Router(rc->owner, msg_timerStop);
                    }
                } else if (slot->swdl.state == 4) {
                    CDispatcher_SendInfo2Router(rc->owner, msg_sppClosed);
                    slot->swdl.timer.rc = rc;
                    slot->swdl.timer.slot = slot;
                    if ((r = StarRec_PAL_TimerStart(slot->swdl.timer.handle, 60000, sRcCtrl_SwDlTimerCallback,
                                                    &slot->swdl.timer, &slot->swdl.timer.id)) != 0) {
                        StarRec_PAL_sprintf(buf, fmt_timerStart, r);
                        CDispatcher_SendError2Router(rc->owner, buf);
                        cmd = 0;
                        again = 1;
                    } else
                        ret = 0;
                } else {
                    CDispatcher_SendError2Router(rc->owner, msg_ignored);
                    ret = 0;
                }
                break;
            case 8:
                if (slot->swdl.state == 2) {
                    if (RcCtrl_RcSwdl_DeviceDisconnect(rc, rc->device) != 0) {
                        CDispatcher_SendError2Router(rc->owner, msg_disconnect);
                        cmd = 0;
                        again = 1;
                    } else
                        ret = 0;
                } else if (slot->swdl.state == 3) {
                    cmd = 5;
                    again = 1;
                } else if (slot->swdl.state == 4) {
                    cmd = 1;
                    again = 1;
                }
                break;
            case 7:
                if (slot->swdl.state != 0) {
                    slot->swdl.timer.rc = rc;
                    slot->swdl.timer.slot = slot;
                    if ((r = StarRec_PAL_TimerStart(slot->swdl.timer.handle, 2500, sRcCtrl_SwDlTimerCallback,
                                                    &slot->swdl.timer, &slot->swdl.timer.id)) != 0) {
                        StarRec_PAL_sprintf(buf, fmt_timerStart, r);
                        CDispatcher_SendError2Router(rc->owner, buf);
                        cmd = 0;
                        again = 1;
                    } else
                        ret = 0;
                }
                break;
            case 5:
                if (slot->swdl.state == 0 || slot->swdl.state == 3) {
                    CDispatcher_SendInfo2Router(rc->owner, msg_requestSpp);
                    if (slot->swdl.retries++ > 99) {
                        cmd = 0;
                        again = 1;
                    } else {
                        slot->swdl.state = 3;
                        if (RcCtrl_RcSwdl_Connection(rc, slot, 1) != 0) {
                            CDispatcher_SendError2Router(rc->owner, msg_connFailed);
                            cmd = 0;
                            again = 1;
                        } else {
                            StarRec_PAL_TimerStop(slot->swdl.timer.handle, slot->swdl.timer.id);
                            ret = 0;
                        }
                    }
                }
                break;
            case 6:
                if (slot->swdl.state == 3) {
                    if (StarRec_PAL_TimerStop(slot->swdl.timer.handle, slot->swdl.timer.id) != 0) {
                        CDispatcher_SendError2Router(rc->owner, msg_timerStop);
                        cmd = 0;
                        again = 1;
                    } else {
                        if (slot->swdl.lastCmd != 3 && RcCtrl_RcSwdl_Evnt(rc, slot, 1) != 0) {
                            cmd = 0;
                            again = 1;
                        }
                        if (cmd != 0 && slot->swdl.req != 0) {
                            if (RcCtrl_SendGCFResp(rc, slot->swdl.req, name_swdlReq, s_OK) != 0)
                                CDispatcher_SendError2Router(rc->owner, msg_respFailed);
                            slot->swdl.req = 0;
                            slot->swdl.state = 4;
                            ret = 0;
                        }
                    }
                }
                break;
            }
            if (ret != 0) {
                if (slot->swdl.state == 0)
                    ret = 0;
                else if (again == 0) {
                    StarRec_PAL_sprintf(buf, fmt_unexpected, cmdNames[cmd], stateNames[slot->swdl.state]);
                    CDispatcher_SendError2Router(rc->owner, buf);
                    cmd = 0;
                    again = 1;
                }
            }
        } while (again);
        if (StarRec_PAL_MutexSignal(slot->swdl.mutex) != 0)
            CDispatcher_SendError2Router(rc->owner, msg_mutexSignal);
    }
    StarRec_PAL_sprintf(buf, fmt_leave, slot->name, stateNames[slot->swdl.state]);
    CDispatcher_SendInfo2Router(rc->owner, buf);
    return ret;
}
