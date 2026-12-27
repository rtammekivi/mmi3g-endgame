/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfNode {
    struct GcfNode *next;
    char pad04[0x10 - 0x04];
    int type;
    union {
        struct GcfNode *list;
        int value;
    } u;
};

struct GcfMsg {
    int type;
    int pad4;
    int id;
    char **src;
    void *dst;
    int pad14;
    struct GcfNode *fields;
};

struct PhoneEvent {
    char pad00[0x14];
    void *value;
    char pad18[0x90 - 0x18];
};

struct GPhoneOpenParam {
    void *handle;
    int numIf;
    int ifHandle[4];
    int numModem;
    int modemHandle[4];
    int (*write)();
    int (*read)();
};

struct GPhoneCtx {
    int hfpVersion;
    int features;
};

enum sPhoneAudioIf {
    AUDIO_IF_HFP = 0,
    AUDIO_IF_NAD = 1,
    AUDIO_IF_PEIKER = 3
};

struct sPhoneChan {
    int handle;
    char pad04[0x14 - 0x04];
    int pending;
};

struct sPhone {
    void *owner;
    char pad04[0x0c - 0x04];
    void *dev;
    char pad10[0x18 - 0x10];
    char *writeCallName;
    char *readCallName;
    struct sPhoneChan chan[8];
    int notOpen;
    char pade4[0xc70 - 0xe4];
    void *callMgr;
    char padc74[0xc88 - 0xc74];
    enum sPhoneAudioIf audioIf;
    char padc8c[0xed8 - 0xc8c];
    char peikerSeq;
    char paded9[0xeec - 0xed9];
    char *addr;
    char padef0[0xf40 - 0xef0];
    char *evDest;
    char *device;
    int deviceLen;
    char padf4c[0xf90 - 0xf4c];
    void *eventMgr;
    char padf94[0xf9c - 0xf94];
    int hfpVersion;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int GCFStruct_GetString(void *gcf, const char *key, char **value) __asm__("FUN_08048268");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int GCFStruct_GetNextFV4Name(struct GcfNode *fields, const char *name, struct GcfNode **node) __asm__("FUN_08047660");
int GCFStruct_CountListElements(struct GcfNode *node, int *count) __asm__("FUN_080492d0");
int GCFStruct_Init(struct GcfMsg **gcf) __asm__("FUN_08046fd0");
int GCFStruct_AddGCFAddr(void *field, const char *addr) __asm__("FUN_08048e00");
int GCFStruct_InitListFV(void **list, const char *name) __asm__("FUN_08048738");
int GCFStruct_AppendFV(void *gcf, void *list) __asm__("FUN_080471ac");
int StringList_Append(void *list, const char *s) __asm__("FUN_08046a3c");
int SysCallMgr_GetNextCallId(void *mgr, int *id) __asm__("FUN_08046fb4");
int EventMgr_RegisterEvent(void *mgr, const char *ev, const char *dest) __asm__("FUN_080476ec");
int EventMgr_Send(void *mgr, const char *name, void *data, void *composeFunc) __asm__("FUN_080483b8");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
char *StarRec_PAL_strchr(const char *s, int c) __asm__("FUN_080482bc");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GPhone_Open(void *g, struct GPhoneOpenParam *p, struct GPhoneCtx *ctx) __asm__("FUN_0815904c");
int sPhone_AppendEvPowerState(void *gcf, struct PhoneEvent *ev) __asm__("FUN_08137690");
int sPhone_PeikerReadFunc() __asm__("FUN_08133710");
int sPhone_PeikerWriteFunc() __asm__("FUN_081334e4");
int sPhone_ReadFunc() __asm__("FUN_081212d4");
int sPhone_WriteFunc() __asm__("FUN_081313f0");
int sPhone_SetAudioMode(struct sPhone *p, const char *mode) __asm__("FUN_081291c4");
int sPhone_SendReadCall(struct sPhone *p) __asm__("FUN_08121b00");
int sPhone_SendGCFResp(void *p, void *gcf, const char *ident, const char *value) __asm__("FUN_081211c8");

extern const char *const nad_events[] __asm__("d_083b16a0");
extern const char res_ok[] __asm__("s_08318f6c");
extern const char res_param[] __asm__("s_08319054");
extern const char res_notAllowed[] __asm__("s_083190e0");
extern const char id_result[] __asm__("s_08318674");
extern const char key_writeCallName[] __asm__("s_08321b1c");
extern const char key_readCallName[] __asm__("s_08321b70");
extern const char key_phoneType[] __asm__("s_08321bc4");
extern const char key_hfpVersion[] __asm__("s_08321c14");
extern const char key_remoteFeatures[] __asm__("s_08321c64");
extern const char key_atcHandles[] __asm__("s_08321cbc");
extern const char key_modemHandles[] __asm__("s_08321db4");
extern const char ev_driverError[] __asm__("s_08321970");
extern const char ev_lineState[] __asm__("s_08321988");
extern const char ev_nadPower[] __asm__("s_0832199c");
extern const char ev_simap[] __asm__("s_083219b0");
extern const char dest_sim[] __asm__("s_083219c0");
extern const char ev_simState[] __asm__("s_083176dc");
extern const char ev_powerState[] __asm__("s_083176c8");
extern const char type_nad[] __asm__("s_08321ed8");
extern const char type_peiker[] __asm__("s_0832226c");
extern const char audio_on[] __asm__("s_08321788");
extern const char addr_registerEvents[] __asm__("s_08321f20");
extern const char id_eventList[] __asm__("s_08321fb8");
extern const char addr_getPhonePower[] __asm__("s_08322168");
extern const char msg_opInvalid[] __asm__("s_08321a88");
extern const char msg_opType[] __asm__("s_08321ab0");
extern const char msg_opRespHeader[] __asm__("s_08321ae0");
extern const char msg_opWriteCallName[] __asm__("s_08321b2c");
extern const char msg_opReadCallName[] __asm__("s_08321b80");
extern const char msg_opPhoneType[] __asm__("s_08321bd0");
extern const char msg_opHfpVersion[] __asm__("s_08321c20");
extern const char msg_opRemoteFeatures[] __asm__("s_08321c74");
extern const char msg_opAtcHandles[] __asm__("s_08321cc8");
extern const char msg_opParamType[] __asm__("s_08321d10");
extern const char msg_opCount[] __asm__("s_08321d44");
extern const char msg_opElemType[] __asm__("s_08321d84");
extern const char msg_opModemHandles[] __asm__("s_08321dc4");
extern const char msg_opAlreadyOpen[] __asm__("s_08321e0c");
extern const char msg_opCalloc[] __asm__("s_08321e38");
extern const char msg_opStrcpy[] __asm__("s_08321e6c");
extern const char msg_opRegister[] __asm__("s_08321ea0");
extern const char msg_reInit[] __asm__("s_08321ee8");
extern const char msg_reAddr[] __asm__("s_08321f3c");
extern const char msg_reCallId[] __asm__("s_08321f78");
extern const char msg_reInitList[] __asm__("s_08321fc4");
extern const char msg_reAppendFV[] __asm__("s_08322000");
extern const char msg_reAppendString[] __asm__("s_0832203c");
extern const char msg_reSend[] __asm__("s_08322080");
extern const char msg_opNADEvents[] __asm__("s_083220cc");
extern const char msg_opEventSend[] __asm__("s_08322108");
extern const char msg_npInit[] __asm__("s_08322138");
extern const char msg_npAddr[] __asm__("s_08322180");
extern const char msg_npCallId[] __asm__("s_083221b8");
extern const char msg_npSend[] __asm__("s_083221f4");
extern const char msg_opNADPower[] __asm__("s_08322238");
extern const char msg_opAudioMode[] __asm__("s_08322280");
extern const char msg_opOpen[] __asm__("s_083222b8");
extern const char msg_opResp[] __asm__("s_083222e8");
extern const char msg_opNoHandles[] __asm__("s_0832231c");

static __inline__ int sPhone_RegisterNADEvents(void *handle)
{
    int err = 0;
    void *list = 0;
    struct GcfMsg *gcf = 0;
    const char *const *name;

    if (handle == 0)
        err = 1;
    else {
        struct sPhone *p = handle;

        if (GCFStruct_Init(&gcf) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_reInit);
            err = 1;
        } else if (GCFStruct_AddGCFAddr(&gcf->dst, addr_registerEvents) != 0 || GCFStruct_AddGCFAddr(&gcf->src, p->addr) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_reAddr);
            err = 1;
        } else if (SysCallMgr_GetNextCallId(p->callMgr, &gcf->id) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_reCallId);
            err = 1;
        } else if (GCFStruct_InitListFV(&list, id_eventList) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_reInitList);
            err = 1;
        } else if (GCFStruct_AppendFV(gcf, list) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_reAppendFV);
            err = 1;
        } else {
            gcf->type = 1;
            for (name = nad_events; *name != 0 && err == 0; name++) {
                if (StringList_Append(list, *name) != 0) {
                    err = 1;
                    CDispatcher_SendError2Router(p->owner, msg_reAppendString);
                }
            }
            if (err == 0) {
                if (CDispatcher_SendGCFStruct2Router(p->owner, gcf) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_reSend);
                    err = 1;
                }
            }
        }
        if (err != 0) {
            if (gcf != 0) {
                internStarRec_PAL_free(gcf);
                gcf = 0;
            }
        }
    }
    return err;
}

static __inline__ int sPhone_GetNADPower(struct sPhone *p)
{
    int err = 0;
    struct GcfMsg *gcf = 0;

    if (p == 0)
        err = 1;
    else {
        if (GCFStruct_Init(&gcf) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_npInit);
            err = 1;
        } else if (GCFStruct_AddGCFAddr(&gcf->dst, addr_getPhonePower) != 0 || GCFStruct_AddGCFAddr(&gcf->src, p->addr) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_npAddr);
            err = 1;
        } else if (SysCallMgr_GetNextCallId(p->callMgr, &gcf->id) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_npCallId);
            err = 1;
        } else {
            gcf->type = 1;
            if (CDispatcher_SendGCFStruct2Router(p->owner, gcf) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_npSend);
                err = 1;
            }
        }
        if (err != 0) {
            if (gcf != 0) {
                internStarRec_PAL_free(gcf);
                gcf = 0;
            }
        }
    }
    return err;
}

int sPhone_OpenCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_081294f4");

int sPhone_OpenCallback(void *handle, struct GcfMsg *msg)
{
    int err;
    const char *result;
    int ifHandle[4];
    int modemHandle[4];
    struct GPhoneOpenParam open;
    struct PhoneEvent ev;
    void *resp;
    char *writeName;
    char *readName;
    const char *phoneType;
    int *hfpVersion;
    int *features;
    struct GcfNode *fv;
    int count;
    struct GPhoneCtx ctx;
    struct GcfNode *item;
    struct sPhone *p;
    char *dest;
    char *s;
    int idx;
    int numIf;
    int numModem;
    int i;
    int r;
    int sent;

    err = 0;
    writeName = 0;
    readName = 0;
    result = res_ok;
    phoneType = 0;
    fv = 0;
    resp = 0;
    count = 0;
    hfpVersion = 0;
    features = 0;

    if (handle == 0)
        err = 1;
    else {
        p = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(p->owner, msg_opInvalid);
            err = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(p->owner, msg_opType);
            err = 1;
        } else if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_opRespHeader);
            err = 1;
        } else if (GCFStruct_GetString(msg, key_writeCallName, &writeName) != 0)
            CDispatcher_SendError2Router(p->owner, msg_opWriteCallName);
        else if (GCFStruct_GetString(msg, key_readCallName, &readName) != 0)
            CDispatcher_SendError2Router(p->owner, msg_opReadCallName);
        else if (GCFStruct_GetIdentifier(msg, key_phoneType, &phoneType) != 0)
            CDispatcher_SendError2Router(p->owner, msg_opPhoneType);
        else if (GCFStruct_GetInteger(msg, key_hfpVersion, &hfpVersion) != 0)
            CDispatcher_SendError2Router(p->owner, msg_opHfpVersion);
        else if (GCFStruct_GetInteger(msg, key_remoteFeatures, &features) != 0)
            CDispatcher_SendError2Router(p->owner, msg_opRemoteFeatures);
        else if (GCFStruct_GetNextFV4Name(msg->fields, key_atcHandles, &fv) != 0)
            CDispatcher_SendError2Router(p->owner, msg_opAtcHandles);
        else if (fv == 0 || fv->type != 5)
            CDispatcher_SendError2Router(p->owner, msg_opParamType);
        else if (GCFStruct_CountListElements(fv, &count) != 0)
            CDispatcher_SendError2Router(p->owner, msg_opCount);
        else if (count > 0) {
            idx = 0;
            numIf = 0;
            numModem = 0;
            item = fv->u.list;
            for (i = 0; i < 4; i++) {
                ifHandle[i] = -1;
                modemHandle[i] = -1;
            }
            while (item != 0 && numIf <= 3) {
                if (item->type != 3) {
                    idx = 0;
                    CDispatcher_SendError2Router(p->owner, msg_opElemType);
                    result = res_param;
                } else {
                    p->chan[idx].handle = item->u.value;
                    ifHandle[numIf] = idx;
                    idx++;
                    numIf++;
                }
                item = item->next;
            }
            item = 0;
            fv = 0;
            if (GCFStruct_GetNextFV4Name(msg->fields, key_modemHandles, &fv) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_opModemHandles);
                result = res_param;
            } else if (fv == 0 || fv->type != 5) {
                CDispatcher_SendError2Router(p->owner, msg_opParamType);
                result = res_param;
            } else if (GCFStruct_CountListElements(fv, &count) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_opCount);
                result = res_param;
            } else if (count > 0) {
                item = fv->u.list;
                while (item != 0 && numModem <= 3) {
                    if (item->type != 3) {
                        idx = 0;
                        CDispatcher_SendError2Router(p->owner, msg_opElemType);
                        result = res_param;
                    } else {
                        p->chan[idx].handle = item->u.value;
                        modemHandle[numModem] = idx;
                        idx++;
                        numModem++;
                    }
                    item = item->next;
                }
            }
            if (StarRec_PAL_strcmp(result, res_ok) == 0) {
                if (p->notOpen != 2) {
                    CDispatcher_SendError2Router(p->owner, msg_opAlreadyOpen);
                    result = res_notAllowed;
                } else if ((p->writeCallName = internStarRec_PAL_calloc(StarRec_PAL_strlen(writeName) + 1, 1)) == 0) {
                    CDispatcher_SendError2Router(p->owner, msg_opCalloc);
                    err = 1;
                } else if ((p->readCallName = internStarRec_PAL_calloc(StarRec_PAL_strlen(readName) + 1, 1)) == 0) {
                    CDispatcher_SendError2Router(p->owner, msg_opCalloc);
                    err = 1;
                } else if (StarRec_PAL_strcpy(p->writeCallName, writeName) == 0) {
                    CDispatcher_SendError2Router(p->owner, msg_opStrcpy);
                    err = 1;
                } else if (StarRec_PAL_strcpy(p->readCallName, readName) == 0) {
                    CDispatcher_SendError2Router(p->owner, msg_opStrcpy);
                    err = 1;
                } else {
                    dest = *msg->src;
                    if (EventMgr_RegisterEvent(p->eventMgr, ev_driverError, dest) != 0) {
                        CDispatcher_SendError2Router(p->owner, msg_opRegister);
                        err = 1;
                    } else if (EventMgr_RegisterEvent(p->eventMgr, ev_lineState, dest) != 0) {
                        CDispatcher_SendError2Router(p->owner, msg_opRegister);
                        err = 1;
                    } else if (EventMgr_RegisterEvent(p->eventMgr, ev_nadPower, dest) != 0) {
                        CDispatcher_SendError2Router(p->owner, msg_opRegister);
                        err = 1;
                    } else if (EventMgr_RegisterEvent(p->eventMgr, ev_simap, dest_sim) != 0) {
                        CDispatcher_SendError2Router(p->owner, msg_opRegister);
                        err = 1;
                    } else if ((p->evDest = internStarRec_PAL_calloc(StarRec_PAL_strlen(dest) + 1, 1)) == 0) {
                        CDispatcher_SendError2Router(p->owner, msg_opCalloc);
                        err = 1;
                    } else if (StarRec_PAL_strcpy(p->evDest, dest) == 0) {
                        CDispatcher_SendError2Router(p->owner, msg_opStrcpy);
                        err = 1;
                    } else {
                        if (StarRec_PAL_strcmp(phoneType, type_nad) == 0) {
                            if (EventMgr_RegisterEvent(p->eventMgr, ev_simState, dest) != 0) {
                                CDispatcher_SendError2Router(p->owner, msg_opRegister);
                                err = 1;
                            } else if (sPhone_RegisterNADEvents(p) != 0) {
                                CDispatcher_SendError2Router(p->owner, msg_opNADEvents);
                                err = 1;
                            } else {
                                ev.value = 0;
                                sent = EventMgr_Send(p->eventMgr, ev_powerState, &ev, sPhone_AppendEvPowerState);
                                if (sent != 0 && sent != 3) {
                                    CDispatcher_SendError2Router(p->owner, msg_opEventSend);
                                    err = 1;
                                } else if (sPhone_GetNADPower(p) != 0) {
                                    CDispatcher_SendError2Router(p->owner, msg_opNADPower);
                                    err = 1;
                                }
                            }
                        }
                        s = StarRec_PAL_strchr(readName, '_');
                        if (s != 0) {
                            p->deviceLen = s - readName;
                            if ((p->device = internStarRec_PAL_calloc(p->deviceLen + 1, 1)) == 0) {
                                CDispatcher_SendError2Router(p->owner, msg_opCalloc);
                                err = 1;
                            } else if (StarRec_PAL_strncpy(p->device, readName, p->deviceLen) == 0) {
                                CDispatcher_SendError2Router(p->owner, msg_opStrcpy);
                                err = 1;
                            }
                        }
                    }
                    for (i = 0; i < 4; i++) {
                        open.ifHandle[i] = ifHandle[i];
                        open.modemHandle[i] = modemHandle[i];
                    }
                    if (StarRec_PAL_strcmp(phoneType, type_peiker) == 0) {
                        open.read = sPhone_PeikerReadFunc;
                        open.write = sPhone_PeikerWriteFunc;
                        open.handle = p;
                        open.numIf = 1;
                        open.numModem = 1;
                        p->audioIf = AUDIO_IF_PEIKER;
                    } else if (StarRec_PAL_strcmp(phoneType, type_nad) == 0) {
                        open.read = sPhone_ReadFunc;
                        open.write = sPhone_WriteFunc;
                        open.handle = p;
                        open.numIf = numIf;
                        open.numModem = numModem;
                        p->audioIf = AUDIO_IF_NAD;
                        if (sPhone_SetAudioMode(p, audio_on) != 0) {
                            CDispatcher_SendError2Router(p->owner, msg_opAudioMode);
                            err = 1;
                        }
                    } else {
                        open.read = sPhone_ReadFunc;
                        open.write = sPhone_WriteFunc;
                        open.handle = p;
                        open.numIf = idx;
                        open.numModem = numModem;
                        p->audioIf = AUDIO_IF_HFP;
                    }
                    p->hfpVersion = *hfpVersion;
                    ctx.hfpVersion = *hfpVersion;
                    ctx.features = *features;
                    r = GPhone_Open(p->dev, &open, &ctx);
                    if (r != 0) {
                        CDispatcher_SendError2Router(p->owner, msg_opOpen);
                        err = 1;
                    } else {
                        p->notOpen = 0;
                        if (StarRec_PAL_strcmp(phoneType, type_peiker) == 0) {
                            p->peikerSeq = -1;
                            if (sPhone_SendReadCall(p) != 0) {
                                CDispatcher_SendError2Router(p->owner, msg_opOpen);
                                err = 1;
                            }
                        }
                    }
                }
                if (err == 0) {
                    if (sPhone_SendGCFResp(p, resp, id_result, result) != 0) {
                        CDispatcher_SendError2Router(p->owner, msg_opResp);
                        GCFStruct_FreeGCFStruct(resp);
                        err = 1;
                    }
                } else {
                    if (p->writeCallName != 0) {
                        internStarRec_PAL_free(p->writeCallName);
                        p->writeCallName = 0;
                    }
                    if (p->readCallName != 0) {
                        internStarRec_PAL_free(p->readCallName);
                        p->readCallName = 0;
                    }
                    if (p->device != 0) {
                        internStarRec_PAL_free(p->device);
                        p->device = 0;
                    }
                    if (resp != 0)
                        GCFStruct_FreeGCFStruct(resp);
                }
            } else if (sPhone_SendGCFResp(p, resp, id_result, result) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_opResp);
                GCFStruct_FreeGCFStruct(resp);
                err = 1;
            }
        } else {
            CDispatcher_SendError2Router(p->owner, msg_opNoHandles);
            if (sPhone_SendGCFResp(p, resp, id_result, res_param) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_opResp);
                GCFStruct_FreeGCFStruct(resp);
                err = 1;
            }
        }
    }
    return err;
}
