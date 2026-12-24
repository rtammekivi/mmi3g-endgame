#include "cdchannel.h"

typedef struct GCFFV {
    struct GCFFV *next;
    char *name;
    int a8;
    int a12;
    unsigned int type;
    void *value;
} GCFFV;

typedef struct GCFMsg {
    int a0;
    int type;
    int a8;
    int a12;
    int a16;
    char *service;
    void *params;
} GCFMsg;

typedef struct SvcDesc {
    const char *name;
    int (*init)(void **comp, void *disp, void *cfg, void *arg);
    void *deinit;
    void *arg;
} SvcDesc;

typedef struct CDChannelSvc {
    const char *name;
    const char *regs;
    SvcDesc *comps;
} CDChannelSvc;

typedef struct SvcEntry {
    unsigned int hash;
    char *name;
    GCFMsg *regs;
    void *comps;
    void *calls;
    void *ctrls;
    void *notifs;
    void *events;
    void *items;
    struct SvcEntry *next;
} SvcEntry;

typedef struct CDispatcher {
    CDChannel *chan;
    void *cfg;
    int a8;
    void *parser;
    SvcEntry *services;
    int a20;
    unsigned int inst;
} CDispatcher;

int StarRec_PAL_strcmp(const char *a, const char *b);
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n);
char *StarRec_PAL_strcpy(char *dst, const char *src);
void CDC_ThrowMsg(void *d, const char *text, const char *file, int line, int type, int ret);
int CDChannel_SendMsg2Router(CDChannel *chan, const char *msg);
int dynstring_init(char ***pds);
int dynstring_append(char **ds, const char *format, ...);
int dynstring_nappend(char **ds, const char *text, int len);
int dynstring_reset(char **ds);
int dynstring_deInit(char ***pds);
int strtoi(const char *text, int len, int *value);
int ConfigMgr_GetValueString(void *config, const char *section, const char *key, char **value, int *len);
int ConfigMgr_GetValueStringDef(void *config, const char *section, const char *key, const char *def, char **value,
                                int *len);
int GCFParse_Parse(void *parser, const char *text, GCFMsg **msg);
int GCFParse_FreeGCFStruct(void *parser, GCFMsg *msg);
int GCFStruct_GetNextFV4Name(GCFFV *fv, const char *name, GCFFV **found);
int GCFStruct_setFVValueString(GCFFV *fv, const char *text);
int GCFStruct_setFVValueIdentifier(GCFFV *fv, const char *text);
int GCFStruct_SetFV_Value(GCFFV *fv, int type, int value);
int GCFStruct_FreeFV(GCFFV *fv);
int GCFCreator_Create(GCFMsg *msg, char **text);
int GCFCreator_FreeGCFMsg(char *text);
int ConfigMgr_GetValueStringElem(void *config, const char *section, const char *key, int index, char **value, int *len);
unsigned int sHash_Name(const char *text) __asm__("FUN_000121fc");
int sCDispatcher_CreateSvcComp(CDispatcher *d, void *config, const char *name, SvcDesc *desc) __asm__("FUN_00012314");
int sCDispatcher_InitService(CDispatcher *d, CDChannelSvc *svc, void *config) __asm__("FUN_00012b20");

static const char noDispatcher[] __attribute__((aligned(4))) =
    "sCDispatcher_SendCtrlRegs(): invalid parameter \"pCDispatcher\".";
static const char sourceFile[] __attribute__((aligned(4))) = "sss/SW/gcfcdchannel/cdispatcher.c";
static const char noService[] __attribute__((aligned(4))) =
    "sCDispatcher_SendCtrlRegs(): invalid parameter \"pCDChannelSvc\".";
static const char regsKey[] __attribute__((aligned(4))) = "SvcCtrlRegs";
static const char getRegsFailed[] __attribute__((aligned(4))) =
    "sCDispatcher_SendCtrlRegs(): ConfigMgr_GetValueStringDef() failed.";
static const char parseFailed[] __attribute__((aligned(4))) = "sCDispatcher_SendCtrlRegs(): GCFParse_Parse() failed.";
static const char wrongMessageType[] __attribute__((aligned(4))) =
    "sCDispatcher_SendCtrlRegs(): pretended CTRL REGS message is not from message type CTRL REGS.";
static const char wrongServiceName[] __attribute__((aligned(4))) =
    "sCDispatcher_SendCtrlRegs(): service name of configured CTRL REGS message does not match to the default CTRL REGS message.";
const char configKey[] __asm__("d_0004200c") __attribute__((visibility("hidden"), aligned(4))) = "CONFIG";
static const char getConfigFailed[] __attribute__((aligned(4))) =
    "sCDispatcher_SendCtrlRegs(): GCFStruct_GetNextFV4Name() failed.";
static const char wrongConfigType[] __attribute__((aligned(4))) =
    "sCDispatcher_SendCtrlRegs(): CTRL REGS parameter \"CONFIG\" has an invalid value type.";
static const char dynInitFailed[] __attribute__((aligned(4))) = "sCDispatcher_SendCtrlRegs(): dynstring_init() failed.";
static const char stringNotClosed[] __attribute__((aligned(4))) =
    "sCDispatcher_SendCtrlRegs(): configured string parameter is not closed by a \"'\" character.";
static const char nappendFailed[] __attribute__((aligned(4))) =
    "sCDispatcher_SendCtrlRegs(): dynstring_nappend() failed.";
static const char setStringFailed[] __attribute__((aligned(4))) =
    "sCDispatcher_SendCtrlRegs(): GCFStruct_setFVValueString() failed.";
static const char resetFailed[] __attribute__((aligned(4))) = "sCDispatcher_SendCtrlRegs(): dynstring_reset() failed.";
static const char setIdentifierFailed[] __attribute__((aligned(4))) =
    "sCDispatcher_SendCtrlRegs(): GCFStruct_setFVValueIdentifier() failed.";
static const char strtoiFailed[] __attribute__((aligned(4))) = "sCDispatcher_SendCtrlRegs(): strtoi() failed.";
static const char setValueFailed[] __attribute__((aligned(4))) =
    "sCDispatcher_SendCtrlRegs(): GCFStruct_SetFV_Value() failed.";
static const char callFormat[] __attribute__((aligned(4))) = "CALL A:99 B %s=%s ;";
static const char appendFailed[] __attribute__((aligned(4))) =
    "sCDispatcher_SendCtrlRegs(): dynstring_append() failed.";
static const char wrongBaseType[] __attribute__((aligned(4))) =
    "sCDispatcher_SendCtrlRegs(): base type of configured parameter value does not match to base type of corresponding parameter of the default CTRL REGS message.";
static const char freeStructFailed[] __attribute__((aligned(4))) =
    "sCDispatcher_SendCtrlRegs(): GCFParse_FreeGCFStruct() failed.";
static const char freeValueFailed[] __attribute__((aligned(4))) =
    "sCDispatcher_SendCtrlRegs(): GCFStruct_FreeFV() failed.";
static const char wrongParamType[] __attribute__((aligned(4))) =
    "sCDispatcher_SendCtrlRegs(): invalid parameter type within pretended CTRL REGS message.";
static const char getValueFailed[] __attribute__((aligned(4))) =
    "sCDispatcher_SendCtrlRegs(): ConfigMgr_GetValueString() failed.";
static const char createFailed[] __attribute__((aligned(4))) =
    "sCDispatcher_SendCtrlRegs(): GCFCreator_Create() failed.";
static const char sendFailed[] __attribute__((aligned(4))) =
    "sCDispatcher_SendCtrlRegs(): CDChannel_SendMsg2Router() failed.";
static const char freeMsgFailed[] __attribute__((aligned(4))) =
    "sCDispatcher_SendCtrlRegs(): GCFCreator_FreeGCFMsg() failed.";
static const char deInitFailed[] __attribute__((aligned(4))) =
    "sCDispatcher_SendCtrlRegs(): dynstring_deInit() failed.";
static const char sendRegsFailed[] __attribute__((aligned(4))) =
    "sCDispatcher_InitService(): sCDispatcher_SendCtrlRegs() failed.";
static const char addNoDispatcher[] __attribute__((aligned(4))) =
    "sCDispatcher_AddSvc(): invalid parameter \"pCDispatcher\".";
static const char addNoName[] __attribute__((aligned(4))) = "sCDispatcher_AddSvc(): invalid parameter \"pSvcName\".";
static const char addNoRegs[] __attribute__((aligned(4))) =
    "sCDispatcher_AddSvc(): invalid parameter \"(*ppSvcRegsMsg)\".";
static const char addWrongType[] __attribute__((aligned(4))) = "sCDispatcher_AddSvc(): invalid control message type.";
static const char addWrongName[] __attribute__((aligned(4))) = "sCDispatcher_AddSvc(): invalid service name.";
static const char addNoMemory[] __attribute__((aligned(4))) = "sCDispatcher_AddSvc(): no memory available.";
static const char addSvcFailed[] __attribute__((aligned(4))) =
    "sCDispatcher_InitService(): sCDispatcher_AddSvc() failed.";
static const char compNameListKey[] __attribute__((aligned(4))) = "SvcCompNameList";
static const char getCompNameFailed[] __attribute__((aligned(4))) =
    "sCDispatcher_InitServiceComps(): ConfigMgr_GetValueStringElem() failed.";
static const char createCompFailed[] __attribute__((aligned(4))) =
    "sCDispatcher_InitServiceComps(): sCDispatcher_CreateSvcComp() failed.";
static const char initCompsFailed[] __attribute__((aligned(4))) =
    "sCDispatcher_InitService(): CDChannel_InitServiceComps() failed.";
static const char regfInitFailed[] __attribute__((aligned(4))) = "sCDispatcher_InitService(): dynstring_init() failed.";
static const char regfPrefix[] __attribute__((aligned(4))) = "CTRL REGF ";
static const char regfAppendFailed[] __attribute__((aligned(4))) =
    "sCDispatcher_InitService(): dynstring_append() failed.";
const char regfEnd[] __asm__("d_000428c0") __attribute__((visibility("hidden"), aligned(4))) = ";";
static const char regfSendFailed[] __attribute__((aligned(4))) =
    "sCDispatcher_InitService(): SSChannel_SendMsg2Router() failed.";
static const char regfDeInitFailed[] __attribute__((aligned(4))) =
    "sCDispatcher_InitService(): dynstring_deInit() failed.";

static __inline__ __attribute__((always_inline)) int sCDispatcher_SendCtrlRegs(CDispatcher *d, void *config,
                                                                               CDChannelSvc *svc, GCFMsg **regs)
{
    int ret = 0;
    GCFFV *fv = NULL;
    GCFFV *old = NULL;
    char *text = NULL;
    char *out = NULL;
    char *value = NULL;
    char **ds = NULL;
    GCFMsg *call = NULL;
    int skip = 0;
    int len = 0;
    int number = 0;
    int rc;

    if (d == NULL) {
        CDC_ThrowMsg(NULL, noDispatcher, sourceFile, 2828, 1, 1);
        ret = 2;
    } else if (config == NULL) {
        CDC_ThrowMsg(d, "sCDispatcher_SendCtrlRegs(): invalid parameter \"pConfigMgr\".", sourceFile, 2834, 1, 1);
        ret = 2;
    } else if (svc == NULL) {
        CDC_ThrowMsg(d, noService, sourceFile, 2840, 1, 1);
        ret = 2;
    } else if (regs == NULL) {
        CDC_ThrowMsg(d, "sCDispatcher_SendCtrlRegs(): invalid parameter \"ppSvcRegsMsg\".", sourceFile, 2846, 1, 1);
        ret = 2;
    } else if (*regs != NULL) {
        CDC_ThrowMsg(d, "sCDispatcher_SendCtrlRegs(): invalid parameter \"(*ppSvcRegsMsg)\".", sourceFile, 2852, 1, 1);
        ret = 2;
    } else if (ConfigMgr_GetValueStringDef(config, svc->name, regsKey, svc->regs, &text, &len) != 0) {
        CDC_ThrowMsg(d, getRegsFailed, sourceFile, 2866, 1, 1);
        ret = 4;
    } else {
        if (GCFParse_Parse(d->parser, text, regs) != 0) {
            CDC_ThrowMsg(d, parseFailed, sourceFile, 2878, 1, 1);
            ret = 4;
        } else if ((*regs)->type != 1) {
            CDC_ThrowMsg(d, wrongMessageType, sourceFile, 2885, 1, 1);
            ret = 4;
        } else if (StarRec_PAL_strcmp((*regs)->service, svc->name) != 0) {
            CDC_ThrowMsg(d, wrongServiceName, sourceFile, 2893, 1, 1);
            ret = 4;
        } else if (GCFStruct_GetNextFV4Name((*regs)->params, configKey, &fv) != 0) {
            CDC_ThrowMsg(d, getConfigFailed, sourceFile, 2903, 1, 1);
            ret = 4;
        } else if (fv->type != 5) {
            CDC_ThrowMsg(d, wrongConfigType, sourceFile, 2910, 1, 1);
            ret = 4;
        } else if (dynstring_init(&ds) != 0) {
            CDC_ThrowMsg(d, dynInitFailed, sourceFile, 2917, 1, 1);
            ret = 4;
        } else {
            for (fv = fv->value; fv != NULL && ret == 0; fv = fv->next) {
                switch (ConfigMgr_GetValueString(config, svc->name, fv->name, &value, &len)) {
                case 0:
                    switch (fv->type) {
                    case 2:
                        if (*value == '\'') {
                            if (value[len - 1] != '\'') {
                                CDC_ThrowMsg(d, stringNotClosed, sourceFile, 2950, 1, 1);
                                ret = 4;
                            } else {
                                len -= 2;
                                skip = 1;
                            }
                        }
                        if (ret == 0) {
                            if (dynstring_nappend(ds, value + skip, len) != 0) {
                                CDC_ThrowMsg(d, nappendFailed, sourceFile, 2966, 1, 1);
                                ret = 4;
                            } else if (GCFStruct_setFVValueString(fv, *ds) != 0) {
                                CDC_ThrowMsg(d, setStringFailed, sourceFile, 2973, 1, 1);
                                ret = 4;
                            } else {
                                skip = 0;
                                if (dynstring_reset(ds) != 0) {
                                    CDC_ThrowMsg(d, resetFailed, sourceFile, 2985, 1, 1);
                                    ret = 4;
                                }
                            }
                        }
                        break;
                    case 1:
                        if (GCFStruct_setFVValueIdentifier(fv, value) != 0) {
                            CDC_ThrowMsg(d, setIdentifierFailed, sourceFile, 2998, 1, 1);
                            ret = 4;
                        }
                        break;
                    case 3:
                    case 4:
                        if (strtoi(value, len, &number) != 1) {
                            CDC_ThrowMsg(d, strtoiFailed, sourceFile, 3010, 1, 1);
                            ret = 4;
                        } else {
                            if (GCFStruct_SetFV_Value(fv, fv->type, number) != 0) {
                                CDC_ThrowMsg(d, setValueFailed, sourceFile, 3019, 1, 1);
                                ret = 4;
                            }
                            number = 0;
                        }
                        break;
                    case 5:
                    case 6:
                        if (dynstring_append(ds, callFormat, fv->name, value) != 0) {
                            CDC_ThrowMsg(d, appendFailed, sourceFile, 3038, 1, 1);
                            ret = 4;
                        } else if (GCFParse_Parse(d->parser, *ds, &call) != 0) {
                            CDC_ThrowMsg(d, parseFailed, sourceFile, 3045, 1, 1);
                            ret = 4;
                        } else if (dynstring_reset(ds) != 0) {
                            CDC_ThrowMsg(d, resetFailed, sourceFile, 3052, 1, 1);
                            ret = 4;
                        } else if (fv->type != ((GCFFV *)call->params)->type) {
                            CDC_ThrowMsg(d, wrongBaseType, sourceFile, 3059, 1, 1);
                            ret = 4;
                        } else {
                            old = fv->value;
                            fv->value = ((GCFFV *)call->params)->value;
                            ((GCFFV *)call->params)->value = NULL;
                            if (GCFParse_FreeGCFStruct(d->parser, call) != 0) {
                                CDC_ThrowMsg(d, freeStructFailed, sourceFile, 3077, 1, 1);
                                ret = 4;
                            } else {
                                call = NULL;
                                if (old != NULL) {
                                    if (GCFStruct_FreeFV(old) != 0) {
                                        CDC_ThrowMsg(d, freeValueFailed, sourceFile, 3091, 1, 1);
                                        ret = 4;
                                    }
                                }
                            }
                        }
                        break;
                    default:
                        CDC_ThrowMsg(d, wrongParamType, sourceFile, 3102, 1, 1);
                        ret = 4;
                        break;
                    }
                    break;
                case 9:
                    break;
                default:
                    CDC_ThrowMsg(d, getValueFailed, sourceFile, 3116, 1, 1);
                    ret = 4;
                    break;
                }
                value = NULL;
                len = 0;
            }
            if (ret == 0) {
                if (GCFCreator_Create(*regs, &out) != 0) {
                    CDC_ThrowMsg(d, createFailed, sourceFile, 3137, 1, 1);
                    ret = 4;
                } else if (CDChannel_SendMsg2Router(d->chan, out) != 0) {
                    CDC_ThrowMsg(d, sendFailed, sourceFile, 3144, 1, 1);
                    ret = 4;
                } else if (GCFCreator_FreeGCFMsg(out) != 0) {
                    CDC_ThrowMsg(d, freeMsgFailed, sourceFile, 3151, 1, 1);
                    ret = 4;
                } else {
                    out = NULL;
                }
            }
        }
        if (ds != NULL) {
            if (dynstring_deInit(&ds) != 0) {
                CDC_ThrowMsg(d, deInitFailed, sourceFile, 3170, 1, 1);
                ret = 4;
            }
        }
        if (ret != 0) {
            if (out != NULL) {
                GCFCreator_FreeGCFMsg(out);
            }
            if (old != NULL) {
                GCFStruct_FreeFV(old);
            }
            if (call != NULL) {
                GCFParse_FreeGCFStruct(d->parser, call);
            }
            if (*regs != NULL) {
                GCFParse_FreeGCFStruct(d->parser, *regs);
                *regs = NULL;
            }
        }
    }
    return ret;
}

static __inline__ __attribute__((always_inline)) int sCDispatcher_AddSvc(CDispatcher *d, const char *name,
                                                                         GCFMsg **regs)
{
    int ret = 0;
    SvcEntry *e;

    if (d == NULL) {
        CDC_ThrowMsg(NULL, addNoDispatcher, sourceFile, 592, 1, 1);
        ret = 2;
    } else if (name == NULL) {
        CDC_ThrowMsg(d, addNoName, sourceFile, 598, 1, 1);
        ret = 2;
    } else if (regs == NULL) {
        CDC_ThrowMsg(d, "sCDispatcher_AddSvc(): invalid parameter \"ppSvcRegsMsg\".", sourceFile, 604, 1, 1);
        ret = 2;
    } else if (*regs == NULL) {
        CDC_ThrowMsg(d, addNoRegs, sourceFile, 610, 1, 1);
        ret = 2;
    } else if ((*regs)->type != 1) {
        CDC_ThrowMsg(d, addWrongType, sourceFile, 619, 1, 1);
        ret = 2;
    } else if (StarRec_PAL_strcmp((*regs)->service, name) != 0) {
        CDC_ThrowMsg(d, addWrongName, sourceFile, 629, 1, 1);
        ret = 2;
    } else {
        e = internStarRec_PAL_calloc(1, sizeof(*e));
        if (e == NULL) {
            CDC_ThrowMsg(d, addNoMemory, sourceFile, 643, 1, 1);
            ret = 5;
        } else {
            e->name = internStarRec_PAL_calloc(StarRec_PAL_strlen(name) + 1, 1);
            if (e->name == NULL) {
                CDC_ThrowMsg(d, addNoMemory, sourceFile, 657, 1, 1);
                ret = 5;
            } else {
                StarRec_PAL_strcpy(e->name, name);
                e->hash = sHash_Name(name);
                e->regs = *regs;
                e->comps = NULL;
                e->calls = NULL;
                e->ctrls = NULL;
                e->notifs = NULL;
                e->events = NULL;
                e->items = NULL;
                e->next = d->services;
                d->services = e;
                *regs = NULL;
            }
        }
        if (ret != 0) {
            if (e != NULL) {
                if (e->name != NULL) {
                    internStarRec_PAL_free(e->name);
                    e->name = NULL;
                }
                internStarRec_PAL_free(e);
            }
        }
    }
    return ret;
}

static __inline__ __attribute__((always_inline)) int sCDispatcher_InitServiceComps(CDispatcher *d, CDChannelSvc *svc,
                                                                                   void *config)
{
    SvcDesc *desc = NULL;
    char *text = NULL;
    int len = 0;
    int listed = 0;
    int index;
    int rc;

    if (d == NULL || svc == NULL || config == NULL) {
        return 2;
    }
    rc = ConfigMgr_GetValueStringElem(config, svc->name, compNameListKey, 0, &text, &len);
    switch (rc) {
    case 0:
        listed = 1;
        break;
    case 9:
        break;
    default:
        CDChannel_SendError2Router(d->chan, getCompNameFailed);
        return 4;
    }
    desc = svc->comps;
    while (desc != NULL && desc->name != NULL) {
        if (listed) {
            index = 0;
            do {
                rc = ConfigMgr_GetValueStringElem(config, svc->name, compNameListKey, index, &text, &len);
                switch (rc) {
                case 0:
                    if (len == StarRec_PAL_strlen(desc->name) && StarRec_PAL_strncmp(desc->name, text, len) == 0) {
                        if (sCDispatcher_CreateSvcComp(d, config, svc->name, desc) != 0) {
                            CDChannel_SendError2Router(d->chan, createCompFailed);
                            return 4;
                        }
                        rc = 9;
                        d->inst = 0;
                    }
                    break;
                case 9:
                    break;
                default:
                    CDChannel_SendError2Router(d->chan, getCompNameFailed);
                    return 4;
                }
                index++;
            } while (rc != 9);
        } else {
            if (sCDispatcher_CreateSvcComp(d, config, svc->name, desc) != 0) {
                CDChannel_SendError2Router(d->chan, createCompFailed);
                return 4;
            }
            d->inst = 0;
        }
        desc++;
    }
    return 0;
}

int sCDispatcher_InitService(CDispatcher *d, CDChannelSvc *svc, void *config)
{
    int ret = 0;
    char **ds = NULL;
    GCFMsg *regs = NULL;

    if (d == NULL || svc == NULL || config == NULL) {
        return 2;
    }
    ret = sCDispatcher_SendCtrlRegs(d, config, svc, &regs);
    if (ret != 0) {
        CDChannel_SendError2Router(d->chan, sendRegsFailed);
        return ret;
    }
    if (sCDispatcher_AddSvc(d, svc->name, &regs) != 0) {
        CDChannel_SendError2Router(d->chan, addSvcFailed);
        GCFParse_FreeGCFStruct(d->parser, regs);
        return 4;
    }
    if (sCDispatcher_InitServiceComps(d, svc, config) != 0) {
        CDChannel_SendError2Router(d->chan, initCompsFailed);
        return 4;
    }
    if (dynstring_init(&ds) != 0) {
        CDChannel_SendError2Router(d->chan, regfInitFailed);
        return 4;
    }
    if (dynstring_append(ds, regfPrefix) != 0) {
        CDChannel_SendError2Router(d->chan, regfAppendFailed);
        dynstring_deInit(&ds);
        return 4;
    }
    if (dynstring_append(ds, svc->name) != 0) {
        CDChannel_SendError2Router(d->chan, regfAppendFailed);
        dynstring_deInit(&ds);
        return 4;
    }
    if (dynstring_append(ds, regfEnd) != 0) {
        CDChannel_SendError2Router(d->chan, regfAppendFailed);
        dynstring_deInit(&ds);
        return 4;
    }
    if (CDChannel_SendMsg2Router(d->chan, *ds) != 0) {
        CDChannel_SendError2Router(d->chan, regfSendFailed);
        dynstring_deInit(&ds);
        return 4;
    }
    if (dynstring_deInit(&ds) != 0) {
        CDChannel_SendError2Router(d->chan, regfDeInitFailed);
        return 4;
    }
    return 0;
}
