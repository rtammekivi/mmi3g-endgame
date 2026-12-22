struct GCFStruct;

struct uarSync {
    void *mutex;
    void *sema;
    int count;
};

struct uarCompParams {
    char *prefix;
    int instId;
    int amxSvcCompId;
    int *amxChannelId;
    void *decoderParams;
};

struct uarAmxChannel {
    int (*f0)();
    int (*f4)();
    int (*requestMsgBuffer)(struct uarAmxChannel *chan, unsigned int type, void (*played)(void *), void *arg, void *msg,
                            unsigned int size);
    int (*releaseMsgBuffer)(struct uarAmxChannel *chan, void *buffer);
    int (*f16)();
    int (*sendMsgIMQEx)(struct uarAmxChannel *chan, void *buffer, unsigned int size, int timeout);
};

struct uarCom {
    int (*open)(struct uarCom *com);
    int (*close)(struct uarCom *com);
    int (*connect)(struct uarCom *com);
    int (*f12)();
    int (*receive)(struct uarCom *com, char *buffer, unsigned int size, int *received);
};

struct uarComConfig {
    struct uarCom *com;
    int (*init)(struct uarComConfig *config, void *params);
    int (*deInit)(struct uarComConfig *config);
    void *params;
};

struct uar {
    struct uarCompParams *compParams;
    void *cdispatcher;
    void *configMgr;
    void *amxSvcComp;
    struct uarAmxChannel *amx;
    void *memoryMgr;
    int mode;
    struct uarComConfig *comConfig;
    int windowingSize;
    unsigned int preBufferSize;
    char *path;
    int msgQueueSize;
    int memoryBufferSize;
    unsigned short blockSize;
    unsigned short bundleSize;
    unsigned char sampleAlignment;
    void *threadSysCall;
    void *threadAmx;
    void *mutexFlags;
    void *mutexCommConnect;
    void *mutexLLAccess;
    void *mutexMemAccess;
    void *semaAmxRingBuffer;
    struct uarSync *syncWindowing;
    struct uarSync *syncStartPlaying;
    struct uarSync *syncLastBlockPlayed;
    void *msgQueueSysCall;
    void *msgQueueAmx;
    void *lstWaitSysCalls;
    unsigned int status;
    int stopRequest;
    int firstBlockSent;
    int connected;
    char *syscallPlay;
    char *syscallStop;
    char *syscallGetStatus;
    char *syscallWait;
};

struct uarAmxMsg {
    void *buffer;
    unsigned int size;
    unsigned int type;
};

struct uarPlay {
    char **files;
    unsigned short count;
    unsigned char virtualChannels;
};

struct uarSysCallMsg {
    unsigned int type;
    union {
        struct uarPlay play;
        struct GCFStruct *resp;
    } u;
};

void uarError(void *cdispatcher, int level, const char *msg, const char *file, int line) __asm__("FUN_0809e534");
void uarInfo(void *cdispatcher, const char *msg) __asm__("FUN_0809e594");

int uarGetIndicator(struct uar *uar, int *var) __asm__("FUN_0809b424");
void uarSetIndicator(struct uar *uar, int *var, int value) __asm__("FUN_0809b4dc");
int uarSetStatus(struct uar *uar, unsigned int status) __asm__("FUN_0809b590");
unsigned int uarGetStatus(struct uar *uar) __asm__("FUN_0809b654");
void *uarMalloc(struct uar *uar, unsigned int size) __asm__("FUN_0809b708");
void uarFree(struct uar *uar, void *data) __asm__("FUN_0809b7e4");
int uarFreeMsgQueueSysCallMessage(struct uar *uar, struct uarSysCallMsg *msg) __asm__("FUN_0809b8cc");
unsigned int uniAudioReaderStop(struct uar *uar) __asm__("FUN_0809b9c0");

int uarSyncInit(struct uarSync **syncHandle, int count) __asm__("FUN_0809d034");
int uarSyncDeInit(struct uarSync **syncHandle) __asm__("FUN_0809d118");
int uarSyncAction(struct uarSync *syncHandle, int action) __asm__("FUN_0809d1ec");

int uarAmxReleaseMsgBuffer(struct uar *uar, void *amxBuffer) __asm__("FUN_080f93b4");
void *uarAmxProcessingThread(void *param) __asm__("FUN_080f9434");
void uarAmxAudioPackagePlayedCallback(void *packagePlayedData) __asm__("FUN_080f95e0");
void uarAmxAudioPackageLastBlockCallback(void *packagePlayedData) __asm__("FUN_080f965c");
int uarAmxRequestMsgBuffer(struct uar *uar, unsigned int type, unsigned int size, struct uarAmxMsg **msgQueueAmxData)
    __asm__("FUN_080f970c");
int uarAmxStartPlaying(struct uar *uar) __asm__("FUN_080f987c");
int uarAmxWaitForLastBlock(struct uar *uar) __asm__("FUN_080f9904");
int uarAmxSendBlock(struct uar *uar, struct uarAmxMsg *msgQueueAmxData) __asm__("FUN_080f998c");

int uarRemoteReceiveBuffer(struct uar *uar, char *receiveBuffer, unsigned int desiredByteSize) __asm__("FUN_080fa300");
int uarRemoteBreak(struct uar *uar) __asm__("FUN_080fa468");
void uarRemoteDisconnect(struct uar *uar) __asm__("FUN_080fa54c");
int uarRemoteConnect(struct uar *uar) __asm__("FUN_080fa620");

void *internStarRec_PAL_malloc(unsigned int size);
void internStarRec_PAL_free(void *p);
int StarRec_PAL_MutexInit(void **mutex);
int StarRec_PAL_MutexDeInit(void **mutex);
int StarRec_PAL_MutexWait(void *mutex);
int StarRec_PAL_MutexSignal(void *mutex);
int StarRec_PAL_SemaInit(void **sema, int count);
int StarRec_PAL_SemaDeInit(void **sema);
int StarRec_PAL_SemaWait(void *sema);
int StarRec_PAL_SemaSignal(void *sema);
int MsgQueue_SendMsg(void *queue, void *msg, int prio);
int MsgQueue_ReceiveMsg(void *queue, void *msg);
void *MemMgr_Malloc(void *mgr, unsigned int size, int flags);
void MemMgr_Free__(void *mgr, void *p);
