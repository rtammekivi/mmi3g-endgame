/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

extern char s_08157ec4[], s_081591b0[], s_081591c0[], s_08159218[], s_0815927c[], s_081594e8[], s_08159524[],
    s_08159560[], s_0815959c[], s_081595d8[], s_08159614[], s_08159650[], s_08159690[], s_081596cc[],
    s_081596f8[], s_08159748[], s_08159794[], s_081597b8[], s_081597bc[], s_081597f4[], s_08159824[],
    s_08159858[], s_0815989c[], s_081598a8[], s_081598b8[], s_081598fc[], s_0815993c[], s_0815997c[],
    s_081599bc[], s_081599d0[], s_08159a18[], s_08159a2c[], s_08159a78[], s_08159a8c[], s_08159a98[],
    s_08159aa4[], s_08159af0[], s_08159b00[], s_08159b48[], s_08159b54[], s_08159b60[], s_08159ba4[],
    s_08159bb4[], s_08159bfc[], s_08159c0c[], s_08159c54[], s_08159c64[], s_08159cac[], s_08159cbc[],
    s_08159d00[], s_08159d48[], s_08159d7c[], s_08159d8c[], s_08159da0[], s_08159db0[], s_08159df8[],
    s_08159e3c[], s_08159e80[], s_08159ec4[], s_08159f14[], s_08159f60[], s_08159fac[], s_08159ff8[],
    s_0815a040[], s_0815a04c[], s_0815a098[], s_0815a0d0[], s_0815a0f8[], s_0815a120[], s_0815a148[],
    s_0815a178[], s_0815a1ac[], s_0815a1dc[], s_0815a210[], s_0815a258[], s_0815a290[], s_0815a2d4[],
    s_0815a31c[], s_0815a350[], s_0815a378[], s_0815a3ac[], s_0815a3dc[], s_0815a408[], s_0815a438[],
    s_0815a478[], s_0815a4b0[], s_0815a4ec[];

struct SaipSseTable {
    unsigned short count;
    char *data[3];
    int size[3];
};

struct SaipCcConfig {
    int f0;
    int f4;
    unsigned int f8;
    int f12;
    unsigned int f16;
    int f20[4];
    void *getTickCount;
    void *diffTickCounts;
    long long resolution;
    int f52;
};

int sseCreate(void **sse, char *msg);
int sseInitialize(struct SaipSseTable *table, void *sse, void **result, char *msg);
int sseGetParam(void *sse, int id, int *value);
int sseSetData(void *sse, int id, int channel, int size, const void *data);
void *StarRec_PAL_fopen(const char *path, const char *mode);
int StarRec_PAL_fclose(void *file);
int StarRec_PAL_fseek(void *file, int offset, int whence);
int StarRec_PAL_ftell(void *file);
int StarRec_PAL_fread(void *buf, int size, int cnt, void *file);
int StarRec_CC_ControlConfig_Normal(struct SaipCcConfig *config);
int StarRec_CC_Init(void **cc, struct SaipCcConfig *config);
int StarRec_CC_Start(void *cc);
long long StarRec_PAL_TimerGetTickResolution(void);
int StarRec_PAL_TimerGetTickCount();
int StarRec_PAL_TimerDiffTickCounts();
int SAIPDevData_InitDevices(void *conf, void *trace, void *fn, void *list, void *f48, void *amx, int *count,
                            int *amxUsed, int instId) __asm__("FUN_080f7f3c");

static inline int saip_InitSSE_SetBSDFile(struct Saip *saip, struct SaipSseTable **table)
{
    int ret = 1;
    char *path = 0;
    unsigned short n = 0;
    int i = 0;
    unsigned int cnt = 0;
    void *file;
    int size;

    if (saip == 0)
        ret = 5;
    else {
        if (SAIPConfData_GetSSEBSDFileCount(saip->confData, (int *)&cnt) != 1)
            ret = 6;
        else {
            if (cnt > 3)
                cnt = 3;
            *table = internStarRec_PAL_calloc(1, sizeof(**table));
            if (*table == 0)
                ret = 2;
            if (ret == 1 && cnt != 0 && n < cnt) {
                ret = SAIPConfData_GetSSEBSDFile(saip->confData, 0, &path);
                while (ret == 1 && path != 0) {
                    file = StarRec_PAL_fopen(path, s_081597b8);
                    if (file == 0) {
                        if (dynstring_reset(saip->sseError) != 0 ||
                            dynstring_append(saip->sseError, s_081597bc, path) != 0)
                            SAIP_SendInfo(saip, s_081597f4);
                        else
                            SAIP_SendInfo(saip, saip->sseError->str);
                        if (n == 0)
                            ret = 3;
                    }
                    if (ret == 1 && file != 0) {
                        if (StarRec_PAL_fseek(file, 0, 2) != 0)
                            ret = 3;
                        else {
                            size = StarRec_PAL_ftell(file);
                            if (size == 0)
                                ret = 3;
                            else {
                                (*table)->size[n] = size;
                                (*table)->data[n] = internStarRec_PAL_calloc(size, 1);
                                if ((*table)->data[n] == 0)
                                    ret = 2;
                                else if (StarRec_PAL_fseek(file, 0, 0) != 0)
                                    ret = 3;
                                else if (size != StarRec_PAL_fread((*table)->data[n], 1, size, file))
                                    ret = 3;
                                else
                                    n++;
                            }
                        }
                        if (file != 0) {
                            if (StarRec_PAL_fclose(file) != 0)
                                ret = 3;
                        }
                    }
                    if (path != 0) {
                        internStarRec_PAL_free(path);
                        path = 0;
                    }
                    if (ret == 1) {
                        i++;
                        ret = SAIPConfData_GetSSEBSDFile(saip->confData, i, &path);
                    }
                }
                (*table)->count = n;
            }
        }
    }
    if (path != 0) {
        internStarRec_PAL_free(path);
        path = 0;
    }
    return ret;
}

static inline int saip_InitSSE_setRecogMode(struct Saip *saip, unsigned int inp, unsigned int ref, unsigned int rec)
{
    int ret = 1;
    const char *sw;

    if (saip == 0)
        ret = 5;
    else if (saip->sse == 0)
        ret = 4;
    else {
        if (sseSetDataString(saip->sse, s_0815989c, s_081598a8) != 0) {
            SAIP_SendError(saip, s_081598b8);
            ret = 8;
        } else if (sseSetData(saip->sse, 3, -1, 2, &inp) != 0) {
            SAIP_SendError(saip, s_081598fc);
            ret = 8;
        } else if (sseSetData(saip->sse, 31, -1, 2, &saip->f140) != 0) {
            SAIP_SendError(saip, s_0815993c);
            ret = 8;
        } else if (sseSetData(saip->sse, 30, -1, 2, &saip->f144) != 0) {
            SAIP_SendError(saip, s_0815997c);
            ret = 8;
        } else if (sseSetDataString(saip->sse, s_081599bc, s_081591c0) != 0) {
            SAIP_SendError(saip, s_081599d0);
            ret = 8;
        } else if (sseSetDataString(saip->sse, s_08159a18, s_081591c0) != 0) {
            SAIP_SendError(saip, s_08159a2c);
            ret = 8;
        } else {
            if (rec == 0) {
                if (sseSetDataString(saip->sse, s_08159a78, s_08159a8c) != 0) {
                    SAIP_SendError(saip, s_08159aa4);
                    ret = 8;
                }
            } else {
                if (sseSetDataString(saip->sse, s_08159a78, s_08159a98) != 0) {
                    SAIP_SendError(saip, s_08159aa4);
                    ret = 8;
                }
            }
        }
        if (ret == 1 && saip->f140 == 22050) {
            if (sseSetDataString(saip->sse, s_08159af0, s_081591c0) != 0) {
                SAIP_SendError(saip, s_08159b00);
                ret = 8;
            } else if (sseSetDataString(saip->sse, s_08159b48, s_08159b54) != 0) {
                SAIP_SendError(saip, s_08159b60);
                ret = 8;
            }
        }
        if (ret == 1) {
            sw = inp > 1 ? s_081591c0 : s_0815927c;
            if (sseSetDataString(saip->sse, s_08159ba4, sw) != 0) {
                SAIP_SendError(saip, s_08159bb4);
                ret = 8;
            }
        }
        if (ret == 1) {
            sw = (rec | ref) ? s_081591c0 : s_0815927c;
            if (sseSetDataString(saip->sse, s_08159bfc, sw) != 0) {
                SAIP_SendError(saip, s_08159c0c);
                ret = 8;
            } else if (sseSetDataString(saip->sse, s_08159c54, sw) != 0) {
                SAIP_SendError(saip, s_08159c64);
                ret = 8;
            }
        }
        if (ret == 1) {
            if (sseSetDataString(saip->sse, s_08159cac, s_081591c0) != 0) {
                SAIP_SendError(saip, s_08159cbc);
                ret = 8;
            } else if (sseSetDataString(saip->sse, s_081591b0, s_081591c0) != 0) {
                SAIP_SendError(saip, s_08159d00);
                ret = 8;
            }
        }
    }
    return ret;
}

static inline int saip_InitSSE_setHandsfreeMode(struct Saip *saip, unsigned int inp, unsigned int ref, unsigned int rec)
{
    int ret = 1;
    const char *sw;

    if (saip == 0)
        ret = 5;
    else if (saip->sse == 0)
        ret = 4;
    else {
        if (saip->f88[4] == 1)
            sw = s_08159d7c;
        else if (saip->f88[4] == 2)
            sw = s_08159d8c;
        else
            sw = s_08159da0;
        if (sseSetDataString(saip->sse, s_0815989c, sw) != 0) {
            SAIP_SendError(saip, s_08159db0);
            ret = 8;
        } else if (sseSetData(saip->sse, 3, -1, 2, &inp) != 0) {
            SAIP_SendError(saip, s_08159df8);
            ret = 8;
        } else if (sseSetData(saip->sse, 30, -1, 2, &saip->f148) != 0) {
            SAIP_SendError(saip, s_08159e3c);
            ret = 8;
        } else if (sseSetData(saip->sse, 31, -1, 2, &saip->f140) != 0) {
            SAIP_SendError(saip, s_08159e80);
            ret = 8;
        } else {
            if (rec == 0) {
                if (sseSetDataString(saip->sse, s_08159a78, s_08159a8c) != 0) {
                    SAIP_SendError(saip, s_08159ec4);
                    ret = 8;
                }
            } else {
                if (sseSetDataString(saip->sse, s_08159a78, s_08159a98) != 0) {
                    SAIP_SendError(saip, s_08159ec4);
                    ret = 8;
                }
            }
        }
        if (ret == 1) {
            sw = inp > 1 ? s_081591c0 : s_0815927c;
            if (sseSetDataString(saip->sse, s_08159ba4, sw) != 0) {
                SAIP_SendError(saip, s_08159f14);
                ret = 8;
            }
        }
        if (ret == 1) {
            sw = (rec | ref) ? s_081591c0 : s_0815927c;
            if (sseSetDataString(saip->sse, s_08159bfc, sw) != 0) {
                SAIP_SendError(saip, s_08159f60);
                ret = 8;
            } else if (sseSetDataString(saip->sse, s_08159c54, sw) != 0) {
                SAIP_SendError(saip, s_08159fac);
                ret = 8;
            }
        }
        if (ret == 1) {
            if (sseSetDataString(saip->sse, s_08159cac, s_081591c0) != 0) {
                SAIP_SendError(saip, s_08159ff8);
                ret = 8;
            } else if (sseSetDataString(saip->sse, s_081591b0, s_0815a040) != 0) {
                SAIP_SendError(saip, s_0815a04c);
                ret = 8;
            }
        }
    }
    return ret;
}

static inline int SAIP_SendSSEInfo(struct Saip *saip)
{
    int ret = 1;
    char msg[200];

    if (saip == 0)
        ret = 5;
    else if (dynstring_reset(saip->sseError) != 0 || sseGetErrorMessage(saip->sse, msg) != 0 ||
             dynstring_append(saip->sseError, s_08157ec4, msg) != 0)
        ret = 3;
    else
        SAIP_SendInfo(saip, saip->sseError->str);
    return ret;
}

static inline int saip_InitSSE_SetPostFile(struct Saip *saip)
{
    int ret = 1;
    char *path = 0;
    unsigned short i = 0;
    unsigned int cnt = 0;
    void *file;
    int size;
    void *data;

    if (saip == 0)
        ret = 5;
    else {
        ret = SAIPConfData_GetSSEPostCfgFileCount(saip->confData, (int *)&cnt);
        if (ret == 1 && cnt != 0) {
            ret = SAIPConfData_GetSSEPostCfgFile(saip->confData, 0, &path);
            while (ret == 1 && path != 0 && i < cnt) {
                file = StarRec_PAL_fopen(path, s_081597b8);
                if (file == 0) {
                    if (dynstring_reset(saip->sseError) != 0)
                        SAIP_SendInfo(saip, s_0815a1ac);
                    else if (dynstring_append(saip->sseError, s_081597bc, path) != 0)
                        SAIP_SendInfo(saip, s_0815a1dc);
                    else
                        SAIP_SendInfo(saip, saip->sseError->str);
                    if (i == 0)
                        ret = 3;
                }
                if (ret == 1 && file != 0) {
                    if (StarRec_PAL_fseek(file, 0, 2) != 0)
                        ret = 3;
                    else {
                        size = StarRec_PAL_ftell(file);
                        if (size == 0)
                            ret = 3;
                        else {
                            data = internStarRec_PAL_calloc(size, 1);
                            if (data == 0)
                                ret = 2;
                            else if (StarRec_PAL_fseek(file, 0, 0) != 0)
                                ret = 3;
                            else if (size != StarRec_PAL_fread(data, 1, size, file))
                                ret = 3;
                            else if (sseSetData(saip->sse, 59, -1, size, data) != 0) {
                                SAIP_SendInfo(saip, s_0815a210);
                                SAIP_SendSSEInfo(saip);
                            }
                            if (data != 0)
                                internStarRec_PAL_free(data);
                        }
                    }
                    if (file != 0) {
                        if (StarRec_PAL_fclose(file) != 0)
                            ret = 3;
                    }
                }
                if (path != 0) {
                    internStarRec_PAL_free(path);
                    path = 0;
                }
                if (ret == 1) {
                    i++;
                    ret = SAIPConfData_GetSSEPostCfgFile(saip->confData, i, &path);
                }
            }
        }
    }
    return ret;
}

static inline int SAIP_InitSSE(struct Saip *saip, int opMode, unsigned int inp, unsigned int ref, unsigned int rec)
{
    int ret = 1;
    int err = 0;
    int f152 = 0;
    int f156 = 0;
    int i = 0;
    struct SaipSseTable *table = 0;
    char msg[200];

    if (saip == 0)
        ret = 5;
    else if (ref > 1) {
        SAIP_SendError(saip, s_081596f8);
        ret = 6;
    } else if (rec > 1) {
        SAIP_SendError(saip, s_08159748);
        ret = 6;
    } else if ((err = sseCreate(&saip->sse, msg)) != 0) {
        SAIP_SendError(saip, s_08159794);
        if (saip->sse != 0)
            sseDeInit(&saip->sse, &saip->sseResult);
        ret = 8;
    } else {
        ret = SAIPConfData_GetSSESampleRate(saip->confData, &saip->f140);
        if (ret == 1) {
            ret = SAIPConfData_GetSSEFrameSize(saip->confData, &saip->f144);
            if (saip->f140 == 22050)
                saip->f148 = (unsigned int)saip->f144 >> 1;
            else
                saip->f148 = saip->f144;
        }
        if (ret == 1) {
            ret = saip_InitSSE_SetBSDFile(saip, &table);
            if (ret != 1)
                SAIP_SendError(saip, s_08159824);
        }
        if (ret == 1) {
            switch (opMode) {
            case 2:
                if (saip->f88[4] == 2)
                    SAIP_SendInfo(saip, s_08159858);
                if (saip_InitSSE_setRecogMode(saip, inp, ref, rec) != 1) {
                    SAIP_SendError(saip, s_08159d48);
                    SAIP_SendSSEError(saip);
                    if (saip->sse != 0)
                        sseDeInit(&saip->sse, &saip->sseResult);
                    ret = 8;
                }
                break;
            case 3:
                if (saip_InitSSE_setHandsfreeMode(saip, inp, ref, rec) != 1) {
                    SAIP_SendError(saip, s_0815a098);
                    SAIP_SendSSEError(saip);
                    if (saip->sse != 0)
                        sseDeInit(&saip->sse, &saip->sseResult);
                    ret = 8;
                }
                break;
            }
        }
        if (ret == 1) {
            if (sseInitialize(table, saip->sse, &saip->sseResult, msg) != 0) {
                SAIP_SendError(saip, s_0815a0d0);
                SAIP_SendSSEError(saip);
                if (saip->sse != 0)
                    sseDeInit(&saip->sse, &saip->sseResult);
                ret = 8;
            } else if (sseGetParam(saip->sse, 3, &f152) != 0) {
                SAIP_SendError(saip, s_0815a0f8);
                ret = 8;
            } else if (sseGetParam(saip->sse, 4, &f156) != 0) {
                SAIP_SendError(saip, s_0815a120);
                ret = 8;
            } else {
                saip->f152[0] = f152;
                saip->f152[1] = f156;
                saip->f32[1] = ret;
                if (opMode == 2) {
                    if (saip->f32[2] == 1) {
                        if (sseSetDataString(saip->sse, s_08159218, s_0815927c) != 0) {
                            SAIP_SendSSEError(saip);
                            ret = 8;
                        } else
                            saip->f32[1] = 0;
                    }
                    if (saip->f88[4] == 1 && ret == 1) {
                        if (sseSetDataString(saip->sse, s_0815989c, s_08159d7c) != 0) {
                            SAIP_SendSSEError(saip);
                            ret = 8;
                        }
                    }
                }
                if (saip->f144 == 0 && ret == 1) {
                    if (sseGetParam(saip->sse, 19, &saip->f144) != 0) {
                        SAIP_SendError(saip, s_0815a148);
                        ret = 8;
                    }
                }
                if (saip->f140 == 0 && ret == 1) {
                    if (sseGetParam(saip->sse, 20, &saip->f140) != 0) {
                        SAIP_SendError(saip, s_0815a178);
                        ret = 8;
                    } else if (saip->f140 == 22050)
                        saip->f148 = saip->f144;
                }
                saip_InitSSE_SetPostFile(saip);
            }
        }
        if (table != 0) {
            for (i = 0; i < table->count; i++) {
                internStarRec_PAL_free(table->data[i]);
                table->data[i] = 0;
            }
            internStarRec_PAL_free(table);
            table = 0;
        }
    }
    return ret;
}

static inline int saip_InitCC(struct Saip *saip)
{
    int ret = 1;
    void *cc = 0;
    int err = 0;
    unsigned int value = 0;
    struct SaipCcConfig config;

    if (StarRec_CC_ControlConfig_Normal(&config) != 0)
        ret = 9;
    else {
        config.f0 = 0;
        config.f4 = saip->f144;
        config.getTickCount = StarRec_PAL_TimerGetTickCount;
        config.diffTickCounts = StarRec_PAL_TimerDiffTickCounts;
        config.resolution = StarRec_PAL_TimerGetTickResolution();
        ret = SAIPConfData_GetChannelCtrlParam0(saip->confData, (int *)&value);
        if (ret == 1) {
            if (value <= 50000)
                config.f8 = value;
            else
                ret = 6;
        }
        if (ret == 1) {
            value = 0;
            ret = SAIPConfData_GetChannelCtrlParam1(saip->confData, (int *)&value);
            if (ret == 1) {
                if (value <= 2000)
                    config.f16 = value;
                else
                    ret = 6;
            }
        }
        if (ret == 1) {
            value = 0;
            ret = SAIPConfData_GetChannelCtrlParam2(saip->confData, (int *)&value);
            if (ret == 1) {
                if (value == 0)
                    config.f52 = 0;
                else
                    config.f52 = 1;
            }
        }
        if (ret == 1) {
            if ((err = StarRec_CC_Init(&cc, &config)) != 0)
                ret = 9;
            else
                saip->cc = cc;
        }
    }
    return ret;
}

static inline int saip_InitCCResultBuffer(struct Saip *saip)
{
    int ret = 1;
    void *buf;

    buf = internStarRec_PAL_calloc(saip->dataCnt + saip->recvCnt + saip->refCnt, 4);
    saip->f164[1] = (int)buf;
    if (buf == 0)
        ret = 2;
    return ret;
}

int SAIP_InitMode(struct Saip *saip, const char *mode)
{
    int ret = 1;
    unsigned int inp = 0;
    unsigned int ref = 0;
    unsigned int rec = 0;
    unsigned int cnt = 0;
    int windowing = 0;
    void *f48 = 0;
    int opMode = 0;

    if (saip == 0)
        ret = 5;
    else if (mode == 0)
        ret = 4;
    else if (SAIPConfData_GetSSEOperationMode(saip->confData, &opMode) != 1) {
        SAIP_SendError(saip, s_081594e8);
        ret = 6;
    } else if (SAIPConfData_GetInpCount(saip->confData, (int *)&inp) != 1) {
        SAIP_SendError(saip, s_08159524);
        ret = 6;
    } else if (SAIPConfData_GetRefCount(saip->confData, (int *)&ref) != 1) {
        SAIP_SendError(saip, s_08159560);
        ret = 6;
    } else if (SAIPConfData_GetRecCount(saip->confData, (int *)&rec) != 1) {
        SAIP_SendError(saip, s_0815959c);
        ret = 6;
    } else if (SAIPConfData_GetWindowing(saip->confData, &windowing) != 1) {
        SAIP_SendError(saip, s_081595d8);
        ret = 6;
    } else if (SAIPConfData_GetMultiplexSSEData(saip->confData, &saip->f88[3]) != 1) {
        SAIP_SendError(saip, s_08159614);
        ret = 6;
    } else if (SAIPConfData_GetSSEPassThrough(saip->confData, &saip->f88[4]) != 1) {
        SAIP_SendError(saip, s_08159650);
        ret = 6;
    } else if (SAIPConfData_GetSSEAdaptSwitch(saip->confData, &saip->f32[2]) != 1) {
        SAIP_SendError(saip, s_08159690);
        ret = 6;
    } else {
        cnt = inp + ref + rec;
        if (cnt == 0) {
            SAIP_SendError(saip, s_081596cc);
            ret = 6;
        } else {
            ret = SAIP_InitSSE(saip, opMode, inp, ref, rec);
            if (ret == 1 && inp != 0) {
                ret = SAIP_AllocBuffers(inp, saip->f144, &saip->dataBufs, (int)saip->name);
                if (ret != 1)
                    SAIP_SendError(saip, s_0815a258);
                else
                    saip->dataCnt = inp;
            }
        }
        if (ret == 1 && ref != 0) {
            ret = SAIP_AllocBuffers(ref, saip->f144, &saip->refBufs, (int)saip->name);
            if (ret != 1)
                SAIP_SendError(saip, s_0815a290);
            else
                saip->refCnt = ref;
        }
        if (ret == 1 && rec != 0) {
            ret = SAIP_AllocBuffers(rec, saip->f144, &saip->recvBufs, (int)saip->name);
            if (ret != 1)
                SAIP_SendError(saip, s_0815a2d4);
            else
                saip->recvCnt = rec;
        }
        if (ret == 1) {
            ret = SAIPDevData_InitDevices(saip->confData, saip->cdispatcher, saip->threadSema, saip->devDataList,
                                          saip->dbgData, saip->amxData, (int *)&f48, &saip->f88[0], (int)saip->name);
            if (ret != 1)
                SAIP_SendError(saip, s_0815a31c);
        }
        if (ret == 1) {
            ret = saip_InitCC(saip);
            if (ret != 1)
                SAIP_SendError(saip, s_0815a350);
            else {
                ret = saip_InitCCResultBuffer(saip);
                if (ret != 1)
                    SAIP_SendError(saip, s_0815a378);
            }
        }
        if (ret == 1) {
            ret = SAIP_InitDevices(saip);
            if (ret != 1)
                SAIP_SendError(saip, s_0815a3ac);
            else {
                cnt = inp + ref + rec;
                saip->f164[0] = cnt;
            }
        }
        if (ret == 1) {
            if (StarRec_CC_Start(saip->cc) != 0) {
                SAIP_SendError(saip, s_0815a3dc);
                ret = 9;
            }
        }
        if (ret == 1)
            ret = SAIP_InitPdb(saip);
        if (ret == 1 && saip->f88[0] == 1) {
            if (StarRec_PAL_SemaInit(&saip->sema80, windowing) != 0 ||
                StarRec_PAL_SemaInit(&saip->sema84, windowing) != 0) {
                SAIP_SendError(saip, s_0815a408);
                ret = 3;
            }
        }
        if (ret == 1) {
            if (saip->amxCtrl == 0)
                ret = 3;
            else if (saip->f88[0] == 1) {
                if (saip->amxCtrl->setCallbackActivation(saip->amxCtrl, 0) != 0) {
                    SAIP_SendError(saip, s_0815a438);
                    ret = 3;
                }
            }
        }
        if (ret == 1) {
            saip->f88[1] = 0;
            saip->f88[2] = 0;
            if (saip->amxCtrl->setInputSendCb(saip->amxCtrl, 0, SAIP_ActivateSendRecogDataCB, saip) != 0) {
                SAIP_SendError(saip, s_0815a478);
                ret = 3;
            }
        }
        if (ret == 1) {
            if (saip->amxRefCtrl == 0)
                ret = 3;
            else if (saip->f88[0] == 1) {
                if (saip->amxRefCtrl->setCallbackActivation(saip->amxRefCtrl, 0) != 0) {
                    SAIP_SendError(saip, s_0815a4b0);
                    ret = 3;
                }
            }
        }
        if (ret == 1) {
            if (SAIP_SetOperationMode(saip, opMode) != 1) {
                SAIP_SendError(saip, s_0815a4ec);
                ret = 3;
            }
        }
        saip->f32[0] = 0;
    }
    return ret;
}
