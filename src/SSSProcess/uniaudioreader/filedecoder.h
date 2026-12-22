struct DecoderMgr;

enum fdStatus { FD_ERROR, FD_FIRST_BLOCK, FD_BLOCK, FD_LAST_BLOCK };

struct fdDecoder {
    const char *name;
    const void *ops;
    void *param;
};

struct fdFiles {
    unsigned short blockSize;
    unsigned short numOfFiles;
    const char **fileList;
};

struct fdDecoderData {
    struct DecoderMgr *mgr;
    const char *decoder;
    unsigned int bufferSize;
    void *srcIOHandle;
    void *destIOHandle;
    const char *file;
    char *buffer;
    int channels;
    void *sema;
    int f36;
    int finished;
    int error;
};

struct fileDecoder {
    const struct fdDecoder *decoderList;
    struct fdFiles *files;
    struct fdDecoderData *decoderDataAry;
    int start;
    char *sampleBuffer;
    int channels;
    enum fdStatus status;
};

struct fdSampleBlock {
    char *samples;
    unsigned short blockSize;
    int channels;
    enum fdStatus status;
};

int fileDecoderInit(struct fileDecoder **handle, const struct fdDecoder *decoderList) __asm__("FUN_080fb0d8");
int fileDecoderStop(void *handle) __asm__("FUN_080fb1a4");
int fileDecoderDeInit(struct fileDecoder **handle) __asm__("FUN_080fb2b0");
int fileDecoderSetFiles(void *handle, struct fdFiles *filesInitData) __asm__("FUN_080fb480");
void fdGetCtrlMsgCallback(void *pUdCtrlCb, void *iOHandle, unsigned int msg) __asm__("FUN_080fb930");
int fdMemBufferInit(struct fdDecoderData *dd) __asm__("FUN_080fba5c");
int fileDecoderReleaseSampleBlock(struct fileDecoder *fd) __asm__("FUN_080fbad0");
int fileDecoderGetSampleBlock(void *handle, struct fdSampleBlock *sbd) __asm__("FUN_080fbc5c");

void uarError(void *cdispatcher, int level, const char *msg, const char *file, int line) __asm__("FUN_0809e534");
int StarRec_DecoderMgr_Init(struct DecoderMgr **mgr) __asm__("FUN_0809e694");
unsigned int StarRec_DecoderMgr_Register(struct DecoderMgr *mgr, const char *name, const void *ops, void *param)
    __asm__("FUN_0809e714");
int StarRec_DecoderMgr_Prepare(struct DecoderMgr *mgr, const char *name, void *io,
                               void (*cb)(void *pUdCtrlCb, void *iOHandle, unsigned int msg), void *cbData)
    __asm__("FUN_0809e800");
int StarRec_DecoderMgr_Decode(struct DecoderMgr *mgr, const char *name, void *io) __asm__("FUN_0809e850");
int StarRec_DecoderMgr_ReadHeader(struct DecoderMgr *mgr, const char *name) __asm__("FUN_0809e898");
int StarRec_DecoderMgr_SetDest(struct DecoderMgr *mgr, const char *name, void *io) __asm__("FUN_0809e8d8");
int StarRec_DecoderMgr_Abort(struct DecoderMgr *mgr, const char *name) __asm__("FUN_0809e920");
int StarRec_DecoderMgr_Finish(struct DecoderMgr *mgr, const char *name) __asm__("FUN_0809e960");
int StarRec_DecoderMgr_DeInit(struct DecoderMgr **mgr) __asm__("FUN_0809ea68");

void *internStarRec_PAL_malloc(unsigned int size);
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size);
void internStarRec_PAL_free(void *p);
unsigned int StarRec_PAL_strlen(const char *s);
int StarRec_PAL_strcmp(const char *a, const char *b);
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n);
int StarRec_PAL_SemaInit(void **sema, int count);
int StarRec_PAL_SemaDeInit(void **sema);
int StarRec_PAL_SemaWait(void *sema);
int StarRec_PAL_SemaSignal(void *sema);
int StarRec_IoFileCRCInit(void **io, const char *file, int crc, int mode);
int StarRec_IoFileClose(void **io);
int StarRec_IoMemInit(void **io, void *data, unsigned int size, int flags, int mode, int count);
int StarRec_IoMemClose(void **io);
int StarRec_IoTell(void *io, int *pos);
