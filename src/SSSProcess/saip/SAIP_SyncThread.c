/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

struct SAIPDevData;
struct SAIPDevCBData;

struct SaipAmxChannel {
    int (*setModeSwitchCb)(struct SaipAmxCtrl *ctrl, void *fn, void *arg, int post, int remove);
    void *f4;
    int (*requestMsg)(struct SaipAmxCtrl *ctrl, int type, void *fn, void *arg, void **msg, unsigned int size);
    int (*releaseMsg)(struct SaipAmxCtrl *ctrl, void *msg);
    int (*sendMsg)(struct SaipAmxCtrl *ctrl, void *msg, int prio);
    void *f20[4];
    int (*setValue)(struct SaipAmxCtrl *ctrl, void **msg, int id, int type, int value);
    int (*setMuxType)(struct SaipAmxCtrl *ctrl, int type);
    int (*setSampleRate)(struct SaipAmxCtrl *ctrl, unsigned short rate);
    int (*setNumChannels)(struct SaipAmxCtrl *ctrl, unsigned short cnt);
    int (*setFrameSize)(struct SaipAmxCtrl *ctrl, unsigned int size);
};

struct SaipPitch {
    int f0;
    int absolute;
    int voicing;
};

struct SaipSseResult {
    int f0;
    int f4;
    short **data;
    short **ref;
    struct SaipPitch *pitch;
};

struct SaipFrameInfo {
    int f0[4];
};

int StarRec_PAL_SemaWait(void *sema);
int StarRec_CC_InputProcessing(void *cc, void *bufs, struct SaipFrameInfo *info, int *more, int *last);
int StarRec_CC_GetControlValue(void *cc, int id, unsigned int *value);
int StarRec_CC_Reset(void *cc);
int StarRec_CC_InputGetProcessedSamples(void *input, int *cnt);
int *PaCo_GetReleaseArray(void *paco);
int sseProcess(void *sse, void *result, short **data, short **ref, short **recv);
int Pdb_Write(void *pdb, void *out) __asm__("FUN_080a4b40");
int SAIPDevCBData_GetDevType(struct SAIPDevCBData *cb, int *type) __asm__("FUN_080f8fa6");
int SAIPDevCBData_GetF36(struct SAIPDevCBData *cb, int *value) __asm__("FUN_080f9302");
int SAIPDevCBData_GetPaCo(struct SAIPDevCBData *cb, void **paco) __asm__("FUN_080f92da");
int SAIPDevCBData_GetSrcList(struct SAIPDevCBData *cb, struct SAIPSrcData **src) __asm__("FUN_080f92b4");
int SAIPDevData_DevDataGetCBData(void *list, struct SAIPDevData **dev) __asm__("FUN_080f844e");
int SAIPDevData_DevDataGetNext(struct SAIPDevData *dev, struct SAIPDevData **next) __asm__("FUN_080f84a4");
int SAIPDevData_DevDataListGetBuffer(struct SAIPDevData *dev, struct SAIPDevCBData **cb) __asm__("FUN_080f8474");
int SAIPDevData_ReleaseAMXPckts(struct SAIPDevData *dev) __asm__("FUN_080f84cc");
int SAIPDevData_ResetAMXPckts(struct SAIPDevData *dev) __asm__("FUN_080f87c8");
int SAIPSrcData_GetNext(struct SAIPSrcData *src, struct SAIPSrcData **next) __asm__("FUN_0809aa24");
int SAIPSrc_ReadF0(struct SAIPSrcData *src, void **input) __asm__("FUN_0809aaa2");
int SAIPSrc_ReadF4(struct SAIPSrcData *src, int *no) __asm__("FUN_0809aaec");
void SAIP_1179(struct Saip *saip) __asm__("FUN_080950c0");
void SAIP_1180(struct Saip *saip) __asm__("FUN_0809510c");

extern char s_08158814[], s_08158848[], s_0815887c[], s_08158888[], s_081588c0[], s_081588ec[], s_08158924[],
    s_08158960[], s_0815899c[], s_08157ed8[], s_081589d8[], s_08157f10[], s_08158a0c[], s_08158a14[], s_08158a50[],
    s_08158a78[], s_08158ab8[], s_08158ac4[], s_08158afc[], s_08158b38[], s_08158b3c[], s_08158b70[], s_08158bb0[],
    s_08158c08[], s_08158c68[], s_08158ca0[], s_08158cdc[], s_08158d10[], s_08157eb8[], s_08158d48[], s_08158d7c[],
    s_08158dc4[], s_08158dfc[], s_08158e44[], s_08158e88[], s_08158ec8[], s_08158f04[], s_08158f48[], s_08158f84[],
    s_08158fbc[], s_08158ff8[], s_08159038[], s_08159080[], s_081590b8[], s_081590f8[], s_0815912c[];

static inline int SAIP_SendStartMsgToAMX(struct Saip *saip)
{
    int ret = 1;
    unsigned int channels;
    void *msg = 0;

    if (saip == 0)
        ret = 5;
    else {
        if (saip->f88[3] == 1)
            channels = saip->f152[0] + saip->f152[1];
        else
            channels = saip->f152[0];
        if (channels != 0) {
            if (((struct SaipAmxChannel *)saip->amxCtrl)->setMuxType(saip->amxCtrl, 2) != 0) {
                msg = 0;
                SAIP_SendError(saip, s_081588ec);
                ret = 3;
            } else if (((struct SaipAmxChannel *)saip->amxCtrl)->setSampleRate(saip->amxCtrl, saip->f140) != 0) {
                msg = 0;
                SAIP_SendError(saip, s_08158924);
                ret = 3;
            } else if (((struct SaipAmxChannel *)saip->amxCtrl)->setNumChannels(saip->amxCtrl, channels) != 0) {
                msg = 0;
                SAIP_SendError(saip, s_08158960);
                ret = 3;
            } else if (((struct SaipAmxChannel *)saip->amxCtrl)->setFrameSize(saip->amxCtrl, saip->f148 * 2) != 0) {
                msg = 0;
                SAIP_SendError(saip, s_0815899c);
                ret = 3;
            }
        }
        if (ret == 1) {
            if (((struct SaipAmxChannel *)saip->amxCtrl)->requestMsg(saip->amxCtrl, 3, 0, 0, &msg, 0) != 0) {
                SAIP_SendError(saip, s_08157ed8);
                ret = 3;
            } else if (saip->amxCtrl->sendMsg(saip->amxCtrl, msg, 100) != 0) {
                saip->amxCtrl->releaseMsg(saip->amxCtrl, msg);
                msg = 0;
                SAIP_SendError(saip, s_081589d8);
                ret = 3;
            }
        }
        if (ret == 1) {
            if (saip->f88[3] != 1 && saip->f152[1] != 0) {
                if (((struct SaipAmxChannel *)saip->amxRefCtrl)->setMuxType(saip->amxRefCtrl, 2) != 0) {
                    msg = 0;
                    SAIP_SendError(saip, s_081588ec);
                    ret = 3;
                } else if (((struct SaipAmxChannel *)saip->amxRefCtrl)->setSampleRate(saip->amxRefCtrl, saip->f140) !=
                           0) {
                    msg = 0;
                    SAIP_SendError(saip, s_08158924);
                    ret = 3;
                } else if (((struct SaipAmxChannel *)saip->amxRefCtrl)
                               ->setNumChannels(saip->amxRefCtrl, saip->f152[1]) != 0) {
                    msg = 0;
                    SAIP_SendError(saip, s_08158960);
                    ret = 3;
                } else if (((struct SaipAmxChannel *)saip->amxRefCtrl)
                               ->setFrameSize(saip->amxRefCtrl, saip->f148 * 2) != 0) {
                    msg = 0;
                    SAIP_SendError(saip, s_0815899c);
                    ret = 3;
                }
                if (ret == 1) {
                    if (((struct SaipAmxChannel *)saip->amxRefCtrl)->requestMsg(saip->amxRefCtrl, 3, 0, 0, &msg, 0) !=
                        0) {
                        SAIP_SendError(saip, s_08157ed8);
                        ret = 3;
                    } else if (saip->amxRefCtrl->sendMsg(saip->amxRefCtrl, msg, 100) != 0) {
                        saip->amxRefCtrl->releaseMsg(saip->amxRefCtrl, msg);
                        msg = 0;
                        SAIP_SendError(saip, s_08157f10);
                        ret = 3;
                    }
                }
            }
            if (ret == 1)
                saip->f56[1] = 0;
        }
    }
    return ret;
}

static inline int SAIP_SendRecogDataToAMX(struct Saip *saip)
{
    int ret = 1;
    void *msg = 0;
    unsigned int i = 0;
    unsigned int offset = 0;
    struct SaipSseResult *res;

    if (saip->f88[1] == 1) {
        if (saip->f88[0] == 1)
            StarRec_PAL_SemaWait(saip->sema80);
        if (((struct SaipAmxChannel *)saip->amxCtrl)
                ->requestMsg(saip->amxCtrl, 1, SAIP_1180, saip, &msg, saip->f48 * 2) != 0) {
            SAIP_SendError(saip, s_08158ac4);
            ret = 3;
        } else if (Pdb_Write(saip->pdb, msg) != 0) {
            saip->amxCtrl->releaseMsg(saip->amxCtrl, msg);
            SAIP_SendError(saip, s_08158afc);
            ret = 3;
        } else {
            res = saip->sseResult;
            SAIPDbgData_Dump(saip->dbgData, 3, saip->f148 * 2, res->data[0], s_08158b38, 0);
            if (saip->amxCtrl->sendMsg(saip->amxCtrl, msg, 100) != 0) {
                saip->amxCtrl->releaseMsg(saip->amxCtrl, msg);
                msg = 0;
                SAIP_SendError(saip, s_08158b3c);
                ret = 3;
            }
        }
    }
    if (saip->f152[1] != 0 && ((struct SaipSseResult *)saip->sseResult)->ref != 0 && ret == 1) {
        if (saip->f88[0] == 1)
            StarRec_PAL_SemaWait(saip->sema84);
        msg = 0;
        if (((struct SaipAmxChannel *)saip->amxRefCtrl)
                ->requestMsg(saip->amxRefCtrl, 0, SAIP_1179, saip, &msg, saip->f148 * saip->f152[1] * 2) != 0) {
            SAIP_SendError(saip, s_08158ac4);
            ret = 3;
        } else {
            for (; i < (unsigned int)saip->f152[1] && ret == 1; i++) {
                res = saip->sseResult;
                if (res->ref[i] != 0) {
                    StarRec_PAL_memcpy((char *)msg + offset, res->ref[i], saip->f148 * 2);
                    SAIPDbgData_Dump(saip->dbgData, 3, saip->f148 * 2, (char *)msg + offset, s_08158b38,
                                     saip->f152[0] + i);
                    offset = (saip->f148 * (i + 1)) << 1;
                } else
                    ret = 3;
            }
            if (saip->amxRefCtrl->sendMsg(saip->amxRefCtrl, msg, 100) != 0) {
                saip->amxCtrl->releaseMsg(saip->amxRefCtrl, msg);
                msg = 0;
                SAIP_SendError(saip, s_08158b3c);
                ret = 3;
            }
        }
    }
    return ret;
}

static inline int SAIP_SendHandsfreeDataToAMX(struct Saip *saip, struct SaipFrameInfo *info)
{
    void *msg = 0;
    int lock;
    unsigned int offset;
    unsigned int cnt;
    unsigned int len;
    unsigned int size = saip->f148 * 2;
    int ret = 1;
    unsigned int i = 0;
    struct SaipSseResult *res;

    if (saip->f152[0] != 0 && ((struct SaipSseResult *)saip->sseResult)->data != 0 && ret == 1) {
        if (saip->f88[3] == 1)
            cnt = saip->f152[0] + saip->f152[1];
        else
            cnt = saip->f152[0];
        len = size * cnt;
        lock = saip->f88[0];
        len += sizeof(*info);
        if (lock == 1)
            StarRec_PAL_SemaWait(saip->sema80);
        if (((struct SaipAmxChannel *)saip->amxCtrl)->requestMsg(saip->amxCtrl, 8, SAIP_1180, saip, &msg, len) != 0) {
            SAIP_SendError(saip, s_08158b70);
            ret = 3;
        } else {
            if (saip->f32[0] == 1) {
                if (((struct SaipAmxChannel *)saip->amxCtrl)
                        ->setValue(saip->amxCtrl, &msg, 1, 2,
                                   ((struct SaipSseResult *)saip->sseResult)->pitch->absolute) != 0) {
                    SAIP_SendError(saip, s_08158bb0);
                    ret = 3;
                } else if (((struct SaipAmxChannel *)saip->amxCtrl)
                               ->setValue(saip->amxCtrl, &msg, 2, 2,
                                          ((struct SaipSseResult *)saip->sseResult)->pitch->voicing) != 0) {
                    SAIP_SendError(saip, s_08158c08);
                    ret = 3;
                }
            }
            if (ret == 1) {
                StarRec_PAL_memcpy(msg, info, sizeof(*info));
                offset = sizeof(*info);
                for (; i < (unsigned int)saip->f152[0] && ret == 1; i++) {
                    res = saip->sseResult;
                    if (res->data[i] != 0) {
                        StarRec_PAL_memcpy((char *)msg + offset, res->data[i], size);
                        SAIPDbgData_Dump(saip->dbgData, 3, size, (char *)msg + offset, s_08158b38, i + 1);
                        offset += size;
                    } else
                        ret = 3;
                }
                if (saip->f88[3] == 1) {
                    for (i = 0; i < (unsigned int)saip->f152[1] && ret == 1; i++) {
                        res = saip->sseResult;
                        if (res->ref[i] != 0) {
                            StarRec_PAL_memcpy((char *)msg + offset, res->ref[i], size);
                            SAIPDbgData_Dump(saip->dbgData, 3, size, (char *)msg + offset, s_08158b38,
                                             saip->f152[0] + i + 1);
                            offset += size;
                        } else
                            ret = 3;
                    }
                }
                if (ret == 1) {
                    if (saip->amxCtrl->sendMsg(saip->amxCtrl, msg, 100) != 0) {
                        SAIP_SendError(saip, s_08158c68);
                        ret = 3;
                    }
                } else if (msg != 0) {
                    saip->amxCtrl->releaseMsg(saip->amxCtrl, msg);
                    msg = 0;
                }
            }
        }
    }
    if (saip->f88[3] == 0) {
        i = 0;
        if (saip->f152[1] != 0 && ((struct SaipSseResult *)saip->sseResult)->ref != 0 && ret == 1) {
            if (saip->f88[0] == 1)
                StarRec_PAL_SemaWait(saip->sema84);
            msg = 0;
            if (ret == 1) {
                if (((struct SaipAmxChannel *)saip->amxRefCtrl)
                        ->requestMsg(saip->amxRefCtrl, 8, SAIP_1179, saip, &msg,
                                     size * saip->f152[1] + sizeof(*info)) != 0) {
                    SAIP_SendError(saip, s_08158ca0);
                    ret = 3;
                } else if (saip->f32[0] == 1) {
                    if (((struct SaipAmxChannel *)saip->amxRefCtrl)
                            ->setValue(saip->amxRefCtrl, &msg, 1, 2,
                                       ((struct SaipSseResult *)saip->sseResult)->pitch->absolute) != 0) {
                        SAIP_SendError(saip, s_08158bb0);
                        ret = 3;
                    } else if (((struct SaipAmxChannel *)saip->amxRefCtrl)
                                   ->setValue(saip->amxRefCtrl, &msg, 2, 2,
                                              ((struct SaipSseResult *)saip->sseResult)->pitch->voicing) != 0) {
                        SAIP_SendError(saip, s_08158c08);
                        ret = 3;
                    }
                }
                if (ret == 1) {
                    StarRec_PAL_memcpy(msg, info, sizeof(*info));
                    offset = sizeof(*info);
                    for (; i < (unsigned int)saip->f152[1] && ret == 1; i++) {
                        res = saip->sseResult;
                        if (res->ref[i] != 0) {
                            StarRec_PAL_memcpy((char *)msg + offset, res->ref[i], size);
                            SAIPDbgData_Dump(saip->dbgData, 3, size, (char *)msg + offset, s_08158b38,
                                             saip->f152[0] + i + 1);
                            offset += size;
                        } else
                            ret = 3;
                    }
                    if (ret == 1) {
                        if (saip->amxRefCtrl->sendMsg(saip->amxRefCtrl, msg, 100) != 0) {
                            saip->amxCtrl->releaseMsg(saip->amxRefCtrl, msg);
                            msg = 0;
                            SAIP_SendError(saip, s_08158c68);
                            ret = 3;
                        }
                    } else {
                        saip->amxCtrl->releaseMsg(saip->amxRefCtrl, msg);
                        msg = 0;
                    }
                }
            }
        }
    }
    return ret;
}

static inline int SAIP_SendSSEDataToAMX(struct Saip *saip, struct SaipFrameInfo *info)
{
    int ret = 1;

    if (saip == 0)
        ret = 5;
    else {
        switch (saip->state) {
        case 1:
            ret = 3;
            break;
        case 2:
            ret = SAIP_SendRecogDataToAMX(saip);
            break;
        case 3:
            ret = SAIP_SendHandsfreeDataToAMX(saip, info);
            break;
        }
    }
    return ret;
}

static inline int SAIP_ResetAMXPackets(struct Saip *saip)
{
    int ret = 1;
    unsigned int i = 0;
    struct SAIPDevData *dev = 0;
    struct SAIPDevCBData *cb = 0;
    struct SAIPDevData *next = 0;
    void *paco = 0;
    unsigned int cnt = 0;
    int type = 1;

    if (SAIPDevData_DevDataGetCBData(saip->devDataList, &dev) != 1) {
        SAIP_SendError(saip, s_08158d7c);
        ret = 3;
    } else if (dev == 0) {
        SAIP_SendError(saip, s_08158dc4);
        ret = 3;
    } else if (SAIPDevData_DevDataListGetElemCnt(saip->devDataList, &cnt) != 1) {
        SAIP_SendError(saip, s_08158dfc);
        ret = 3;
    } else {
        while (i < cnt && ret == 1 && dev != 0) {
            if (SAIPDevData_DevDataListGetBuffer(dev, &cb) != 1) {
                SAIP_SendError(saip, s_08158e44);
                ret = 3;
            } else if ((ret = SAIPDevCBData_GetDevType(cb, &type)) != 1)
                SAIP_SendError(saip, s_08158e88);
            else if (type == 0) {
                if (SAIPDevCBData_GetPaCo(cb, &paco) != 1) {
                    SAIP_SendError(saip, s_08158ec8);
                    ret = 3;
                } else if (paco == 0) {
                    SAIP_SendError(saip, s_08158f04);
                    ret = 3;
                } else if (SAIPDevData_ResetAMXPckts(dev) != 1)
                    SAIP_SendError(saip, s_08158f48);
            }
            if (ret == 1) {
                ret = SAIPDevData_DevDataGetNext(dev, &next);
                next = dev;
                i++;
            }
        }
    }
    return ret;
}

static inline int SAIP_ReleaseAMXPackets(struct Saip *saip)
{
    int ret = 1;
    unsigned int i = 0;
    struct SAIPSrcData *src = 0;
    struct SAIPSrcData *nextSrc = 0;
    struct SAIPDevCBData *cb = 0;
    struct SAIPDevData *dev = 0;
    struct SAIPDevData *next = 0;
    void *paco = 0;
    unsigned int cnt = 0;
    enum { D_A, D_B } type = 1;
    void *input = 0;
    int samples = 0;
    int no = 0;
    int *release;

    if (SAIPDevData_DevDataGetCBData(saip->devDataList, &dev) != 1) {
        SAIP_SendError(saip, s_08158d7c);
        ret = 3;
    } else if (dev == 0) {
        SAIP_SendError(saip, s_08158dc4);
        ret = 3;
    } else if (SAIPDevData_DevDataListGetElemCnt(saip->devDataList, &cnt) != 1) {
        SAIP_SendError(saip, s_08158dfc);
        ret = 3;
    } else {
        while (i < cnt && ret == 1 && dev != 0) {
            if (SAIPDevData_DevDataListGetBuffer(dev, &cb) != 1) {
                SAIP_SendError(saip, s_08158e44);
                ret = 3;
            } else if ((ret = SAIPDevCBData_GetDevType(cb, &type)) != 1)
                SAIP_SendError(saip, s_08158e88);
            else if (type == 0) {
                if (SAIPDevCBData_GetPaCo(cb, &paco) != 1) {
                    SAIP_SendError(saip, s_08158ec8);
                    ret = 3;
                } else if (paco == 0) {
                    SAIP_SendError(saip, s_08158f04);
                    ret = 3;
                } else if ((release = PaCo_GetReleaseArray(paco)) == 0) {
                    SAIP_SendError(saip, s_08158fbc);
                    ret = 3;
                } else if (SAIPDevCBData_GetF36(cb, &saip->f56[0]) != 1) {
                    SAIP_SendError(saip, s_08158ff8);
                    ret = 3;
                } else {
                    ret = SAIPDevCBData_GetSrcList(cb, &src);
                    while (cb != 0 && ret == 1 && src != 0) {
                        if (SAIPSrc_ReadF0(src, &input) == 1) {
                            if (SAIPSrc_ReadF4(src, &no) != 1) {
                                SAIP_SendError(saip, s_08158ff8);
                                ret = 3;
                            } else if (StarRec_CC_InputGetProcessedSamples(input, &samples) != 0)
                                SAIP_SendError(saip, s_08159038);
                            else {
                                release[no - 1] = samples;
                                if ((ret = SAIPSrcData_GetNext(src, &nextSrc)) != 1)
                                    SAIP_SendError(saip, s_08159080);
                                else
                                    src = nextSrc;
                            }
                        }
                    }
                    if (SAIPDevData_ReleaseAMXPckts(dev) != 1)
                        SAIP_SendError(saip, s_081590b8);
                }
            }
            if (ret == 1) {
                ret = SAIPDevData_DevDataGetNext(dev, &next);
                next = dev;
                i++;
            }
        }
    }
    return ret;
}

static inline int SAIP_HandleAMXPackets(struct Saip *saip)
{
    int ret = 1;
    const char *msg = 0;

    if (saip == 0)
        ret = 5;
    else if (saip->f56[0] == 1) {
        if (SAIP_SendEndMsgToAMX(saip) != 1)
            SAIP_SendError(saip, s_08158d10);
        StarRec_CC_FinalErrorString(saip->cc, &msg);
        SAIPDbgData_Dump(saip->dbgData, 4, StarRec_PAL_strlen(msg), msg, s_08157eb8, 0);
        if (StarRec_CC_Reset(saip->cc) != 0) {
            SAIP_SendError(saip, s_08158d48);
            ret = 9;
        }
        if (SAIP_ResetAMXPackets(saip) != 1) {
            SAIP_SendError(saip, s_08158f84);
            ret = 3;
        }
        saip->f56[0] = 0;
        saip->f56[1] = 1;
    } else if (SAIP_ReleaseAMXPackets(saip) != 1) {
        SAIP_SendError(saip, s_08158f84);
        ret = 3;
    }
    return ret;
}

void *SAIP_SyncThread(void *arg)
{
    struct Saip *saip;
    int ret = 1;
    int rc;
    int err;
    struct SaipFrameInfo info;
    int stop = 0;
    int more = 1;
    int last = 1;
    unsigned int overruns = 0;
    unsigned int lastOverruns = 0;

    if (arg == 0)
        return 0;
    saip = arg;
    do {
        if (StarRec_PAL_SemaWait(saip->threadSema) != 0)
            SAIP_SendError(saip, s_08158814);
        else if ((err = StarRec_PAL_MutexWait(saip->mutex)) != 0)
            SAIP_SendError(saip, s_08158848);
        else {
            if (saip->stop == 1) {
                stop = 1;
                saip->f56[0] = 1;
            }
            if (saip->state > 1) {
                ret = 1;
                last = 0;
                more = 1;
                while (ret == 1 && more != 0 && last == 0) {
                    SAIPDbgData_Dump(saip->dbgData, 2, 0, 0, s_0815887c, 0);
                    if ((rc = StarRec_CC_InputProcessing(saip->cc, (void *)saip->f164[1], &info, &more, &last)) != 0) {
                        SAIP_SendError(saip, s_08158888);
                        ret = 9;
                    } else {
                        StarRec_CC_GetControlValue(saip->cc, 3, &overruns);
                        if (lastOverruns != overruns) {
                            CDispatcher_SendInfo2Router(saip->cdispatcher, s_081588c0);
                            lastOverruns = overruns;
                        }
                        if (more != 0 || last != 0) {
                            if (saip->f56[1] == 1)
                                SAIP_SendStartMsgToAMX(saip);
                            ret = SAIPDbgData_DumpSrcChannels(saip->dbgData, (short **)saip->f164[1], saip->f164[0],
                                                              saip->f144);
                            SAIPDbgData_Dump(saip->dbgData, 5, 0, 0, s_08158a0c, 0);
                            if (StarRec_PAL_MutexWait(saip->sseMutex) != 0) {
                                SAIP_SendError(saip, s_08158a14);
                                ret = 3;
                            } else {
                                if (sseProcess(saip->sse, saip->sseResult, saip->dataBufs, saip->recvBufs,
                                               saip->refBufs) != 0) {
                                    SAIP_SendError(saip, s_08158a50);
                                    ret = 8;
                                    SAIP_SendSSEError(saip);
                                }
                                if (StarRec_PAL_MutexSignal(saip->sseMutex) != 0) {
                                    SAIP_SendError(saip, s_08158a78);
                                    ret = 3;
                                }
                            }
                            SAIPDbgData_Dump(saip->dbgData, 5, 0, 0, s_08158ab8, 0);
                            if (ret == 1) {
                                if ((ret = SAIP_SendSSEDataToAMX(saip, &info)) != 1)
                                    SAIP_SendError(saip, s_08158cdc);
                            }
                        }
                    }
                }
                if (saip->f88[0] == 1) {
                    if (SAIP_HandleAMXPackets(saip) != 1)
                        SAIP_SendError(saip, s_081590f8);
                }
            }
            if (StarRec_PAL_MutexSignal(saip->mutex) != 0)
                SAIP_SendError(saip, s_0815912c);
        }
    } while (stop == 0);
    return 0;
}
