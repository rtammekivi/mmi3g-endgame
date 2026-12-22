/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "uar.h"

int MsgQueue_DeInit(void **queue);
int StarRec_LL_deInit(void **list);
int StarRec_PAL_ThreadWait(void *thread, int *result);
int StarRec_PAL_ThreadDeInit(void **thread);
void MemMgr_Shutdown(void *mgr);
int AmxSvcComp_RemoveInputChannel(void *amxSvcComp, struct uarAmxChannel *chan) __asm__("FUN_0806fa08");
int uniAudioReaderDeInit(struct uar **handle) __asm__("FUN_0809be3c");

extern char s_0815b248[], s_0815bb94[], s_0815bbc8[], s_0815bbfc[], s_0815bc38[], s_0815bc8c[], s_0815bccc[],
    s_0815bd14[], s_0815bd5c[], s_0815bd94[], s_0815bdd8[], s_0815be28[], s_0815be88[], s_0815beec[], s_0815bf48[],
    s_0815bfa8[], s_0815bff8[], s_0815c048[], s_0815c098[], s_0815c0e8[], s_0815c130[], s_0815c184[], s_0815c1d4[],
    s_0815c228[], s_0815c280[], s_0815c2d4[], s_0815c330[], s_0815c388[];

int uniAudioReaderDeInit(struct uar **handle)
{
    int ret = 0;
    int result = 0;
    struct uar *uar;
    struct uarSysCallMsg *msg;

    if (handle == 0) {
        ret = 1;
        uarError(0, 1, s_0815bb94, s_0815b248, 497);
    } else if (*handle == 0) {
        ret = 1;
        uarError(0, 1, s_0815bbc8, s_0815b248, 503);
    } else {
        uar = *handle;
        if (uar->msgQueueSysCall != 0) {
            msg = uarMalloc(uar, sizeof(struct uarSysCallMsg));
            if (msg == 0) {
                ret = 1;
                uarError(uar->cdispatcher, 1, s_0815bbfc, s_0815b248, 520);
            } else {
                msg->type = 4;
                if (MsgQueue_SendMsg(uar->msgQueueSysCall, msg, 0) != 0) {
                    ret = 1;
                    uarFree(uar, msg);
                    uarError(uar->cdispatcher, 1, s_0815bc38, s_0815b248, 540);
                }
            }
            if (MsgQueue_SendMsg(uar->msgQueueSysCall, 0, 256) != 0) {
                ret = 1;
                uarError(uar->cdispatcher, 1, s_0815bc38, s_0815b248, 554);
            }
        }
        if (uar->comConfig != 0) {
            if (uar->comConfig->com != 0) {
                if (uar->comConfig->com->close(uar->comConfig->com) != 0) {
                    ret = 1;
                    uarError(uar->cdispatcher, 1, s_0815bc8c, s_0815b248, 571);
                }
            }
            if (uar->mutexCommConnect != 0) {
                if (StarRec_PAL_MutexWait(uar->mutexCommConnect) != 0) {
                    ret = 1;
                    uarError(uar->cdispatcher, 1, s_0815bccc, s_0815b248, 587);
                } else if (StarRec_PAL_MutexSignal(uar->mutexCommConnect) != 0) {
                    ret = 1;
                    uarError(uar->cdispatcher, 1, s_0815bd14, s_0815b248, 593);
                }
            }
        }
        if (uar->syncLastBlockPlayed != 0) {
            if (uarSyncAction(uar->syncLastBlockPlayed, 1) == 0) {
                ret = 1;
                uarError(uar->cdispatcher, 1, s_0815bd5c, s_0815b248, 612);
            }
        }
        if (uniAudioReaderStop(uar) == 1) {
            ret = 1;
            uarError(uar->cdispatcher, 1, s_0815bd94, s_0815b248, 622);
        }
        if (uar->msgQueueAmx != 0) {
            if (MsgQueue_SendMsg(uar->msgQueueAmx, 0, 256) != 0) {
                ret = 1;
                uarError(uar->cdispatcher, 1, s_0815bdd8, s_0815b248, 634);
            }
        }
        if (uar->threadSysCall != 0) {
            if (StarRec_PAL_ThreadWait(uar->threadSysCall, &result) != 0) {
                ret = 1;
                uarError(uar->cdispatcher, 1, s_0815be28, s_0815b248, 652);
            }
            if (StarRec_PAL_ThreadDeInit(&uar->threadSysCall) != 0) {
                ret = 1;
                uarError(uar->cdispatcher, 1, s_0815be88, s_0815b248, 663);
            }
        }
        if (uar->threadAmx != 0) {
            if (StarRec_PAL_ThreadWait(uar->threadAmx, &result) != 0) {
                ret = 1;
                uarError(uar->cdispatcher, 1, s_0815beec, s_0815b248, 682);
            }
            if (StarRec_PAL_ThreadDeInit(&uar->threadAmx) != 0) {
                ret = 1;
                uarError(uar->cdispatcher, 1, s_0815bf48, s_0815b248, 693);
            }
        }
        if (uar->amx != 0) {
            if (AmxSvcComp_RemoveInputChannel(uar->amxSvcComp, uar->amx) != 0) {
                ret = 1;
                uarError(uar->cdispatcher, 1, s_0815bfa8, s_0815b248, 708);
            }
        }
        if (uar->syncStartPlaying != 0) {
            if (uarSyncDeInit(&uar->syncStartPlaying) == 0) {
                ret = 1;
                uarError(uar->cdispatcher, 1, s_0815bff8, s_0815b248, 721);
            }
        }
        if (uar->syncWindowing != 0) {
            if (uarSyncDeInit(&uar->syncWindowing) == 0) {
                ret = 1;
                uarError(uar->cdispatcher, 1, s_0815c048, s_0815b248, 734);
            }
        }
        if (uar->syncLastBlockPlayed != 0) {
            if (uarSyncDeInit(&uar->syncLastBlockPlayed) == 0) {
                ret = 1;
                uarError(uar->cdispatcher, 1, s_0815c098, s_0815b248, 747);
            }
        }
        if (uar->semaAmxRingBuffer != 0) {
            if (StarRec_PAL_SemaDeInit(&uar->semaAmxRingBuffer) != 0) {
                ret = 1;
                uarError(uar->cdispatcher, 1, s_0815c0e8, s_0815b248, 759);
            }
        }
        if (uar->msgQueueSysCall != 0) {
            if (MsgQueue_DeInit(&uar->msgQueueSysCall) != 0) {
                ret = 1;
                uarError(uar->cdispatcher, 1, s_0815c130, s_0815b248, 773);
            }
        }
        if (uar->msgQueueAmx != 0) {
            if (MsgQueue_DeInit(&uar->msgQueueAmx) != 0) {
                ret = 1;
                uarError(uar->cdispatcher, 1, s_0815c184, s_0815b248, 787);
            }
        }
        if (uar->lstWaitSysCalls != 0) {
            if (StarRec_LL_deInit(&uar->lstWaitSysCalls) != 0) {
                ret = 1;
                uarError(uar->cdispatcher, 1, s_0815c1d4, s_0815b248, 802);
            }
        }
        if (uar->mutexLLAccess != 0) {
            if (StarRec_PAL_MutexDeInit(&uar->mutexMemAccess) != 0) {
                ret = 1;
                uarError(uar->cdispatcher, 1, s_0815c228, s_0815b248, 817);
            }
        }
        if (uar->mutexFlags != 0) {
            if (StarRec_PAL_MutexDeInit(&uar->mutexFlags) != 0) {
                ret = 1;
                uarError(uar->cdispatcher, 1, s_0815c280, s_0815b248, 832);
            }
        }
        if (uar->mutexCommConnect != 0) {
            if (StarRec_PAL_MutexDeInit(&uar->mutexCommConnect) != 0) {
                ret = 1;
                uarError(uar->cdispatcher, 1, s_0815c2d4, s_0815b248, 847);
            }
        }
        if (uar->mutexLLAccess != 0) {
            if (StarRec_PAL_MutexDeInit(&uar->mutexLLAccess) != 0) {
                ret = 1;
                uarError(uar->cdispatcher, 1, s_0815c330, s_0815b248, 862);
            }
        }
        if (uar->comConfig != 0) {
            if (uar->comConfig->com != 0) {
                if (uar->comConfig->deInit(uar->comConfig) != 0) {
                    ret = 1;
                    uarError(uar->cdispatcher, 1, s_0815bc8c, s_0815b248, 879);
                }
            }
            if (uar->comConfig->params != 0) {
                internStarRec_PAL_free(uar->comConfig->params);
                uar->comConfig->params = 0;
            }
            internStarRec_PAL_free(uar->comConfig);
            uar->comConfig = 0;
        }
        if (uar->memoryMgr != 0)
            MemMgr_Shutdown(uar->memoryMgr);
        if (uar->syscallPlay != 0) {
            internStarRec_PAL_free(uar->syscallPlay);
            uar->syscallPlay = 0;
        }
        if (uar->syscallStop != 0) {
            internStarRec_PAL_free(uar->syscallStop);
            uar->syscallStop = 0;
        }
        if (uar->syscallGetStatus != 0) {
            internStarRec_PAL_free(uar->syscallGetStatus);
            uar->syscallGetStatus = 0;
        }
        if (uar->syscallWait != 0) {
            internStarRec_PAL_free(uar->syscallWait);
            uar->syscallWait = 0;
        }
        internStarRec_PAL_free(*handle);
        *handle = 0;
    }
    if (ret != 0) {
        uarError(0, 1, s_0815c388, s_0815b248, 936);
        ret = 0;
    }
    return ret;
}
