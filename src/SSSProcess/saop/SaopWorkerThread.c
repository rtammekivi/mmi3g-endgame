/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saop.h"

extern char s_08155edc[], s_08155ee4[], s_08155ef0[], s_08155f1c[], s_08155f50[], s_08155fac[], s_08156014[],
    s_08156050[], s_081560c4[], s_08156110[], s_08156158[], s_081561b8[], s_08156238[], s_081562b0[], s_081562f8[],
    s_08156360[], s_081563c4[], s_0815640c[], s_08156454[], s_081564bc[], s_08156520[], s_08156568[], s_081565b0[],
    s_081565f8[], s_08156660[], s_081566c4[], s_081566f8[], s_0815672c[], s_08156774[], s_081567a8[], s_08156800[],
    s_08156850[], s_081568a4[], s_081568f0[];

void *SaopWorkerThread(void *arg)
{
    struct SaopSvcComp *comp = 0;
    struct SaopChain *chain = 0;
    void *msg = 0;
    unsigned int type = 0;
    unsigned int size = 0;
    int started = 0;
    int warned = 0;
    int r;
    int k;

    comp = arg;
    if (comp != 0) {
        do {
            SaopDbgInfo_Trace(comp->dbg, 1, s_08155edc, 0, 0, 0);
            k = comp->channel->receiveMsg(comp->channel, &type, &msg, &size);
            SaopDbgInfo_Trace(comp->dbg, 1, s_08155ee4, 0, size, msg);
            if (k != 0)
                CDispatcher_SendError2Router(comp->cdispatcher, s_08155ef0);
            else {
                switch (type) {
                case 2:
                if (started == 1) {
                    if (chain == 0)
                        CDispatcher_SendError2Router(comp->cdispatcher,
                                                     s_08155f1c);
                    else if (SaopChain_ProcessPackage(chain, 4, 0, 0) != 0)
                        CDispatcher_SendError2Router(comp->cdispatcher,
                                                     s_08155f50);
                    started = 0;
                }
                chain = 0;
                if (SaopCore_ModeSwitch(comp->core) != 0)
                    CDispatcher_SendError2Router(comp->cdispatcher,
                                                 s_08155fac);
                else if (SaopCore_GetActiveCore(comp->core, &chain) != 0)
                    CDispatcher_SendError2Router(comp->cdispatcher,
                                                 s_08156014);
                else if (chain == 0)
                    CDispatcher_SendError2Router(comp->cdispatcher,
                                                 s_08156050);
                if (comp->channel->releaseMsg(comp->channel, msg) != 0)
                    CDispatcher_SendError2Router(comp->cdispatcher,
                                                 s_081560c4);
                break;
                case 0:
                case 8:
                if (started == 1) {
                    if (chain == 0) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_08156110);
                        if (comp->channel->releaseMsg(comp->channel, msg) != 0)
                            CDispatcher_SendError2Router(comp->cdispatcher, s_08156158);
                    } else {
                        r = SaopChain_ProcessPackage(chain, type, msg, size);
                        if (r == 0)
                            warned = 0;
                        else if (r == 4) {
                            if (warned == 0) {
                                CDispatcher_SendInfo2Router(comp->cdispatcher, s_081561b8);
                                warned = 1;
                            }
                        } else {
                            if (warned == 0) {
                                warned = 1;
                                CDispatcher_SendError2Router(comp->cdispatcher, s_08156238);
                            }
                            if (comp->channel->releaseMsg(comp->channel, msg) != 0)
                                CDispatcher_SendError2Router(comp->cdispatcher, s_08156158);
                        }
                    }
                } else {
                    if (comp->channel->releaseMsg(comp->channel, msg) != 0)
                        CDispatcher_SendError2Router(comp->cdispatcher, s_08156158);
                }
                break;
                case 3:
                warned = 0;
                if (started != 0) {
                    if (comp->channel->releaseMsg(comp->channel, msg) != 0)
                        CDispatcher_SendError2Router(comp->cdispatcher,
                                                     s_081562b0);
                } else {
                    if (chain == 0) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_08156110);
                        if (comp->channel->releaseMsg(comp->channel, msg) != 0)
                            CDispatcher_SendError2Router(comp->cdispatcher,
                                                         s_081562b0);
                    } else {
                        r = SaopChain_ProcessPackage(chain, type, msg, size);
                        if (r != 0) {
                            if (r == 4)
                                CDispatcher_SendInfo2Router(comp->cdispatcher,
                                                            s_081562f8);
                            else {
                                CDispatcher_SendError2Router(comp->cdispatcher,
                                                             s_08156360);
                                if (comp->channel->releaseMsg(comp->channel, msg) != 0)
                                    CDispatcher_SendError2Router(comp->cdispatcher,
                                                                 s_081563c4);
                            }
                        }
                        started = 1;
                    }
                }
                break;
                case 4:
                if (chain == 0) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_08156110);
                    if (comp->channel->releaseMsg(comp->channel, msg) != 0)
                        CDispatcher_SendError2Router(comp->cdispatcher,
                                                     s_0815640c);
                } else {
                    r = SaopChain_ProcessPackage(chain, type, msg, size);
                    if (r != 0) {
                        if (r == 4)
                            CDispatcher_SendInfo2Router(comp->cdispatcher,
                                                        s_08156454);
                        else {
                            CDispatcher_SendError2Router(comp->cdispatcher,
                                                         s_081564bc);
                            if (comp->channel->releaseMsg(comp->channel, msg) != 0)
                                CDispatcher_SendError2Router(comp->cdispatcher,
                                                             s_08156520);
                        }
                    }
                    started = 0;
                }
                break;
                case 5:
                if (started != 1) {
                    if (comp->channel->releaseMsg(comp->channel, msg) != 0)
                        CDispatcher_SendError2Router(comp->cdispatcher,
                                                     s_08156568);
                } else {
                    if (chain == 0) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_08156110);
                        if (comp->channel->releaseMsg(comp->channel, msg) != 0)
                            CDispatcher_SendError2Router(comp->cdispatcher,
                                                         s_081565b0);
                    } else {
                        r = SaopChain_ProcessPackage(chain, type, msg, size);
                        if (r != 0) {
                            if (r == 4)
                                CDispatcher_SendInfo2Router(comp->cdispatcher,
                                                            s_081565f8);
                            else {
                                CDispatcher_SendError2Router(comp->cdispatcher,
                                                             s_08156660);
                                if (comp->channel->releaseMsg(comp->channel, msg) != 0)
                                    CDispatcher_SendError2Router(comp->cdispatcher,
                                                                 s_08156568);
                            }
                        }
                        started = 0;
                    }
                }
                break;
                case 6:
                chain = 0;
                started = 0;
                if (SaopCore_Shutdown(comp->core) != 0)
                    CDispatcher_SendError2Router(comp->cdispatcher,
                                                 s_081566c4);
                if (StarRec_PAL_SemaSignal(comp->resetSema) != 0)
                    CDispatcher_SendError2Router(comp->cdispatcher,
                                                 s_081566f8);
                if (comp->channel->releaseMsg(comp->channel, msg) != 0)
                    CDispatcher_SendError2Router(comp->cdispatcher,
                                                 s_0815672c);
                break;
                case 9:
                if (started != 1)
                    CDispatcher_SendError2Router(comp->cdispatcher, s_08156774);
                else if (chain == 0)
                    CDispatcher_SendError2Router(comp->cdispatcher,
                                                 s_08155f1c);
                else if (SaopChain_ProcessPackage(chain, type, msg, size) != 0)
                    CDispatcher_SendError2Router(comp->cdispatcher,
                                                 s_081567a8);
                if (comp->channel->releaseMsg(comp->channel, msg) != 0)
                    CDispatcher_SendError2Router(comp->cdispatcher,
                                                 s_08156800);
                break;
                case 10:
                if (started != 1)
                    CDispatcher_SendError2Router(comp->cdispatcher, s_08156774);
                else if (chain == 0)
                    CDispatcher_SendError2Router(comp->cdispatcher,
                                                 s_08155f1c);
                else if (SaopChain_ProcessPackage(chain, type, msg, size) != 0)
                    CDispatcher_SendError2Router(comp->cdispatcher,
                                                 s_08156850);
                if (comp->channel->releaseMsg(comp->channel, msg) != 0)
                    CDispatcher_SendError2Router(comp->cdispatcher,
                                                 s_081568a4);
                break;
                default:
                if (comp->channel->releaseMsg(comp->channel, msg) != 0)
                    CDispatcher_SendError2Router(comp->cdispatcher, s_081568f0);
                break;
                }
            }
        } while (type != 7);
    }
    return 0;
}
