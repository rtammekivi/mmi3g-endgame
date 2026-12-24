struct GCFStruct {
    int type;
    int f4[2];
    char **addr;
};

struct sRecorder;

struct sRecorderAmx {
    int (*setModeSwitchCb)(struct sRecorderAmx *amx, void *pre, void *data, void *post, int off);
    int (*setModeNotification)(struct sRecorderAmx *amx, const char *mode, int enable);
    int (*f8)();
    int (*releaseMsgBuffer)(struct sRecorderAmx *amx, void *buffer);
    int (*f16)();
    int (*receiveMsgOMQ)(struct sRecorderAmx *amx, unsigned int *type, void **msg, unsigned int *size);
    int (*requestCtrlMsgBuffer)(struct sRecorderAmx *amx, int type, void **buffer, int size);
    int (*sendCtrlMsgOMQ)(struct sRecorderAmx *amx, void *buffer, int timeout);
    int (*sendInputCtrlMsg)(struct sRecorderAmx *amx, int cmd, int arg);
    int (*dynHeaderGetValue)(struct sRecorderAmx *amx, void *msg, int id, int type, int *value);
    int (*statHdrGetMuxType)(struct sRecorderAmx *amx, void *msg, unsigned int *value);
    int (*statHdrGetSampleRate)(struct sRecorderAmx *amx, void *msg, unsigned int *value);
    int (*statHdrGetNumChannels)(struct sRecorderAmx *amx, void *msg, unsigned int *value);
    int (*statHdrGetFrameSize)(struct sRecorderAmx *amx, void *msg, unsigned int *value);
};

struct sRecorderAudio {
    unsigned int muxType;
    unsigned int sampleRate;
    unsigned int numChannels;
    unsigned int frameSize;
    void *buffer;
    int bufferActive;
    unsigned int samplesDone;
    unsigned int samplesLeft;
    void *file;
};

struct sSegItem {
    int f0[10];
};

struct sSeg {
    int f0[3];
    struct sSegItem *items;
    void **readPos;
    void **writePos;
    int f24;
    int speechState;
    int f32[3];
    int item;
    int f48[31];
    int voicePresent;
    int aboveBg;
    int f180[2];
    short maxPause;
    short blockMs;
    int f192[6];
    short minLength;
};

struct sRecorderEncoder {
    const char *name;
    void *ops;
    void *param;
};

struct sRecorderParams {
    const char *name;
    const char *amxName;
    struct sRecorderEncoder *encoders;
};

struct sRecorder {
    void *cdispatcher;
    void *configMgr;
    void *persDataConfigMgr;
    struct sRecorderParams *params;
    void *matrix;
    struct sRecorderAmx *amx;
    void *encoderMgr;
    unsigned int state;
    unsigned int stateSaved;
    void *mutex;
    void *semaIdle;
    void *semaEncoder;
    void *semaCallback;
    void *semaThread;
    void *thread;
    char *resPersDataFile;
    int threadPrio;
    int queueDepth;
    unsigned int segBlockTime;
    unsigned int fillLevelStep;
    unsigned int maxListMemos;
    unsigned int maxTimeMemos;
    unsigned int warnTimeMemos;
    unsigned int blockTime;
    unsigned int warnTimeMemo;
    unsigned int maxGroupMemos;
    int sampleRate;
    int directWrite;
    char *amxMode;
    char *encoderName;
    char *persDataFile;
    char *inputChName;
    int inputCtrl;
    unsigned int channel;
    char *eventAddr;
    char *memoGroup;
    char *memoName;
    int fileMode;
    int recMode;
    char *memoFilePath;
    char *memoFileName;
    char *memoFile;
    char *tmpMemoFile;
    int segActive;
    struct sSeg *seg;
    unsigned int segBlockSize;
    int voiceDetected;
    struct sRecorderAudio audio;
    char *configSet;
    unsigned int fillLevel;
    unsigned int timeMemos;
    int f236;
    int modeSwitched;
    int startedSent;
    int prepared;
    int encoderPrepared;
    int matrixNodeSet;
    int warnTimeMemoSent;
    int warnTimeMemosSent;
    char *memoInUse;
    char *memoDec;
    void *memoFileHandle;
    void *memoMemHandle;
    struct GCFStruct *response;
};

void CDC_ThrowMsg(void *cdispatcher, const char *msg, const char *file, int line, int level, int flags);

int sRecorder_ConfigGetStrValue(struct sRecorder *rec, void *configMgr, const char *prefix, const char *key,
                                char **value) __asm__("FUN_08084b24");
int sRecorder_PersDataGetNumGroupMemos(struct sRecorder *rec, const char *group, int *num) __asm__("FUN_08084ccc");
int sRecorder_PersDataGetTimeMemos(struct sRecorder *rec, int *time) __asm__("FUN_08084e0c");
int sRecorder_FileNameCreate(struct sRecorder *rec, const char *name, const char *dir, void *file)
    __asm__("FUN_08084ff0");
int sRecorder_PersDataMemoGetFileName(struct sRecorder *rec, const char *group, const char *name, void *file)
    __asm__("FUN_080851e8");
int sRecorder_EncoderPrepare(struct sRecorder *rec) __asm__("FUN_08085480");
int sRecorder_AmxMsgGetPitchFlags(struct sRecorder *rec, unsigned int type, void *msg, int *voicePresent, int *aboveBg)
    __asm__("FUN_08085698");
int sRecorder_AmxMsgGetAudioFormat(struct sRecorder *rec, void *msg) __asm__("FUN_08085874");
int sRecorder_AmxMsgGetAudio(struct sRecorder *rec, unsigned int type, void *msg, unsigned int size, void **audio,
                             unsigned int *audioSize) __asm__("FUN_08085ad0");
int sRecorder_EncoderFreeSrc(struct sRecorder *rec, void **src) __asm__("FUN_08085ccc");
int sRecorder_StateSetAndTrigger(struct sRecorder *rec, unsigned int state) __asm__("FUN_08085e20");
int sRecorder_MemoAccessCheck(struct sRecorder *rec, const char *name, int *inUse) __asm__("FUN_08085ef8");
int sRecorder_FileCheck(struct sRecorder *rec, const char *dir, const char *name) __asm__("FUN_08085fd0");
int sRecorder_FileCopy(struct sRecorder *rec, const char *dest, const char *src) __asm__("FUN_08086158");
int sRecorder_PersDataResFileStore(struct sRecorder *rec) __asm__("FUN_080863b8");
int sRecorder_CopyString(struct sRecorder *rec, const char *src, char **dest) __asm__("FUN_080864e4");
int sRecorder_GCFGetStrValue(struct sRecorder *rec, struct GCFStruct *gcf, const char *name, char **value)
    __asm__("FUN_080865f8");
int sRecorder_GCFSendEvent(struct sRecorder *rec, const char *name) __asm__("FUN_08086758");
int sRecorder_EncoderEncode(struct sRecorder *rec, void **msg, unsigned int size, unsigned int type)
    __asm__("FUN_0808684c");
int sRecorder_GCFSendResponse(struct sRecorder *rec, struct GCFStruct **resp,
                              const char *error) __asm__("FUN_08086f88");
int sRecorder_RecordingReset(struct sRecorder *rec) __asm__("FUN_080870a8");
int sRecorder_SegProcess(struct sRecorder *rec, unsigned int type, void *msg, unsigned int size)
    __asm__("FUN_0808728c");
int sRecorder_RecordingPrepare(struct sRecorder *rec) __asm__("FUN_080874d4");
int sRecorder_RecordingAbort(struct sRecorder *rec) __asm__("FUN_080877ec");
int sRecorder_RecordingTryToFinish(struct sRecorder *rec) __asm__("FUN_08087bc4");
int sRecorder_Thread() __asm__("FUN_08087ccc");
void sRecorder_CBEncoder(void *param, void *src, unsigned int type) __asm__("FUN_08088940");
void sRecorder_CBAmxPreModeSwitch(void *param, const char *mode) __asm__("FUN_0808902c");
int sRecorder_CBCheckConsistency(void *param, struct GCFStruct *call) __asm__("FUN_08089148");
int sRecorder_CBStart(void *param, struct GCFStruct *call) __asm__("FUN_080898a4");
int sRecorder_CBPause(void *param, struct GCFStruct *call) __asm__("FUN_0808a534");
int sRecorder_CBContinue(void *param, struct GCFStruct *call) __asm__("FUN_0808a6e0");
int sRecorder_CBStop(void *param, struct GCFStruct *call) __asm__("FUN_0808a884");
int sRecorder_CBAbort(void *param, struct GCFStruct *call) __asm__("FUN_0808aa2c");
int sRecorder_CBWait(void *param, struct GCFStruct *call) __asm__("FUN_0808ac04");
int sRecorder_CBGetState(void *param, struct GCFStruct *call) __asm__("FUN_0808ad80");
int sRecorder_CBDeleteMemo(void *param, struct GCFStruct *call) __asm__("FUN_0808af30");
int sRecorder_CBGetMemos(void *param, struct GCFStruct *call) __asm__("FUN_0808b6c8");
int sRecorder_CBGetVersion(void *param, struct GCFStruct *call) __asm__("FUN_0808bdf8");
int Recorder_MemoAccessRequest(void *param, const char *name, const char **dec, void **file) __asm__("FUN_0808c0b4");
int Recorder_MemoAccessRelease(void *param) __asm__("FUN_0808c7f0");
int Recorder_Init(struct sRecorder **handle, void *cdispatcher, void *configMgr, struct sRecorderParams *params)
    __asm__("FUN_0808cdb0");
int Recorder_DeInit(struct sRecorder **handle) __asm__("FUN_0808c988");

int SS_GetMemoPath(void *cdispatcher, const char *key, const char *def, char **path) __asm__("FUN_0806d624");
int AmxSvcComp_SetMatrixNodeByName(void *matrix, const char *input, const char *output,
                                   int off) __asm__("FUN_0806fbf4");
int AmxSvcComp_AddOutputChannel(void *matrix, const char *name, int depth, struct sRecorderAmx **amx)
    __asm__("FUN_0806fa5c");
int AmxSvcComp_RemoveOutputChannel(void *matrix, struct sRecorderAmx *amx) __asm__("FUN_0806fad0");
int seg_GrobFein(struct sSeg *seg, void *result, void *audio) __asm__("FUN_080b2e38");
int seg_DeInit(struct sSeg **seg) __asm__("FUN_080b24dc");
int seg_Init(struct sSeg **seg, int count, unsigned int blockSize, int blocks) __asm__("FUN_080b2520");
int seg_SetWordPause(struct sSeg *seg, int count) __asm__("FUN_080b2684");
int seg_ResetUtterance(struct sSeg *seg) __asm__("FUN_080b2742");
void **seg_RingNext(void **pos, struct sSeg *seg, int count) __asm__("FUN_080b2478");
void seg_ItemEvaluate(struct sSegItem *item, struct sSeg *seg) __asm__("FUN_080b2a00");
int StarRec_Pdb_GetPartOfPDBlock(void *block, int type, void *part, unsigned short *size) __asm__("FUN_080a4d40");
int StarRec_EncoderMgr_Init(void **mgr) __asm__("FUN_0809ebe0");
int StarRec_EncoderMgr_Add(void *mgr, const char *name, void *ops, void *param) __asm__("FUN_0809ec60");
int StarRec_EncoderMgr_DeInit(void **mgr) __asm__("FUN_0809ef04");
int StarRec_EncoderMgr_SetParam(void *mgr, const char *encoder, const char *name,
                                const char *value) __asm__("FUN_0809eea4");
int StarRec_EncoderMgr_Prepare(void *mgr, const char *name, void *file, void (*callback)(void *param, void *src,
                                                                                         unsigned int type), void *arg) __asm__("FUN_0809ed4c");
int StarRec_EncoderMgr_WriteHeader(void *mgr, const char *name) __asm__("FUN_0809ede4");
int StarRec_EncoderMgr_Encode(void *mgr, const char *name, void *src) __asm__("FUN_0809ed9c");
int StarRec_EncoderMgr_Finish(void *mgr, const char *name) __asm__("FUN_0809ee64");
int StarRec_EncoderMgr_Abort(void *mgr, const char *name) __asm__("FUN_0809ee24");

int ConfigMgr_GetValueString(void *mgr, const char *prefix, const char *key, const char **value, unsigned int *len);
int ConfigMgr_SetValueString(void *mgr, const char *prefix, const char *key, const char *value);
int ConfigMgr_Init(void **mgr);
int ConfigMgr_LoadFile(void *mgr, const char *file, const char *prefix);
int ConfigMgr_FreeKey(void *mgr, const char *prefix, const char *key);
int ConfigMgr_GetPrefixArray(void *mgr, const char *key, const char ***prefixes);
int ConfigMgr_FreeStringArray(void *mgr, const char ***strings);
int ConfigMgr_DeInit(void **mgr);
int ConfigMgr_StoreFile(void *mgr, const char *file, const char *prefix, int flags);
int ConfigMgr_DeleteKey(void *mgr, const char *prefix, const char *key);
int ConfigMgr_GetKeyElem(void *mgr, const char *prefix, int elem, const char **key, unsigned int *len);
int ConfigMgr_GetPrefixElem(void *mgr, int elem, const char **prefix, unsigned int *len);
int ConfigMgr_GetValueIntegerElem(void *mgr, const char *prefix, const char *key, int elem, int *value);
int ConfigMgr_GetValueStringElem(void *mgr, const char *prefix, const char *key, int elem, const char **value,
                                 unsigned int *len);
int ConfigMgr_GetValueIntegerElemDef(void *mgr, const char *prefix, const char *key, int elem, int min, int max,
                                     int def, void *value);
int CDispatcher_GetSvcCompHandle(void *cdispatcher, const char *name, void **handle);
int CDispatcher_AddCallMsgListener(void *cdispatcher, const char *svc, const char *name, const char *params,
                                   const char *resp, void *fn, void *arg);
int CDispatcher_SendGCFStruct2Router(void *cdispatcher, struct GCFStruct *gcf);
int GCFStruct_CreateRespHeader(struct GCFStruct *call, struct GCFStruct **resp);
int GCFStruct_GetIdentifier(struct GCFStruct *gcf, const char *name, const char **value);
int GCFStruct_AppendIdentFV(struct GCFStruct *gcf, const char *name, const char *value);
int GCFStruct_InitListFV(void **list, const char *name);
int GCFStruct_AppendStringListFV(void *list, const char *value);
int GCFStruct_AppendListFV(void *list, void *item);
int GCFStruct_AppendFV(struct GCFStruct *gcf, void *fv);
int GCFStruct_FreeFV(void *fv);
int GCFStruct_GetInteger(struct GCFStruct *gcf, const char *name, int **value);
int GCFStruct_GetString(struct GCFStruct *gcf, const char *name, const char **value);
int GCFStruct_CreateEvnt(const char *addr, const char *name, struct GCFStruct **evnt);
int GCFStruct_FreeGCFStruct(struct GCFStruct *gcf);
int Files_CheckFile(const char *name);
int StarRec_IoFileInit(void **file, const char *name, int mode, int flags);
int StarRec_IoFileClose(void **file);
int StarRec_IoRead(void *file, void *buf, unsigned int size, unsigned int *done);
int StarRec_IoWrite(void *file, const void *buf, unsigned int size, unsigned int *done);
int StarRec_IoSeek(void *file, int offset, int whence);
int StarRec_IoPtrGet(void *file, void **ptr);
int StarRec_IoMemInit(void **file, void *buf, unsigned int size, unsigned int used, int flags, int mode);
int StarRec_IoMemClose(void **file);
int StarRec_PAL_ThreadInit(void **thread, const char *name, int prio);
int StarRec_PAL_ThreadCreate(void *thread, int (*fn)(), void *arg);
int StarRec_PAL_ThreadWait(void *thread, void **status);
int StarRec_PAL_ThreadDeInit(void **thread);
int StarRec_PAL_MutexInit(void **mutex);
int StarRec_PAL_SemaInit(void **sema, int count);
int StarRec_PAL_MutexDeInit(void **mutex);
int StarRec_PAL_SemaDeInit(void **sema);
int StarRec_PAL_MutexWait(void *mutex);
int StarRec_PAL_MutexSignal(void *mutex);
int StarRec_PAL_SemaWait(void *sema);
int StarRec_PAL_SemaSignal(void *sema);
void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n);
int StarRec_PAL_rename(const char *from, const char *to);
int StarRec_PAL_remove(const char *name);
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size);
void internStarRec_PAL_free(void *p);
unsigned int StarRec_PAL_strlen(const char *s);
char *StarRec_PAL_strcpy(char *d, const char *s);
char *StarRec_PAL_strcat(char *d, const char *s);
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n);
int StarRec_PAL_strcmp(const char *a, const char *b);
int dynstring_init(void *str);
int dynstring_deInit(void *str);
int dynstring_reset(void *str);
int dynstring_append(void *str, const char *fmt, ...);
int dynstring_nappend(void *str, const char *s, unsigned int n);
int itostr(int value, char **str);
void *memset(void *s, int c, unsigned int n);
