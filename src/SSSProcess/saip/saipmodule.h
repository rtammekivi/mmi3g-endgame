#ifndef SAIPMODULE_H
#define SAIPMODULE_H

struct SaipEventLists;
struct SAIPConfData;

struct GCFStruct {
    int type;
    char f4[20];
    struct GCFListFV *values;
};

struct GCFListFV {
    struct GCFListFV *next;
    char f4[12];
    int type;
    struct GCFListFV *elem;
};

typedef struct {
    char *str;
} dynstring_t;

struct SaipAmxCtrl {
    int (*setModeSwitchCb)(struct SaipAmxCtrl *ctrl, void *fn, void *arg, int post, int remove);
    void *f4;
    int (*requestMsg)(struct SaipAmxCtrl *ctrl, int type, int a, int b, void **msg, int c);
    int (*releaseMsg)(struct SaipAmxCtrl *ctrl, void *msg);
    int (*sendMsg)(struct SaipAmxCtrl *ctrl, void *msg, int prio);
    void *f20;
    int (*setCallbackActivation)(struct SaipAmxCtrl *ctrl, int off);
    void *f28;
    int (*setInputSendCb)(struct SaipAmxCtrl *ctrl, int on, void *fn, void *arg);
};

struct SaipModule {
    const char *name;
    const char *amxName;
    const char **modes;
    void *trace;
};

struct SAIPConfData {
    void *configMgr;
    const char *instName;
    struct SaipModule *modeList;
    dynstring_t *section;
    dynstring_t *key;
    int devNo;
    int f24;
    unsigned int devType;
};

struct Saip {
    void *cdispatcher;
    char *idleMode;
    char *name;
    void *thread;
    void *threadSema;
    void *mutex;
    void *sseMutex;
    unsigned int state;
    int f32[3];
    void *pdb;
    int f48;
    int stop;
    int f56[2];
    dynstring_t *sseError;
    void *amxData;
    struct SaipAmxCtrl *amxCtrl;
    struct SaipAmxCtrl *amxRefCtrl;
    void *sema80;
    void *sema84;
    int f88[5];
    void *sse;
    void *sseResult;
    short **dataBufs;
    unsigned int dataCnt;
    short **refBufs;
    unsigned int refCnt;
    short **recvBufs;
    unsigned int recvCnt;
    int f140;
    int f144;
    int f148;
    int f152[2];
    void *devDataList;
    int f164[2];
    void *cc;
    void *dbgData;
    struct SaipEventLists *events;
    struct SAIPConfData *confData;
};

struct SaipDbgRequest {
    void *gcf;
    struct SaipDbgRequest *next;
};

struct SaipSseCb {
    int id;
    int type;
    struct SaipSseCb *next;
};

struct SAIPDbgData {
    void *cdispatcher;
    int instId;
    struct SaipDbgRequest *requests;
    struct SaipDbgRequest *lastRequest;
    int (*trace)(const char *module, unsigned int size, const char *key, int channel, const char *type, const char *name, const void *data);
    int *modes;
    int **channelModes;
    struct SaipSseCb *callbacks;
    void *parser;
    dynstring_t *name;
};

struct SAIPSrcData {
    void *cc;
    int f4;
    int f8;
    struct SAIPSrcData *next;
    int channelNo;
    int f20;
    int f24;
};

struct SaipEvent {
    char *destAddr;
    char *params[10];
    int cycleTime;
    unsigned int paramCnt;
    struct SaipEvent *next;
};

struct SaipEventLists {
    void *f0;
    void *f4;
    struct SaipEvent *lists[2];
};

int CDispatcher_SendInfo2Router(void *cdispatcher, const char *msg);
int CDispatcher_SendError2Router(void *cdispatcher, const char *msg);
int GCFStruct_GetString(struct GCFStruct *gcf, const char *name, const char **value);
int GCFStruct_GetIdentifier(struct GCFStruct *gcf, const char *name, const char **value);
int GCFParse_FreeGCFStruct(void *parser, void *gcf);
int dynstring_init(dynstring_t **ds);
int dynstring_append(dynstring_t *ds, const char *fmt, ...);
int dynstring_deInit(dynstring_t **ds);
int dynstring_reset(dynstring_t *ds);
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size);
void *internStarRec_PAL_malloc(unsigned int size);
void internStarRec_PAL_free(void *p);
void *StarRec_PAL_memset(void *d, int c, unsigned int n);
void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n);
int StarRec_PAL_strcmp(const char *a, const char *b);
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n);
unsigned int StarRec_PAL_strlen(const char *s);
int StarRec_CC_FinalErrorString(void *cc, const char **msg);
int StarRec_CC_Deinit(void *cc);
int StarRec_CC_InputData(void *cc, short *data, int *flag);
int sseDeInit(void **sse, void **result);
int sseGetErrorMessage(void *sse, char *msg);
int sseSetDataString(void *sse, const char *id, const char *data);
int sseDeRegisterCallback(void *sse, int id);
int sseRegisterCallback(void *sse, int id, int type, void *fn, void *arg);
int sseGetDataString(void *sse, const char *id, char *data, int *len);
int GCFStruct_InitListFV(struct GCFListFV **fv, const char *name);
int GCFStruct_AppendStringListFV(struct GCFListFV *fv, const char *str);
int GCFStruct_CreateRespHeader(struct GCFStruct *gcf, struct GCFStruct **resp);
int GCFStruct_AppendStringFV(struct GCFStruct *gcf, const char *name, const char *value);
int CDispatcher_SendGCFStruct2Router(void *cdispatcher, struct GCFStruct *gcf);
int CDispatcher_GetInstId(void *cdispatcher, int *instId);
int CDispatcher_AddCallMsgListener(void *cdispatcher, const char *svc, const char *name, const char *params, const char *resp, void *fn, void *arg);
int CDispatcher_AddCtrlMsgListener(void *cdispatcher, const char *svc, int type, void *fn, void *arg);
void sseGetVersion(int *count, int **numbers, const char **version, const char **comment);
int StarRec_PAL_SemaSignal(void *sema);
int StarRec_PAL_SemaDeInit(void **sema);
int StarRec_PAL_ThreadWait(void *thread, int *result);
int StarRec_PAL_ThreadDeInit(void **thread);
int StarRec_PAL_MutexDeInit(void **mutex);
int CDispatcher_GetSvcCompHandle(void *cdispatcher, const char *name, void **handle);
int StarRec_PAL_SemaInit(void **sema, int count);
int StarRec_PAL_MutexInit(void **mutex);
int StarRec_PAL_ThreadInit(void **thread, const char *name, int prio);
int StarRec_PAL_ThreadCreate(void *thread, void *(*fn)(void *arg), void *arg);
char *StarRec_PAL_strcat(char *d, const char *s);
int itostr(int value, char **str);
int StarRec_PAL_MutexWait(void *mutex);
int StarRec_PAL_MutexSignal(void *mutex);
unsigned int StarRec_PAL_SemaTryWait(void *sema);
int ConfigMgr_GetKeyElem(void *mgr, const char *section, int index, const char **key, int *len);
int ConfigMgr_GetValueIntegerElem(void *mgr, const char *section, const char *key, int elem, int *value);
int GCFStruct_AppendIdentFV(struct GCFStruct *gcf, const char *name, const char *value);
int GCFStruct_AppendListFV(struct GCFListFV *list, struct GCFListFV *fv);
int GCFStruct_AppendFV(struct GCFStruct *gcf, struct GCFListFV *fv);
int GCFStruct_FreeFV(struct GCFListFV *fv);
int GCFStruct_FreeGCFStruct(struct GCFStruct *gcf);
int GCFStruct_GetNextFV4Name(struct GCFListFV *fv, const char *name, struct GCFListFV **out);
int GCFStruct_GetInteger(struct GCFStruct *gcf, const char *name, const int **value);
int GCFStruct_CreateEvnt(const char *dest, const char *name, struct GCFStruct **gcf);
int GCFCreator_Create(struct GCFStruct *gcf, char **msg);
int GCFCreator_FreeGCFMsg(char *msg);
int GCFParse_Init(void **parser);
int GCFParse_DeInit(void **parser);
int GCFParse_Parse(void *parser, const char *msg, struct GCFStruct **gcf);
int strtoi(const char *s, int len, int *value);
int ConfigMgr_GetValueString(void *mgr, const char *section, const char *key, const char **value, int *len);
int ConfigMgr_GetValueIntegerElemDef(void *mgr, const char *section, const char *key, int elem, int min, int max, int def, int *value);

int SAIP_GetName(struct Saip *saip, const char **name) __asm__("FUN_08094234");
int SAIP_GetCDispatcherHandle(struct Saip *saip, void **cdispatcher) __asm__("FUN_08097f30");
int SAIP_WaitSAIPMutex(struct Saip *saip) __asm__("FUN_080942b8");
int SAIP_SignalSAIPMutex(struct Saip *saip) __asm__("FUN_080942ec");
int SAIP_AddEvent(struct Saip *saip, struct GCFStruct *gcf) __asm__("FUN_080989a4");
int SAIP_RemoveEvent(struct Saip *saip, struct GCFStruct *gcf) __asm__("FUN_080989f0");
int SAIP_ResetDbgModes(struct Saip *saip) __asm__("FUN_080985e4");
int SAIP_GetOperationMode(struct Saip *saip, unsigned int *mode) __asm__("FUN_08094644");
int SAIP_AddDbgRequest(struct Saip *saip, struct GCFStruct *gcf) __asm__("FUN_080982a8");
int SAIP_SendGCFStruct2Router(struct Saip *saip, struct GCFStruct *gcf) __asm__("FUN_08098ad0");
int SAIP_GetDevDataList(struct Saip *saip, void **list) __asm__("FUN_08094274");
int SAIP_SetFirstPcktFlag(struct Saip *saip, int flag) __asm__("FUN_0809429c");
int SAIP_DeInitMode(struct Saip *saip) __asm__("FUN_080982f8");
int SAIP_DeInitHandle(struct Saip **saip) __asm__("FUN_080948d8");
int SAIP_SetDebugMode(struct Saip *saip, struct GCFStruct *gcf, int *mode) __asm__("FUN_08097f58");
int SAIP_SendResponse(struct Saip *saip, int result, struct GCFStruct *gcf) __asm__("FUN_080933a4");
int SAIPDbgData_ModeListReset(void *dbg) __asm__("FUN_0809a16c");
int SAIPDbgData_ModeListGetNext(void *dbg, struct GCFStruct **gcf) __asm__("FUN_0809a35c");
int SAIPDbgData_Dump(struct SAIPDbgData *dbg, unsigned int module, unsigned int size, const void *data, const char *name, unsigned int channel) __asm__("FUN_0809a86c");
int SAIPConfData_GetModeType(struct SAIPConfData *conf, const char *mode, unsigned int *type) __asm__("FUN_080998f4");
int SaipEvent_DeInit(struct SaipEvent **event) __asm__("FUN_0809adc0");

int SAIP_PreSetModeCB(struct Saip *saip) __asm__("FUN_08093304");
int SAIP_SetSSEParamCB(struct Saip *saip, struct GCFStruct *gcf) __asm__("FUN_0809352c");
int SAIP_SetEventCB(void *data, struct GCFStruct *gcf) __asm__("FUN_08093638");
int SAIP_DeInit(struct Saip **saip) __asm__("FUN_08093e28");
int SAIP_FreeBuffers(short ***bufs, unsigned int cnt) __asm__("FUN_080943d4");
int SAIP_AllocBuffers(unsigned int cnt, unsigned short size, short ***out, int channels) __asm__("FUN_08094430");
int SAIP_DeInitCC(struct Saip *saip) __asm__("FUN_080944e8");
int SAIP_SetAmxChannels(struct Saip *saip, void *data, struct SaipAmxCtrl *ctrl, struct SaipAmxCtrl *refCtrl) __asm__("FUN_0809456c");
int SAIP_SendInfo(struct Saip *saip, const char *msg) __asm__("FUN_080945a4");
int SAIP_SendError(struct Saip *saip, const char *msg) __asm__("FUN_0809466c");
int SAIP_SendSSEError(struct Saip *saip) __asm__("FUN_0809470c");
int SAIP_SendEndMsgToAMX(struct Saip *saip) __asm__("FUN_08094788");
int SAIP_DeInitSSE(struct Saip *saip) __asm__("FUN_08094858");
int SAIP_TraceError(void *cdispatcher, int instId, const char *name, const char *msg) __asm__("FUN_08097d58");
int SAIP_TraceInfo(void *cdispatcher, int instId, const char *name, const char *msg) __asm__("FUN_08097e44");
int SAIP_GetModeType(struct Saip *saip, const char *mode, unsigned int *type) __asm__("FUN_08098158");
int SAIP_SetDebugModes(struct Saip *saip) __asm__("FUN_08098604");
int SAIP_SetSSEData(struct Saip *saip, const char *id, const char *data) __asm__("FUN_08098884");

int SAIPConfData_Reset(struct SAIPConfData *conf) __asm__("FUN_08098b0c");
int SAIPConfData_DeInit(struct SAIPConfData **conf) __asm__("FUN_08098b64");
int SAIPConfData_Init(struct SAIPConfData **out, void *configMgr, struct SaipModule *modeList, const char *instName) __asm__("FUN_08098bd8");
int SAIPConfData_GetSSEFrameSize(struct SAIPConfData *conf, int *value) __asm__("FUN_08098c74");
int SAIPConfData_GetSSESampleRate(struct SAIPConfData *conf, int *value) __asm__("FUN_08098ccc");
int SAIPConfData_GetSSEOperationMode(struct SAIPConfData *conf, int *value) __asm__("FUN_08098d28");
int SAIPConfData_GetListElem(int elem, const char **str, int *len) __asm__("FUN_08098dbc");
int SAIPConfData_GetSSEBSDFileCount(struct SAIPConfData *conf, int *count) __asm__("FUN_08098f60");
int SAIPConfData_GetSSEPostCfgFileCount(struct SAIPConfData *conf, int *count) __asm__("FUN_0809911c");
int SAIPConfData_GetSSEAdaptSwitch(struct SAIPConfData *conf, int *value) __asm__("FUN_080991b4");
int SAIPConfData_GetInpCount(struct SAIPConfData *conf, int *value) __asm__("FUN_08099204");
int SAIPConfData_GetRefCount(struct SAIPConfData *conf, int *value) __asm__("FUN_08099258");
int SAIPConfData_GetRecCount(struct SAIPConfData *conf, int *value) __asm__("FUN_080992ac");
int SAIPConfData_GetWindowing(struct SAIPConfData *conf, int *value) __asm__("FUN_08099300");
int SAIPConfData_GetMultiplexSSEData(struct SAIPConfData *conf, int *value) __asm__("FUN_08099354");
int SAIPConfData_GetSSEPassThrough(struct SAIPConfData *conf, int *value) __asm__("FUN_080993c4");
int SAIPConfData_GetDevParam(struct SAIPConfData *conf, int elem, const char **str, int *len) __asm__("FUN_08099530");
int SAIPConfData_SetDevice(struct SAIPConfData *conf, int devNo, unsigned int devType) __asm__("FUN_080995cc");
int SAIPConfData_GetOptDevParam(struct SAIPConfData *conf, int elem, const char **str, int *len) __asm__("FUN_08099674");
int SAIPConfData_GetChannelCtrlParam0(struct SAIPConfData *conf, int *value) __asm__("FUN_08099714");
int SAIPConfData_GetChannelCtrlParam1(struct SAIPConfData *conf, int *value) __asm__("FUN_080997b4");
int SAIPConfData_GetChannelCtrlParam2(struct SAIPConfData *conf, int *value) __asm__("FUN_08099854");
int SAIPConfData_GetThreadPrio(struct SAIPConfData *conf, int *prio) __asm__("FUN_08099a64");
int SAIPConfData_GetAmxDataInputName(struct SAIPConfData *conf, char **name) __asm__("FUN_08099b00");
int SAIPConfData_GetAmxRefInputName(struct SAIPConfData *conf, char **name) __asm__("FUN_08099b98");
int SAIPConfData_GetModeName(struct SAIPConfData *conf, int no, const char **name) __asm__("FUN_08099c30");
int SAIPConfData_GetAmxIdleName(struct SAIPConfData *conf, char **name) __asm__("FUN_08099c90");

int SAIPDbgData_ResetChannel(struct SAIPDbgData *res, unsigned int no) __asm__("FUN_08099d14");
int SAIPDbgData_ResetChannels(struct SAIPDbgData *res) __asm__("FUN_08099d60");
int SAIPDbgData_ParseMode(const char *name, int *mode) __asm__("FUN_08099dac");
int SAIPDbgData_FreeRequests(struct SAIPDbgData *res) __asm__("FUN_08099e88");
int SAIPDbgData_DeRegisterCallbacks(struct SAIPDbgData *res, void *sse) __asm__("FUN_0809a390");
int SAIPDbgData_Reset(struct SAIPDbgData *res, void *sse) __asm__("FUN_0809a3fc");

int SAIPSrcData_Init(struct SAIPSrcData **out, int channelNo, int f24, void *cc) __asm__("FUN_0809a98c");
int SAIPSrcData_DeInitList(struct SAIPSrcData **list) __asm__("FUN_0809a9e4");
int SAIPSrcData_Append(struct SAIPSrcData *list, struct SAIPSrcData *src) __asm__("FUN_0809aa4a");
int SAIPSrcData_SendToSRC(struct SAIPSrcData *src, short *data, int cnt, int *flag, void *dbg) __asm__("FUN_0809ab30");

int SaipEventLists_DupString(void *packet, char **out, const char *str) __asm__("FUN_0809abcc");
int SaipEventLists_Clear(struct SaipEventLists *lists, unsigned int no) __asm__("FUN_0809af28");
int SaipEventLists_Init(struct SaipEventLists **out, void *a, void *b) __asm__("FUN_0809b1b0");
int SaipEventLists_DeInit(struct SaipEventLists **lists) __asm__("FUN_0809b1fc");

int StarRec_Pdb_DeInit(void **pdb) __asm__("FUN_080a4a08");
int AmxSvcComp_RemoveInputChannel(void *amx, struct SaipAmxCtrl *ctrl) __asm__("FUN_0806fa08");
int SAIPDevData_DevDataListFree(void **list, void *amx) __asm__("FUN_080f8750");
int SAIP_GetVersionCB(struct Saip *saip, struct GCFStruct *gcf) __asm__("FUN_08093890");
int SAIP_GetSSEParamCB(struct Saip *saip, struct GCFStruct *gcf) __asm__("FUN_08093ba8");
int SAIP_Init(struct Saip **out, void *cdispatcher, void *configMgr, struct SaipModule *svc) __asm__("FUN_08093eec");
int SAIP_InitHandle(struct Saip **out, void *cdispatcher, void *configMgr, struct SaipModule *svc, int instId) __asm__("FUN_08094c84");
void *SAIP_SyncThread(void *arg) __asm__("FUN_08095158");
void SAIP_AmxPreModeSwitchCB(void *data, const char *mode) __asm__("FUN_080986c4");
int AmxSvcComp_AddInputChannel(void *amx, const char *name, struct SaipAmxCtrl **ctrl) __asm__("FUN_0806f9a0");
int SAIPDevData_DevDataListInit(void **list, const char *name) __asm__("FUN_080f8320");
struct SaipPdbInit {
    void *sse;
    void *sseResult;
    int f8;
};

int StarRec_Pdb_Init(void **pdb, struct SaipPdbInit *init) __asm__("FUN_080a49a4");
int StarRec_Pdb_Reset(void *pdb) __asm__("FUN_080a4a30");
int StarRec_Pdb_SetParam(void *pdb, int id, unsigned short value) __asm__("FUN_080a4a5c");
int StarRec_Pdb_GetBlockSize(void *pdb, int *size) __asm__("FUN_080a4b1c");
int SAIP_SetOperationMode(struct Saip *saip, unsigned int mode) __asm__("FUN_0809425a");
int SAIP_ResetDbgStatus(struct Saip *saip) __asm__("FUN_080982d0");
int SAIPDevData_DevDataListDeInit(void **list, void *amx) __asm__("FUN_080f86e4");
int SAIPDevData_DevDataListGetElemCnt(void *list, unsigned int *cnt) __asm__("FUN_080f8428");
int SaipEventLists_Send(struct SaipEventLists *lists, struct Saip *saip, unsigned int no, unsigned int mode) __asm__("FUN_0809b3dc");
int SAIP_InitMode(struct Saip *saip, const char *mode) __asm__("FUN_08096a64");
int SAIP_InitPdb(struct Saip *saip) __asm__("FUN_08096900");
int SAIP_InitDevices(struct Saip *saip) __asm__("FUN_080967b4");
int SAIP_InitDevice(struct Saip *saip, unsigned int no, short **bufs, unsigned int type, int *channels) __asm__("FUN_080962d8");
int SAIP_ActivateSendRecogDataCB(struct SaipAmxCtrl *ctrl, struct Saip *saip, unsigned int event) __asm__("FUN_080960cc");
int SAIP_StartDebugCB(struct Saip *saip, struct GCFStruct *gcf) __asm__("FUN_08093778");
int SAIP_GetSSEChannels(struct Saip *saip, struct GCFListFV *list, unsigned int **out, unsigned int cnt) __asm__("FUN_08094320");
void SAIP_AmxPostModeSwitchCB(void *data, const char *mode) __asm__("FUN_080981b8");
int SAIP_GetSSEData(struct Saip *saip, const char *id, char **data) __asm__("FUN_080988e0");
int SaipEvent_CreateParamFV(struct GCFListFV **fv, const char *id, const char *value) __asm__("FUN_08098a3c");
int SAIPConfData_GetSSEBSDFile(struct SAIPConfData *conf, int no, char **path) __asm__("FUN_08098e3c");
int SAIPConfData_GetSSEPostCfgFile(struct SAIPConfData *conf, int no, char **path) __asm__("FUN_08098ff8");
int SAIPConfData_SetDevPrefixKey(struct SAIPConfData *conf, int no, char **id) __asm__("FUN_08099418");
int SAIPDbgData_SSECallback(int id, unsigned int size, const void *data, struct SAIPDbgData *dbg) __asm__("FUN_08099f0c");
int SAIPDbgData_Init(struct SAIPDbgData **out, void *trace, void *cdispatcher, int instId) __asm__("FUN_0809a018");
int SAIPDbgData_AddRequest(struct SAIPDbgData *dbg, struct GCFStruct *gcf) __asm__("FUN_0809a188");
int SAIPDbgData_GetRequest(struct GCFStruct *gcf, int *mode, struct GCFListFV **options, int *data) __asm__("FUN_0809a288");
int SAIPDbgData_DeInit(struct SAIPDbgData **dbg, void *sse) __asm__("FUN_0809a450");
int SAIPDbgData_SetSSECallback(struct SAIPDbgData *dbg, int id, int sseType, void *sse, int type, int remove) __asm__("FUN_0809a570");
int SAIPDbgData_DumpSrcChannels(struct SAIPDbgData *dbg, short **data, unsigned int cnt, int frames) __asm__("FUN_0809a680");
int SAIPDbgData_SetMode(struct SAIPDbgData *dbg, unsigned int mode, unsigned int *channels, unsigned int cnt, int data) __asm__("FUN_0809a77c");
int SaipEventLists_AddParams(struct SaipEventLists *lists, struct SaipEvent *event, struct GCFListFV *params) __asm__("FUN_0809ac8c");
int SaipEventLists_Remove(struct SaipEventLists *lists, const char *trigger, const char *destAddr) __asm__("FUN_0809ae5c");
int SaipEventLists_SetSSEEventParams(struct SaipEventLists *lists, struct Saip *saip, struct SaipEvent *event, struct GCFListFV *params) __asm__("FUN_0809af90");
int SaipEventLists_SendSSEParamEvents(struct SaipEventLists *lists, struct Saip *saip, unsigned int no) __asm__("FUN_0809b088");
int SaipEventLists_Add(struct SaipEventLists *lists, struct GCFStruct *gcf) __asm__("FUN_0809b258");
int SaipEventLists_SetCycleTime(struct SaipEventLists *lists, struct SaipEvent *event, int time) __asm__("FUN_0809ac68");
int SaipEventLists_Append(struct SaipEventLists *lists, struct SaipEvent *event, const char *trigger) __asm__("FUN_0809ad50");
int SAIPDevData_StartPALDevices(void *list) __asm__("FUN_080f7cf4");

#endif
