#include "cdchannel.h"

typedef struct GCFChannelData {
    int a0;
    void *channel;
    CDRouterIf *router;
} GCFChannelData;

typedef struct GCFFV {
    struct GCFFV *next;
    char *name;
    int a8;
    int a12;
    unsigned int type;
    struct GCFFV *value;
} GCFFV;

typedef struct GCFMsg {
    int a0;
    int type;
    int a8;
    int a12;
    int a16;
    char *service;
    GCFFV *params;
} GCFMsg;

extern const char gcfToolsFile[] __attribute__((visibility("hidden")));

int StarRec_PAL_strcmp(const char *a, const char *b);
void CDM_ThrowMsg(void *m, const char *text, const char *file, int line, int type, int ret);
int sGCFChannel_SendMsg2Router(GCFChannelData *cd, const char *msg) __asm__("FUN_0000c9fc");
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
int GCFChannel_SendCtrlRegs(GCFChannelData *cd, void *parser, void *config, const char *name, const char *def,
                            GCFMsg **regs);

int GCFChannel_SendCtrlRegs(GCFChannelData *cd, void *parser, void *config, const char *name, const char *def,
                            GCFMsg **regs)
{
    int ret = 0;
    GCFMsg *msg = NULL;
    GCFFV *fv = NULL;
    GCFFV *old = NULL;
    char *value = NULL;
    char *text = NULL;
    char *out = NULL;
    char **ds = NULL;
    GCFMsg *call = NULL;
    int skip = 0;
    int len = 0;
    int number = 0;
    int rc;

    if (cd == NULL) {
        CDM_ThrowMsg(NULL, "GCFChannel_SendCtrlRegs(): invalid parameter \"pChannelData\".", gcfToolsFile, 329, 1, 1);
        ret = 2;
    } else if (cd->channel == NULL) {
        CDM_ThrowMsg(NULL, "GCFChannel_SendCtrlRegs(): invalid parameter \"pChannelData->pChannel\".", gcfToolsFile, 335, 1, 1);
        ret = 2;
    } else if (cd->router == NULL) {
        CDM_ThrowMsg(NULL, "GCFChannel_SendCtrlRegs(): invalid parameter \"pChannelData->pRouter\".", gcfToolsFile, 341, 1, 1);
        ret = 2;
    } else if (parser == NULL) {
        CDM_ThrowMsg(cd, "GCFChannel_SendCtrlRegs(): invalid parameter \"pParser\".", gcfToolsFile, 347, 1, 1);
        ret = 2;
    } else if (config == NULL) {
        CDM_ThrowMsg(cd, "GCFChannel_SendCtrlRegs(): invalid parameter \"pConfigMgr\".", gcfToolsFile, 353, 1, 1);
        ret = 2;
    } else if (name == NULL) {
        CDM_ThrowMsg(cd, "GCFChannel_SendCtrlRegs(): invalid parameter \"pServiceName\".", gcfToolsFile, 359, 1, 1);
        ret = 2;
    } else if (*name == 0) {
        CDM_ThrowMsg(cd, "GCFChannel_SendCtrlRegs(): invalid parameter \"(*pServiceName)\".", gcfToolsFile, 365, 1, 1);
        ret = 2;
    } else if (def == NULL) {
        CDM_ThrowMsg(cd, "GCFChannel_SendCtrlRegs(): invalid parameter \"pDefRegsMsg\".", gcfToolsFile, 371, 1, 1);
        ret = 2;
    } else if (*def == 0) {
        CDM_ThrowMsg(cd, "GCFChannel_SendCtrlRegs(): invalid parameter \"(*pDefRegsMsg)\".", gcfToolsFile, 377, 1, 1);
        ret = 2;
    } else if (ConfigMgr_GetValueStringDef(config, name, "SvcCtrlRegs", def, &text, &len) != 0) {
        CDM_ThrowMsg(cd, "GCFChannel_SendCtrlRegs(): ConfigMgr_GetValueStringDef() failed.", gcfToolsFile, 391, 1, 1);
        ret = 4;
    } else {
        if (GCFParse_Parse(parser, text, &msg) != 0) {
            CDM_ThrowMsg(cd, "GCFChannel_SendCtrlRegs(): GCFParse_Parse() failed.", gcfToolsFile, 403, 1, 1);
            ret = 4;
        } else if (msg->type != 1) {
            CDM_ThrowMsg(cd, "GCFChannel_SendCtrlRegs(): pretended CTRL REGS message is not from message type CTRL REGS.", gcfToolsFile, 410, 1, 1);
            ret = 4;
        } else if (StarRec_PAL_strcmp(msg->service, name) != 0) {
            CDM_ThrowMsg(cd, "GCFChannel_SendCtrlRegs(): service name of configured CTRL REGS message does not match to the default CTRL REGS message.", gcfToolsFile, 418, 1, 1);
            ret = 4;
        } else if (GCFStruct_GetNextFV4Name(msg->params, "CONFIG", &fv) != 0) {
            CDM_ThrowMsg(cd, "GCFChannel_SendCtrlRegs(): GCFStruct_GetNextFV4Name() failed.", gcfToolsFile, 428, 1, 1);
            ret = 4;
        } else if (fv->type != 5) {
            CDM_ThrowMsg(cd, "GCFChannel_SendCtrlRegs(): CTRL REGS parameter \"CONFIG\" has an invalid value type.", gcfToolsFile, 435, 1, 1);
            ret = 4;
        } else if (dynstring_init(&ds) != 0) {
            CDM_ThrowMsg(cd, "GCFChannel_SendCtrlRegs(): dynstring_init() failed.", gcfToolsFile, 442, 1, 1);
            ret = 4;
        } else {
            for (fv = fv->value; fv != NULL && ret == 0; fv = fv->next) {
                switch (ConfigMgr_GetValueString(config, name, fv->name, &value, &len)) {
                case 0:
                    switch (fv->type) {
                    case 2:
                        if (*value == '\'') {
                            if (value[len - 1] != '\'') {
                                CDM_ThrowMsg(cd, "GCFChannel_SendCtrlRegs(): configured string parameter is not closed by a \"'\" character.", gcfToolsFile, 475, 1, 1);
                                ret = 4;
                            } else {
                                len -= 2;
                                skip = 1;
                            }
                        }
                        if (ret == 0) {
                            if (dynstring_nappend(ds, value + skip, len) != 0) {
                                CDM_ThrowMsg(cd, "GCFChannel_SendCtrlRegs(): dynstring_nappend() failed.", gcfToolsFile, 491, 1, 1);
                                ret = 4;
                            } else if (GCFStruct_setFVValueString(fv, *ds) != 0) {
                                CDM_ThrowMsg(cd, "GCFChannel_SendCtrlRegs(): GCFStruct_setFVValueString() failed.", gcfToolsFile, 498, 1, 1);
                                ret = 4;
                            } else {
                                skip = 0;
                                if (dynstring_reset(ds) != 0) {
                                    CDM_ThrowMsg(cd, "GCFChannel_SendCtrlRegs(): dynstring_reset() failed.", gcfToolsFile, 510, 1, 1);
                                    ret = 4;
                                }
                            }
                        }
                        break;
                    case 1:
                        if (GCFStruct_setFVValueIdentifier(fv, value) != 0) {
                            CDM_ThrowMsg(cd, "GCFChannel_SendCtrlRegs(): GCFStruct_setFVValueIdentifier() failed.", gcfToolsFile, 523, 1, 1);
                            ret = 4;
                        }
                        break;
                    case 3:
                    case 4:
                        if (strtoi(value, len, &number) != 1) {
                            CDM_ThrowMsg(cd, "GCFChannel_SendCtrlRegs(): strtoi() failed.", gcfToolsFile, 535, 1, 1);
                            ret = 4;
                        } else {
                            if (GCFStruct_SetFV_Value(fv, fv->type, number) != 0) {
                                CDM_ThrowMsg(cd, "GCFChannel_SendCtrlRegs(): GCFStruct_SetFV_Value() failed.", gcfToolsFile, 544, 1, 1);
                                ret = 4;
                            }
                            number = 0;
                        }
                        break;
                    case 5:
                    case 6:
                        if (dynstring_append(ds, "CALL A:99 B %s=%s ;", fv->name, value) != 0) {
                            CDM_ThrowMsg(cd, "GCFChannel_SendCtrlRegs(): dynstring_append() failed.", gcfToolsFile, 563, 1, 1);
                            ret = 4;
                        } else if (GCFParse_Parse(parser, *ds, &call) != 0) {
                            CDM_ThrowMsg(cd, "GCFChannel_SendCtrlRegs(): GCFParse_Parse() failed.", gcfToolsFile, 570, 1, 1);
                            ret = 4;
                        } else if (dynstring_reset(ds) != 0) {
                            CDM_ThrowMsg(cd, "GCFChannel_SendCtrlRegs(): dynstring_reset() failed.", gcfToolsFile, 577, 1, 1);
                            ret = 4;
                        } else if (fv->type != call->params->type) {
                            CDM_ThrowMsg(cd, "GCFChannel_SendCtrlRegs(): base type of configured parameter value does not match to base type of corresponding parameter of the default CTRL REGS message.", gcfToolsFile, 584, 1, 1);
                            ret = 4;
                        } else {
                            old = fv->value;
                            fv->value = call->params->value;
                            call->params->value = NULL;
                            if (GCFParse_FreeGCFStruct(parser, call) != 0) {
                                CDM_ThrowMsg(cd, "GCFChannel_SendCtrlRegs(): GCFParse_FreeGCFStruct() failed.", gcfToolsFile, 602, 1, 1);
                                ret = 4;
                            } else {
                                call = NULL;
                                if (old != NULL) {
                                    if (GCFStruct_FreeFV(old) != 0) {
                                        CDM_ThrowMsg(cd, "GCFChannel_SendCtrlRegs(): GCFStruct_FreeFV() failed.", gcfToolsFile, 616, 1, 1);
                                        ret = 4;
                                    }
                                }
                            }
                        }
                        break;
                    default:
                        CDM_ThrowMsg(cd, "GCFChannel_SendCtrlRegs(): invalid parameter type within pretended CTRL REGS message.", gcfToolsFile, 627, 1, 1);
                        ret = 4;
                        break;
                    }
                    break;
                case 9:
                    break;
                default:
                    CDM_ThrowMsg(cd, "GCFChannel_SendCtrlRegs(): ConfigMgr_GetValueString() failed.", gcfToolsFile, 641, 1, 1);
                    ret = 4;
                    break;
                }
                value = NULL;
                len = 0;
            }
            if (ret == 0) {
                if (GCFCreator_Create(msg, &out) != 0) {
                    CDM_ThrowMsg(cd, "GCFChannel_SendCtrlRegs(): GCFCreator_Create() failed.", gcfToolsFile, 662, 1, 1);
                    ret = 4;
                } else if ((ret = sGCFChannel_SendMsg2Router(cd, out)) != 0) {
                    CDM_ThrowMsg(cd, "GCFChannel_SendCtrlRegs(): sGCFChannel_SendMsg2Router() failed.", gcfToolsFile, 673, 1, 1);
                } else if (GCFCreator_FreeGCFMsg(out) != 0) {
                    CDM_ThrowMsg(cd, "GCFChannel_SendCtrlRegs(): GCFCreator_FreeGCFMsg() failed.", gcfToolsFile, 681, 1, 1);
                    ret = 4;
                } else {
                    out = NULL;
                    if (regs != NULL) {
                        if (*regs != NULL) {
                            CDM_ThrowMsg(cd, "GCFChannel_SendCtrlRegs(): invalid parameter \"(*ppRegsGCFStruct)\".", gcfToolsFile, 697, 1, 1);
                            ret = 2;
                        } else {
                            *regs = msg;
                        }
                    }
                }
            }
        }
        if (ds != NULL) {
            if (dynstring_deInit(&ds) != 0) {
                CDM_ThrowMsg(cd, "GCFChannel_SendCtrlRegs(): dynstring_deInit() failed.", gcfToolsFile, 719, 1, 1);
                ret = 4;
            }
        }
        if (ret != 0) {
            if (out != NULL)
                GCFCreator_FreeGCFMsg(out);
            if (old != NULL)
                GCFStruct_FreeFV(old);
            if (call != NULL)
                GCFParse_FreeGCFStruct(parser, call);
            if (*regs != NULL) {
                GCFParse_FreeGCFStruct(parser, *regs);
                *regs = NULL;
            }
        }
    }
    return ret;
}
