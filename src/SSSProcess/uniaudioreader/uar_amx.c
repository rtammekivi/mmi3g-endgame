/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "uar.h"

#define UAR_FILE "sss/SW/uniaudioreader/uar_amx.c"

int uarAmxReleaseMsgBuffer(struct uar *uar, void *amxBuffer)
{
    int ret = 0;

    if (uar == 0)
        uarError(0, 1, "uarAmxReleaseMsgBuffer(), invalid parameter \"uar\"", UAR_FILE, 556);
    else if (amxBuffer == 0)
        uarError(uar->cdispatcher, 1, "uarAmxReleaseMsgBuffer(), invalid parameter \"amxBuffer\"", UAR_FILE, 561);
    else if (uar->amx->releaseMsgBuffer(uar->amx, amxBuffer) != 0)
        uarError(uar->cdispatcher, 1, "uarAmxReleaseMsgBuffer(), function call fpReleaseInMsgBuffer() failed", UAR_FILE,
                 571);
    else
        ret = 1;
    return ret;
}

void *uarAmxProcessingThread(void *param)
{
    struct uar *uar = 0;
    struct uarAmxMsg *msg = 0;
    int end = 0;
    int discard = 0;

    if (param == 0)
        uarError(uar, 1, "uarAmxProcessingThread(), invalid handle \"param\"", UAR_FILE, 98);
    else {
        uar = param;
        while (!end) {
            if (MsgQueue_ReceiveMsg(uar->msgQueueAmx, &msg) != 0) {
                end = 1;
                uarError(uar->cdispatcher, 1, "uarAmxProcessingThread(), MsgQueue_ReceiveMsg() failed", UAR_FILE, 120);
            } else if (msg == 0)
                end = 1;
            else {
                if (msg->type == 3) {
                    uarSetIndicator(uar, &uar->firstBlockSent, 0);
                    discard = 0;
                    if (uarSyncAction(uar->syncStartPlaying, 0) == 0) {
                        end = 1;
                        uarError(uar->cdispatcher, 1, "uarAmxProcessingThread(), uarSyncAction() failed", UAR_FILE,
                                 149);
                    }
                }
                if (uarSyncAction(uar->syncWindowing, 0) == 0) {
                    end = 1;
                    uarError(uar->cdispatcher, 1, "uarAmxProcessingThread(), function call uarSyncAction() failed",
                             UAR_FILE, 162);
                }
                if (discard == 1) {
                    if (uarAmxReleaseMsgBuffer(uar, msg->buffer) == 0) {
                        end = 1;
                        uarError(uar->cdispatcher, 1,
                                 "uarAmxProcessingThread(), function call uarAmxReleaseMsgBuffer() failed", UAR_FILE,
                                 174);
                    }
                } else if (uar->amx->sendMsgIMQEx(uar->amx, msg->buffer, msg->size, 100) != 0) {
                    end = 1;
                    uarAmxReleaseMsgBuffer(uar, msg->buffer);
                    uarError(uar->cdispatcher, 1, "uarAmxProcessingThread(), function call fpSendMsgIMQEx() failed",
                             UAR_FILE, 193);
                } else if (msg->type == 3) {
                    uarSetStatus(uar, 2);
                    uarSetIndicator(uar, &uar->firstBlockSent, 1);
                }
                if (msg->type == 4)
                    discard = 1;
                uarFree(uar, msg);
                msg = 0;
            }
        }
    }
    return 0;
}

void uarAmxAudioPackagePlayedCallback(void *packagePlayedData)
{
    struct uar *uar = 0;

    if (packagePlayedData == 0)
        uarError(uar, 1, "uarAmxAudioPackagePlayedCallback(), invalid parameter \"packagePlayedData\"",
                 UAR_FILE, 259);
    else {
        uar = packagePlayedData;
        if (uar->syncWindowing == 0)
            uarError(uar->cdispatcher, 1,
                     "uarAmxAudioPackagePlayedCallback(), invalid parameter \"uar->syncWindowing\"", UAR_FILE, 268);
        else if (uarSyncAction(uar->syncWindowing, 1) == 0)
            uarError(uar->cdispatcher, 1, "uarAmxAudioPackagePlayedCallback(), function call uarSyncAction() failed",
                     UAR_FILE, 275);
    }
}

void uarAmxAudioPackageLastBlockCallback(void *packagePlayedData)
{
    struct uar *uar = 0;

    if (packagePlayedData == 0)
        uarError(uar, 1, "uarAmxAudioPackageLastBlockCallback(), invalid parameter \"packagePlayedData\"",
                 UAR_FILE, 318);
    else {
        uar = packagePlayedData;
        if (uar->syncWindowing == 0)
            uarError(uar->cdispatcher, 1,
                     "uarAmxAudioPackageLastBlockCallback(), invalid parameter \"uar->syncWindowing\"", UAR_FILE, 327);
        else if (uar->syncLastBlockPlayed == 0)
            uarError(uar->cdispatcher, 1,
                     "uarAmxAudioPackageLastBlockCallback(), invalid parameter \"uar->syncLastBlockPlayed\"", UAR_FILE,
                     332);
        else if (uarSyncAction(uar->syncWindowing, 1) == 0)
            uarError(uar->cdispatcher, 1,
                     "uarAmxAudioPackageLastBlockCallback(), function call uarSyncAction() failed", UAR_FILE, 340);
        else if (uarSyncAction(uar->syncLastBlockPlayed, 1) == 0)
            uarError(uar->cdispatcher, 1,
                     "uarAmxAudioPackageLastBlockCallback(), function call uarSyncAction() failed", UAR_FILE, 348);
    }
}

int uarAmxRequestMsgBuffer(struct uar *uar, unsigned int type, unsigned int size, struct uarAmxMsg **msgQueueAmxData)
{
    int ret = 1;
    void (*played)(void *);

    if (uar == 0) {
        ret = 0;
        uarError(0, 1, "uarAmxRequestMsgBuffer(), invalid parameter \"uar\"", UAR_FILE, 413);
    } else if (msgQueueAmxData == 0) {
        ret = 0;
        uarError(uar->cdispatcher, 1, "uarAmxRequestMsgBuffer(), invalid parameter \"msgQueueAmxData\"", UAR_FILE, 419);
    } else {
        *msgQueueAmxData = uarMalloc(uar, sizeof(struct uarAmxMsg));
        if (*msgQueueAmxData == 0) {
            ret = 0;
            uarError(uar->cdispatcher, 1, "uarAmxRequestMsgBuffer(), function call uarMalloc() failed", UAR_FILE, 432);
        } else {
            (*msgQueueAmxData)->type = type;
            (*msgQueueAmxData)->size = size;
            if (type == 0)
                played = uarAmxAudioPackagePlayedCallback;
            else if (type == 3) {
                played = uarAmxAudioPackagePlayedCallback;
                if (uarSyncAction(uar->syncStartPlaying, 2) == 0) {
                    uarFree(uar, msgQueueAmxData);
                    msgQueueAmxData = 0;
                    ret = 0;
                    uarError(uar->cdispatcher, 1, "uarAmxRequestMsgBuffer(), function call uarSyncAction(1) failed",
                             UAR_FILE, 456);
                } else if (uarSyncAction(uar->syncLastBlockPlayed, 2) == 0) {
                    uarFree(uar, msgQueueAmxData);
                    msgQueueAmxData = 0;
                    ret = 0;
                    uarError(uar->cdispatcher, 1, "uarAmxRequestMsgBuffer(), function call uarSyncAction(3) failed",
                             UAR_FILE, 468);
                }
            } else
                played = uarAmxAudioPackageLastBlockCallback;
            if (ret == 1) {
                if (uar->amx->requestMsgBuffer(uar->amx, type, played, uar, *msgQueueAmxData, size) != 0) {
                    uarFree(uar, msgQueueAmxData);
                    ret = 0;
                    uarError(uar->cdispatcher, 1,
                             "uarAmxRequestMsgBuffer(), function call fpRequestMsgBuffer() failed", UAR_FILE, 505);
                }
            }
        }
    }
    return ret;
}

int uarAmxStartPlaying(struct uar *uar)
{
    int ret = 0;

    if (uar == 0)
        uarError(0, 1, "uarAmxStartPlaying(), invalid parameter \"uar\"", UAR_FILE, 619);
    else if (uar->syncStartPlaying == 0)
        uarError(uar->cdispatcher, 1, "uarAmxStartPlaying(), invalid parameter \"uar->syncStartPlaying\"", UAR_FILE,
                 624);
    else if (uarSyncAction(uar->syncStartPlaying, 1) == 0)
        uarError(uar->cdispatcher, 1, "uarAmxStartPlaying(), function call uarSyncAction() failed", UAR_FILE, 631);
    else
        ret = 1;
    return ret;
}

int uarAmxWaitForLastBlock(struct uar *uar)
{
    int ret = 0;

    if (uar == 0)
        uarError(0, 1, "uarAmxWaitForLastBlock(), invalid parameter \"uar\"", UAR_FILE, 680);
    else if (uar->syncLastBlockPlayed == 0)
        uarError(uar->cdispatcher, 1, "uarAmxWaitForLastBlock(), invalid parameter \"uar->syncLastBlockPlayed\"",
                 UAR_FILE, 685);
    else if (uarSyncAction(uar->syncLastBlockPlayed, 0) == 0)
        uarError(uar->cdispatcher, 1, "uarAmxWaitForLastBlock(), function call uarSyncAction() failed", UAR_FILE, 693);
    else
        ret = 1;
    return ret;
}

int uarAmxSendBlock(struct uar *uar, struct uarAmxMsg *msgQueueAmxData)
{
    int ret = 0;

    if (uar == 0)
        uarError(0, 1, "uarAmxSendBlock(), invalid parameter \"uar\"", UAR_FILE, 748);
    else if (msgQueueAmxData == 0)
        uarError(uar->cdispatcher, 1, "uarAmxSendBlock(), invalid parameter \"msgQueueAmxData\"", UAR_FILE, 753);
    else if (MsgQueue_SendMsg(uar->msgQueueAmx, msgQueueAmxData, msgQueueAmxData->type != 4) != 0) {
        uarFree(uar, msgQueueAmxData);
        uarError(uar->cdispatcher, 1, "uarAmxSendBlock(), function call MsgQueue_SendMsg() failed", UAR_FILE, 773);
    } else
        ret = 1;
    return ret;
}
