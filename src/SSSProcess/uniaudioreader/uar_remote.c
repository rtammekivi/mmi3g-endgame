/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "uar.h"

#define UAR_FILE "sss/SW/uniaudioreader/uar_remote.c"

struct uarRemoteMsg {
    char type;
    char f1;
    unsigned short length;
    unsigned char *data;
};

struct uarComSend {
    struct uarCom com;
    int (*send)(struct uarCom *com, void *buffer, unsigned int size);
};

int uarRemoteClearMsg(struct uar *uar, struct uarRemoteMsg *msg) __asm__("FUN_080fa3e8");
int uarRemote(struct uar *uar, struct uarPlay *const play) __asm__("FUN_080fa714");
void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n);
unsigned int StarRec_PAL_strlen(const char *s);
char *StarRec_PAL_strcpy(char *d, const char *s);
int dynstring_init(void *str);
int dynstring_deInit(void *str);
int dynstring_append(void *str, const char *fmt, ...);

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

static inline int uarRemoteStopChecking(struct uar *uar)
{
    int ret = 0;

    if (uar == 0) {
        ret = 1;
        uarError(0, 1, "uarRemoteStopChecking(), invalid parameter \"uar\"", UAR_FILE, 1459);
    } else if (uarGetIndicator(uar, &uar->stopRequest) == 1) {
        if (uarGetIndicator(uar, &uar->firstBlockSent) == 0) {
            if (uarAmxStartPlaying(uar) == 0)
                uarError(uar->cdispatcher, 1, "uarRemoteStopChecking(), function call uarAmxStartPlaying() failed", UAR_FILE, 1476);
            else
                uarAmxWaitForLastBlock(uar);
        }
        ret = 1;
    }
    return ret;
}

static inline int uarRemoteMsgPrepFileRequest(struct uar *uar, struct uarPlay *const play, struct uarRemoteMsg *msg)
{
    int ret = 0;
    unsigned int size = 0;
    unsigned int offset;
    unsigned int i;

    if (uar == 0) {
        ret = 1;
        uarError(0, 1, "uarRemoteMsgPrepFileRequest(), invalid parameter \"uar\"", UAR_FILE, 1009);
    } else if (play == 0) {
        ret = 1;
        uarError(uar->cdispatcher, 1, "uarRemoteMsgPrepFileRequest(), invalid parameter \"play\"", UAR_FILE, 1021);
    } else {
        msg->type = 1;
        msg->length = 6;
        for (i = 0; i < play->count; i++)
            size += StarRec_PAL_strlen(play->files[i]) + 1;
        if (size > 0xffff) {
            ret = 1;
            uarError(uar->cdispatcher, 1, "uarRemoteMsgPrepFileRequest(), the sum of the filenames length overruns the maximum message data size", UAR_FILE, 1055);
        } else
            msg->length += size;
        if (ret == 0) {
            msg->data = uarMalloc(uar, msg->length);
            if (msg->data == 0) {
                ret = 1;
                uarError(uar->cdispatcher, 1, "uarRemoteMsgPrepFileRequest(), function call uarMalloc() failed", UAR_FILE, 1076);
            } else {
                StarRec_PAL_memcpy(msg->data, &uar->blockSize, 2);
                StarRec_PAL_memcpy(msg->data + 2, &uar->bundleSize, 2);
                StarRec_PAL_memcpy(msg->data + 4, &uar->sampleAlignment, 4);
                StarRec_PAL_memcpy(msg->data + 5, &play->virtualChannels, 1);
                offset = 6;
                for (i = 0; i < play->count; i++) {
                    StarRec_PAL_strcpy((char *)msg->data + offset, play->files[i]);
                    offset += StarRec_PAL_strlen(play->files[i]);
                    msg->data[offset] = 0;
                    offset++;
                }
            }
        }
    }
    return ret;
}

static inline int uarRemoteSendMsg(struct uar *uar, struct uarRemoteMsg *msg)
{
    int ret;

    if (uar == 0) {
        ret = 0;
        uarError(0, 1, "uarRemoteSendMsg(), invalid parameter \"uar\"", UAR_FILE, 430);
    } else {
        ret = ((struct uarComSend *)uar->comConfig->com)->send(uar->comConfig->com, &msg->type, 1) == 0;
        if (ret == 1)
            ret = ((struct uarComSend *)uar->comConfig->com)->send(uar->comConfig->com, &msg->length, 2) == 0;
        if (ret == 1 && msg->length != 0)
            ret = ((struct uarComSend *)uar->comConfig->com)->send(uar->comConfig->com, msg->data, msg->length) == 0;
        if (ret == 0)
            uarInfo(uar->cdispatcher, "uarRemoteSendMsg(), function comSend() failed");
    }
    if (uarRemoteClearMsg(uar, msg) == 0)
        ret = 0;
    return ret;
}

static inline int uarRemoteReceiveMsg(struct uar *uar, struct uarRemoteMsg *msg)
{
    int ret = 0;

    if (uar == 0)
        uarError(0, 1, "uarRemoteReceiveMsg(), invalid parameter \"uar\"", UAR_FILE, 614);
    else if (uarRemoteClearMsg(uar, msg) == 0)
        uarError(uar->cdispatcher, 1, "uarRemoteReceiveMsg(), function call uarRemoteResetMsg() failed", UAR_FILE, 624);
    else if (uarRemoteReceiveBuffer(uar, &msg->type, 1) == 0)
        uarInfo(uar->cdispatcher, "WARINING: uarRemoteReceiveMsg(), can't read the message type -> message incomplete");
    else if (uarRemoteReceiveBuffer(uar, (char *)&msg->length, 2) == 0)
        uarInfo(uar->cdispatcher, "WARINING: uarRemoteReceiveMsg(), can't read the message data length -> message incomplete");
    else if (msg->length != 0) {
        msg->data = uarMalloc(uar, msg->length);
        if (msg->data == 0)
            uarError(uar->cdispatcher, 1, "uarRemoteReceiveMsg(), function call uarMalloc() failed", UAR_FILE, 658);
        else if (uarRemoteReceiveBuffer(uar, (char *)msg->data, msg->length) == 0)
            uarInfo(uar->cdispatcher, "WARINING: uarRemoteReceiveMsg(), can't read the message data block -> message incomplete");
        else
            ret = 1;
    } else
        ret = 1;
    return ret;
}

static inline int uarRemoteMsgFileResponse(struct uar *uar, struct uarPlay *const play, struct uarRemoteMsg *msg)
{
    unsigned int i = 0;
    int ret = 1;
    char **text = 0;

    if (uar == 0)
        uarError(0, 1, "uarRemoteMsgFileResponse(), invalid parameter \"uar\"", UAR_FILE, 731);
    else if (msg == 0)
        uarError(uar->cdispatcher, 1, "uarRemoteMsgFileResponse(), invalid parameter \"msg\"", UAR_FILE, 746);
    else if (play == 0)
        uarError(uar->cdispatcher, 1, "uarRemoteMsgFileResponse(), invalid parameter \"play\"", UAR_FILE, 741);
    else if (msg->length == 0)
        uarError(uar->cdispatcher, 1, "uarRemoteMsgFileResponse(), invalid message length", UAR_FILE, 752);
    else {
        switch ((unsigned int)msg->data[0]) {
        case 0:
            ret = 0;
            break;
        case 1:
            ret = 3;
            break;
        case 2:
            ret = 2;
            if ((unsigned short)(play->count + 1) != msg->length)
                uarError(uar->cdispatcher, 1, "uarRemoteMsgFileResponse(), invalid message length", UAR_FILE, 797);
            else {
                for (i = 0; i < play->count; i++) {
                    if (msg->data[i + 1] == 0) {
                    } else if (msg->data[i + 1] == 1) {
                        if (dynstring_init(&text) != 0)
                            uarError(uar->cdispatcher, 1, "uarRemoteMsgFileResponse(), function call dynstring_init() failed", UAR_FILE, 829);
                        else if (dynstring_append(text, "uarRemoteMsgFileResponse(), file doest not exist: ") != 0)
                            uarError(uar->cdispatcher, 1, "uarRemoteMsgFileResponse(), function call dynstring_append() failed", UAR_FILE, 837);
                        else if (dynstring_append(text, play->files[i]) != 0)
                            uarError(uar->cdispatcher, 1, "uarRemoteMsgFileResponse(), function call dynstring_append() failed", UAR_FILE, 845);
                        else
                            uarError(uar->cdispatcher, 0, *text, UAR_FILE, 852);
                        if (text != 0) {
                            if (dynstring_deInit(&text) != 0)
                                uarError(uar->cdispatcher, 1, "uarRemoteMsgFileResponse(), function call dynstring_deInit() failed", UAR_FILE, 862);
                        }
                    } else {
                        uarError(uar->cdispatcher, 1, "uarRemoteMsgFileResponse(), invalid \"file not exist\" flag", UAR_FILE, 875);
                    }
                }
            }
            break;
        default:
            uarError(uar->cdispatcher, 1, "uarRemoteMsgFileResponse(), invalid file request response status", UAR_FILE, 888);
            break;
        }
    }
    if (uarRemoteClearMsg(uar, msg) == 0)
        ret = 1;
    return ret;
}

static inline int uarRemoteMsgSampleBlockResponse(struct uar *uar, struct uarRemoteMsg *msg, unsigned int *blocks)
{
    int ret = 0;
    struct uarAmxMsg *amxMsg = 0;
    unsigned short size = 0;
    unsigned int offset = 0;
    unsigned char result = 0;
    unsigned int type;
    unsigned short i;

    if (uar == 0) {
        ret = 1;
        uarError(0, 1, "uarRemoteMsgSampleBlockResponse(), invalid parameter \"uar\"", UAR_FILE, 1227);
    } else if (msg == 0) {
        ret = 1;
        uarError(uar->cdispatcher, 1, "uarRemoteMsgSampleBlockResponse(), invalid parameter \"msg\"", UAR_FILE, 1233);
    } else if (blocks == 0) {
        ret = 1;
        uarError(uar->cdispatcher, 1, "uarRemoteMsgSampleBlockResponse(), invalid parameter \"blocks\"", UAR_FILE, 1239);
    } else if (msg->length <= 2) {
        ret = 4;
        uarError(uar->cdispatcher, 1, "uarRemoteMsgSampleBlockResponse(), the length of the message data is too short", UAR_FILE, 1249);
    } else {
        for (i = 0; i < uar->bundleSize && offset < msg->length; i++) {
            StarRec_PAL_memcpy(&result, msg->data + offset, 4);
            StarRec_PAL_memcpy(&size, msg->data + offset + 1, 2);
            switch (result) {
            case 0:
                type = 4;
                ret = 3;
                if (*blocks < uar->preBufferSize)
                    *blocks = uar->preBufferSize - 1;
                uarInfo(uar->cdispatcher, "uarRemoteMsgSampleBlockResponse(), receiving sample blocks aborted");
                break;
            case 1:
                type = 3;
                break;
            case 2:
                type = 0;
                break;
            case 3:
                type = 5;
                ret = 6;
                if (*blocks < uar->preBufferSize)
                    *blocks = uar->preBufferSize - 1;
                break;
            default:
                type = 4;
                ret = 1;
                if (*blocks < uar->preBufferSize)
                    *blocks = uar->preBufferSize - 1;
                uarError(uar->cdispatcher, 1, "uarRemoteMsgSampleBlockResponse(), undefined sample block response result", UAR_FILE, 1330);
                break;
            }
            if (uarAmxRequestMsgBuffer(uar, type, size, &amxMsg) == 0) {
                ret = 1;
                uarError(uar->cdispatcher, 1, "uarRemoteMsgSampleBlockResponse(), function call uarAmxRequestMsgBuffer() failed", UAR_FILE, 1344);
            } else {
                if (size != 0)
                    StarRec_PAL_memcpy(amxMsg->buffer, msg->data + offset + 3, size);
                if (uarAmxSendBlock(uar, amxMsg) == 0) {
                    ret = 1;
                    uarError(uar->cdispatcher, 1, "uarRemoteMsgSampleBlockResponse(), function call uarAmxSendBlock() failed", UAR_FILE, 1364);
                }
                (*blocks)++;
                if (*blocks == uar->preBufferSize) {
                    if (uarAmxStartPlaying(uar) == 0)
                        ret = 1;
                }
                if (ret == 6) {
                    if (type == 5) {
                        if (uarAmxWaitForLastBlock(uar) == 0)
                            ret = 1;
                    }
                }
            }
            if (ret != 0)
                i = uar->bundleSize;
            offset += size + 3;
        }
    }
    if (uarRemoteClearMsg(uar, msg) == 0)
        ret = 1;
    return ret;
}

static inline int uarRemoteMsgPrepSampleBlockRequest(struct uar *uar, struct uarRemoteMsg *msg)
{
    int ret = 1;

    if (uar == 0) {
        ret = 0;
        uarError(0, 1, "uarRemoteMsgPrepSampleBlockRequest(), invalid parameter \"uar\"", UAR_FILE, 1161);
    } else if (msg == 0) {
        ret = 0;
        uarError(uar->cdispatcher, 1, "uarRemoteMsgPrepSampleBlockRequest(), invalid parameter \"msg\"", UAR_FILE, 1167);
    } else {
        msg->type = 3;
        msg->length = 0;
        msg->data = 0;
    }
    return ret;
}

int uarRemote(struct uar *uar, struct uarPlay *const play)
{
    int ret = 0;
    int state = 0;
    struct uarRemoteMsg msg = { 0 };
    int type = 0;
    unsigned int blocks = 0;

    if (uar == 0) {
        ret = 1;
        uarError(0, 1, "uarRemote(), invalid parameter \"uar\"", UAR_FILE, 194);
    } else if (play == 0) {
        ret = 1;
        uarError(uar->cdispatcher, 1, "uarRemote(), invalid parameter \"play\"", UAR_FILE, 200);
    } else {
        while (state != 7) {
            if (uarRemoteStopChecking(uar) == 1) {
                uarRemoteDisconnect(uar);
                state = 7;
            } else if (state == 0) {
                if (uarRemoteConnect(uar) == 1)
                    state = 2;
                else {
                    ret = 4;
                    state = 7;
                    uarInfo(uar->cdispatcher, "uarRemote(), unexpected exit (STATE_CONNECT)");
                }
            } else if (state == 2) {
                if (uarRemoteMsgPrepFileRequest(uar, play, &msg) == 0) {
                    type = 2;
                    state = 1;
                } else {
                    state = 6;
                    uarInfo(uar->cdispatcher, "uarRemote(), unexpected exit (STATE_PREPARE_FILE_REQ)");
                }
            } else if (state == 1) {
                if (uarRemoteSendMsg(uar, &msg) == 1)
                    state = 4;
                else {
                    uarRemoteBreak(uar);
                    ret = 4;
                    state = 6;
                    uarInfo(uar->cdispatcher, "uarRemote(), unexpected exit (STATE_SEND_MSG)");
                }
            } else if (state == 4) {
                if (uarRemoteReceiveMsg(uar, &msg) == 1)
                    state = 5;
                else {
                    uarRemoteBreak(uar);
                    ret = 4;
                    state = 6;
                    uarInfo(uar->cdispatcher, "uarRemote(), unexpected exit (STATE_RECEIVE_MSG)");
                }
            } else if (state == 5) {
                if (type == (unsigned char)msg.type) {
                    if (type == 2) {
                        ret = uarRemoteMsgFileResponse(uar, play, &msg);
                        if (ret == 0)
                            state = 3;
                        else {
                            uarRemoteBreak(uar);
                            state = 6;
                            uarInfo(uar->cdispatcher, "uarRemote(), unexpected exit (STATE_ANALYZE_MSG)");
                        }
                    } else if (type == 4) {
                        ret = uarRemoteMsgSampleBlockResponse(uar, &msg, &blocks);
                        if (ret == 0)
                            state = 3;
                        else
                            state = 6;
                    } else {
                        state = 6;
                        uarError(uar->cdispatcher, 1, "uarRemote(), unexpected message type", UAR_FILE, 333);
                    }
                } else {
                    uarRemoteBreak(uar);
                    state = 6;
                    uarInfo(uar->cdispatcher, "uarRemote(), the received message type was not expected, unexpected exit (STATE_ANALYZE_MSG)");
                }
            } else if (state == 3) {
                if (uarRemoteMsgPrepSampleBlockRequest(uar, &msg) == 1) {
                    type = 4;
                    state = 1;
                } else {
                    uarRemoteBreak(uar);
                    state = 6;
                }
            } else if (state == 6) {
                uarRemoteDisconnect(uar);
                state = 7;
            } else {
                ret = 1;
                state = 7;
                uarError(uar->cdispatcher, 1, "uarRemote(), undefined status", UAR_FILE, 377);
            }
        }
    }
    if (uarRemoteClearMsg(uar, &msg) == 0)
        ret = 1;
    return ret;
}
