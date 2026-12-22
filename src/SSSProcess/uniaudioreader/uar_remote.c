/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "uar.h"

#define UAR_FILE "sss/SW/uniaudioreader/uar_remote.c"

struct uarRemoteMsg {
    char type;
    char f1;
    unsigned short length;
    void *data;
};

int uarRemoteClearMsg(struct uar *uar, struct uarRemoteMsg *msg) __asm__("FUN_080fa3e8");

int uarRemoteReceiveBuffer(struct uar *uar, char *receiveBuffer, unsigned int desiredByteSize)
{
    unsigned int offset = 0;
    int received = 0;
    int run = 1;
    int ret = 1;

    if (uar == 0) {
        ret = 0;
        uarError(0, 1, "uarRemoteReceiveBuffer(), invalid parameter \"uar\"", UAR_FILE, 524);
    } else if (receiveBuffer == 0) {
        ret = 0;
        uarError(uar->cdispatcher, 1, "uarRemoteReceiveBuffer(), invalid parameter \"receiveBuffer\"", UAR_FILE, 530);
    } else if (desiredByteSize == 0) {
        ret = 0;
        uarError(uar->cdispatcher, 1, "uarRemoteReceiveBuffer(), invalid parameter \"desiredByteSize\"", UAR_FILE, 536);
    } else {
        while (offset < desiredByteSize && run) {
            if (uar->comConfig->com->receive(uar->comConfig->com, receiveBuffer + offset, desiredByteSize - offset,
                                             &received) != 0) {
                ret = 0;
                run = 0;
                uarInfo(uar->cdispatcher,
                        "uarRemoteReceiveBuffer(), function call comReceive() returns a socket error");
            } else if (received > 0)
                offset += received;
            else {
                ret = 0;
                run = 0;
            }
        }
    }
    return ret;
}

int uarRemoteClearMsg(struct uar *uar, struct uarRemoteMsg *msg)
{
    int ret = 1;

    if (uar == 0) {
        ret = 0;
        uarError(0, 1, "uarRemote(), invalid parameter \"uar\"", UAR_FILE, 940);
    } else if (msg == 0) {
        ret = 0;
        uarError(0, 1, "uarRemote(), invalid parameter \"msg\"", UAR_FILE, 945);
    } else {
        msg->type = 0;
        msg->length = 0;
        if (msg->data != 0) {
            uarFree(uar, msg->data);
            msg->data = 0;
        }
    }
    return ret;
}

int uarRemoteBreak(struct uar *uar)
{
    struct uarAmxMsg *amxMsg = 0;
    int ret = 1;

    if (uar == 0)
        uarError(0, 1, "uarRemoteBreak(), invalid parameter \"uar\"", UAR_FILE, 1722);
    else {
        if (uarAmxRequestMsgBuffer(uar, 4, 0, &amxMsg) == 0) {
            ret = 0;
            uarError(uar->cdispatcher, 1, "uarRemoteBreak(), function call uarAmxRequestMsgBuffer() failed", UAR_FILE,
                     1735);
        } else if (uarAmxSendBlock(uar, amxMsg) == 0) {
            ret = 0;
            uarError(uar->cdispatcher, 1, "uarRemoteBreak(), function call uarAmxSendBlock() failed", UAR_FILE, 1745);
        }
        if (uarGetIndicator(uar, &uar->firstBlockSent) == 0) {
            if (uarAmxStartPlaying(uar) == 0)
                uarError(uar->cdispatcher, 1, "uarRemoteBreak(), function call uarAmxStartPlaying() failed", UAR_FILE,
                         1758);
            else
                uarAmxWaitForLastBlock(uar);
        }
    }
    return ret;
}

void uarRemoteDisconnect(struct uar *uar)
{
    if (uar == 0)
        uarError(0, 1, "uarRemoteDisconnect(), invalid parameter \"uar\"", UAR_FILE, 1629);
    else if (uar->comConfig->com == 0)
        uarInfo(uar->cdispatcher, "uarRemoteDisconnect(), invalid parameter \"uar->comConfig->comHandle\"");
    else if (StarRec_PAL_MutexWait(uar->mutexCommConnect) != 0)
        uarError(uar->cdispatcher, 1, "uarGetIndicator(), function call StarRec_PAL_MutexWait() failed", UAR_FILE,
                 1644);
    else {
        if (uar->connected == 1) {
            if (uar->comConfig->com->close(uar->comConfig->com) != 0)
                uarInfo(uar->cdispatcher, "uarRemoteDisconnect(), function call comClose() failed");
            else
                uar->connected = 0;
        }
        if (StarRec_PAL_MutexSignal(uar->mutexCommConnect) != 0)
            uarError(uar->cdispatcher, 1, "uarGetIndicator(), function call StarRec_PAL_MutexSignal() failed", UAR_FILE,
                     1678);
    }
}

int uarRemoteConnect(struct uar *uar)
{
    int ret = 1;

    if (uar == 0) {
        ret = 0;
        uarError(0, 1, "uarRemoteConnect(), invalid parameter \"uar\"", UAR_FILE, 1533);
    } else if (StarRec_PAL_MutexWait(uar->mutexCommConnect) != 0) {
        ret = 0;
        uarError(uar->cdispatcher, 1, "uarRemoteConnect(), function call StarRec_PAL_MutexWait() failed", UAR_FILE,
                 1543);
    } else {
        if (uar->connected == 0) {
            if (uar->comConfig->com->open(uar->comConfig->com) != 0) {
                ret = 0;
                uarError(uar->cdispatcher, 1, "uarRemoteConnect(), function call comOpen() failed", UAR_FILE, 1560);
            } else if (uar->comConfig->com->connect(uar->comConfig->com) != 0) {
                ret = 0;
                uarError(uar->cdispatcher, 0, "uarRemoteConnect(), function call comConnect() failed", UAR_FILE, 1576);
            } else
                uar->connected = 1;
        }
        if (StarRec_PAL_MutexSignal(uar->mutexCommConnect) != 0) {
            ret = 0;
            uarError(uar->cdispatcher, 1, "uarRemoteConnect(), function call StarRec_PAL_MutexSignal() failed",
                     UAR_FILE,
                     1595);
        }
    }
    return ret;
}
