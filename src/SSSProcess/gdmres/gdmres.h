typedef unsigned short unichar;

struct GdmRes;
struct GdmResNode;

struct GdmResField {
    int begin;
    int end;
    int confidence;
    struct GdmResNode *tree;
};

struct GdmResValue {
    union {
        const char *text;
        unichar *str;
        int *ints;
        struct GdmResValue **values;
        struct GdmResField *fields;
    } u;
    int len;
    int type;
    int refs;
};

struct GdmResNode {
    struct GdmResValue *name;
    unsigned int type;
    int confidence;
    struct GdmResNode *next;
    struct GdmResValue *value;
    struct GdmResNode *child;
};

struct GdmResBits {
    unsigned int words;
    unsigned int size;
};

struct GdmResNumber {
    const unichar *name;
    int value;
};

struct GdmResParam {
    const unichar *name;
    const unichar *type;
    struct GdmResNumber *numbers;
    int nnumbers;
};

struct GdmResFunc {
    const unichar *name;
    int nparams;
    struct GdmResParam *params;
    int nnumbers;
    struct GdmResNumber *numbers;
};

struct GdmResCode {
    const unichar *name;
    int nfuncs;
    struct GdmResFunc *funcs;
    int nevents;
    const unsigned char **events;
    int nconstants;
    struct GdmResNumber *constants;
    int f28;
    unichar *strings;
    int nnumbers;
    struct GdmResNumber *numbers;
    unsigned int size;
    unsigned char *texts;
    int nexterns;
    struct GdmResExtern *externs;
};

struct GdmResItem {
    struct GdmResItem *next;
};

struct GdmResPool {
    struct GdmResItem *blocks;
    int size;
    int count;
    struct GdmResItem *free;
};

union GdmResSlot {
    int value;
    struct GdmResValue *ref;
};

struct GdmResHeapEntry {
    int size;
    struct GdmResHeapEntry *next;
    void *owner;
};

struct GdmResHeap {
    char *data;
    int size;
    struct GdmResHeap *next;
    struct GdmResHeapEntry *used;
    int blockSize;
    unsigned int grow;
};

struct GdmResCall {
    struct GdmResCall *next;
    int id;
    int func;
    int f12;
    int sp;
};

struct GdmResStream {
    unsigned char *pos;
    unsigned char *start;
    int left;
};

struct GdmResExtern {
    int f0;
    int nparams;
    int f8;
    char *types;
    int *values;
};

struct GdmResVersion {
    unsigned char major;
    unsigned char minor;
    unsigned char patch;
};

struct GdmResInfo {
    char name[6];
    struct GdmResVersion fileVersion;
    unsigned char flags;
    struct GdmResVersion runtimeVersion;
    struct GdmResVersion minVersion;
    unsigned char f16[2];
    unsigned char f18[6];
};

struct GdmResBreak {
    unsigned int pos;
    int old;
    struct GdmResBreak *next;
};

struct GdmRes {
    int magic;
    int ready;
    struct GdmResInfo info;
    int stackSize;
    int f36[3];
    int startEvent;
    int f52[2];
    int nevents;
    int f64;
    struct GdmResCode *code;
    int error;
    union GdmResSlot *stack;
    int sp;
    union GdmResSlot *banks[4];
    union GdmResSlot *frame;
    int f104;
    union GdmResSlot *unwindTo;
    const unsigned char *pc;
    const unsigned char *entry;
    int f120[2];
    int state;
    int f132[3];
    int target;
    int call;
    struct GdmResCall *calls;
    struct GdmResPool *callPool;
    int f160;
    struct GdmResPool *valuePool;
    struct GdmResPool *nodePool;
    struct GdmResBits *refs;
    int event;
    struct GdmResHeap *heap;
    struct GdmResValue *empty;
    int result;
    int f192[7];
    int numArgs;
    struct GdmResPool *breakPool;
    int runState;
    int f232;
    int f236;
    struct GdmResBreak *breaks;
    struct GdmResValue *temp;
    struct GdmResValue *args;
};

int GdmResBits_Get(struct GdmResBits *bits, unsigned int bit) __asm__("FUN_080fc034");
void GdmResBits_Clear(struct GdmResBits *bits, unsigned int bit) __asm__("FUN_080fc068");
void GdmResBits_Set(struct GdmResBits *bits, unsigned int bit) __asm__("FUN_080fc09c");
struct GdmResBits *GdmResBits_Create(struct GdmRes *res, unsigned int size) __asm__("FUN_080fc0d0");
struct GdmResNode *GdmRes_FindNode(struct GdmResValue *list, int no, struct GdmResValue *path)
    __asm__("FUN_080fc144");
int GdmRes_StrToInt(const unichar *s) __asm__("FUN_080fc218");
unichar GdmRes_StrChr(unichar c, const unichar *s) __asm__("FUN_080fc268");
struct GdmResValue *GdmRes_Join(struct GdmRes *res, struct GdmResValue *list, const unichar *sep)
    __asm__("FUN_080fc294");
int GdmRes_GetNumber(struct GdmRes *res, const unichar *name) __asm__("FUN_080fc364");
void GdmRes_OpFieldNumber(struct GdmRes *res) __asm__("FUN_080fc404");
void GdmRes_OpFieldText(struct GdmRes *res) __asm__("FUN_080fc4e4");
void GdmRes_OpFieldList(struct GdmRes *res) __asm__("FUN_080fc6e8");
void GdmRes_OpFieldConfidence(struct GdmRes *res) __asm__("FUN_080fc7b4");
void GdmRes_OpFieldRange(struct GdmRes *res) __asm__("FUN_080fc8a8");
void GdmRes_OpConcat(struct GdmRes *res) __asm__("FUN_080fc944");
void GdmRes_OpSubString(struct GdmRes *res) __asm__("FUN_080fca40");
void GdmRes_OpCompare(struct GdmRes *res, int op) __asm__("FUN_080fcb0c");
void GdmRes_OpToNumber(struct GdmRes *res) __asm__("FUN_080fcbf0");
void GdmRes_OpJoin(struct GdmRes *res) __asm__("FUN_080fce20");
void GdmRes_OpAppendList(struct GdmRes *res) __asm__("FUN_080fce90");
void GdmRes_OpSubList(struct GdmRes *res) __asm__("FUN_080fcf88");
void GdmRes_OpInsert(struct GdmRes *res, int op) __asm__("FUN_080fd06c");
void GdmRes_OpRemove(struct GdmRes *res) __asm__("FUN_080fd12c");
void GdmRes_OpLength(struct GdmRes *res) __asm__("FUN_080fd1b4");
void GdmRes_OpSwap(struct GdmRes *res) __asm__("FUN_080fd228");
unsigned char GdmResStream_ReadByte(struct GdmResStream *stream) __asm__("FUN_080fd2e4");
int GdmResStream_ReadInt(struct GdmResStream *stream) __asm__("FUN_080fd300");
int GdmResStream_ReadShort(struct GdmResStream *stream) __asm__("FUN_080fd338");
int GdmResStream_FindBlock(struct GdmResStream *stream, int tag) __asm__("FUN_080fd4ec");
const unichar *GdmResCode_ReadText(struct GdmResCode *code, struct GdmResStream *stream) __asm__("FUN_080fd544");
struct GdmResNumber *GdmRes_ReadNumbers(struct GdmRes *res, struct GdmResCode *code, struct GdmResStream *stream,
                                        int *count) __asm__("FUN_080fd570");
struct GdmResHeap *GdmResHeap_Create(int size, int grow) __asm__("FUN_080fdff4");
void GdmResHeap_Destroy(struct GdmResHeap *heap) __asm__("FUN_080fe038");
void *GdmResHeap_Alloc(struct GdmResHeap *heap, int size, void *owner) __asm__("FUN_080fe080");
void GdmResHeap_Free(struct GdmResHeap *heap, void *data) __asm__("FUN_080fe238");

int GdmRes_StrLen(struct GdmResValue *value) __asm__("FUN_080a6f50");
struct GdmResValue *GdmRes_NewValue(struct GdmRes *res) __asm__("FUN_080a6f78");
void GdmRes_Release(struct GdmRes *res, struct GdmResValue **value) __asm__("FUN_080a6fa8");
void GdmRes_FreeNodes(struct GdmRes *res, struct GdmResNode *node) __asm__("FUN_080a7064");
struct GdmResValue *GdmRes_NewList(struct GdmRes *res, unsigned int len, int refs) __asm__("FUN_080a7110");
struct GdmResValue *GdmRes_NewString(struct GdmRes *res, int len) __asm__("FUN_080a71d4");
struct GdmResValue *GdmRes_NewFields(struct GdmRes *res, int len) __asm__("FUN_080a7278");
void GdmRes_AddRef(struct GdmResValue *value) __asm__("FUN_080a72e4");
struct GdmResValue *GdmRes_GetElement(struct GdmRes *res, struct GdmResValue *value, int n, const int *index, int type)
    __asm__("FUN_080a72fc");
struct GdmResValue *GdmRes_InsertList(struct GdmRes *res, struct GdmResValue *value, int pos, int count, int refs)
    __asm__("FUN_080a7398");
struct GdmResValue *GdmRes_RemoveList(struct GdmRes *res, struct GdmResValue *value, int pos, int count)
    __asm__("FUN_080a74d8");
struct GdmResValue *GdmRes_ResizeList(struct GdmRes *res, struct GdmResValue *value, int len) __asm__("FUN_080a7658");
struct GdmResValue *GdmRes_ResizeString(struct GdmRes *res, struct GdmResValue *value, int len)
    __asm__("FUN_080a7694");
void GdmRes_SetElement(struct GdmRes *res, struct GdmResValue **value, int n, const int *index, struct GdmResValue *elem,
                       int refs) __asm__("FUN_080a7774");
int GdmResPool_Grow(struct GdmRes *res, struct GdmResPool *pool) __asm__("FUN_080a78b0");
struct GdmResPool *GdmResPool_Create(struct GdmRes *res, int size, int count, int blocks) __asm__("FUN_080a7910");
void GdmResPool_Destroy(struct GdmRes *res, struct GdmResPool **pool) __asm__("FUN_080a7988");
void GdmResPool_Put(struct GdmResPool *pool, void *item) __asm__("FUN_080a7a4c");
void GdmRes_FillArgs(struct GdmRes *res) __asm__("FUN_080a4dd4");
int GdmRes_StartDebug(struct GdmRes *res) __asm__("FUN_080a4ff0");
int GdmRes_SetBreaks(struct GdmRes *res, unsigned int count, const unsigned int *positions) __asm__("FUN_080a50c8");
int GdmRes_ClearBreaks(struct GdmRes *res, unsigned int count, const unsigned int *positions) __asm__("FUN_080a51b4");
int GdmRes_GetVar(struct GdmRes *res, unsigned int bank, int no, struct GdmResValue **value) __asm__("FUN_080a52b0");
void GdmRes_OpSetRefElement(struct GdmRes *res, unsigned int op) __asm__("FUN_080a54a4");
void GdmRes_OpSetIntElement(struct GdmRes *res, unsigned int op) __asm__("FUN_080a5564");
struct GdmResValue *GdmRes_IntToString(struct GdmRes *res, int value) __asm__("FUN_080a5af0");
void *GdmResPool_Get(struct GdmRes *res, struct GdmResPool *pool) __asm__("FUN_080a79d8");
int GdmRes_GetInfo(const void *data, struct GdmResInfo *info) __asm__("FUN_080a7fb4");
void GdmRes_OpFieldNumbers(struct GdmRes *res) __asm__("FUN_080fc5b0");
void GdmRes_FreeNumbers(struct GdmRes *res, struct GdmResNumber *numbers) __asm__("FUN_080fd6d4");
void GdmRes_FreeCode(struct GdmRes *res, struct GdmResCode *code) __asm__("FUN_080fd6fc");
void GdmRes_OpSplit(struct GdmRes *res) __asm__("FUN_080fcc90");
void GdmRes_LoadCode(struct GdmRes *res, const void *data) __asm__("FUN_080fd95c");
int GdmResStream_Open(struct GdmResStream *stream, const void *data, int tag, int f3) __asm__("FUN_080fd360");
int GdmResStream_ReadInfo(struct GdmResStream *stream, struct GdmResInfo *info) __asm__("FUN_080fd600");
int GdmRes_ReadHeader(struct GdmRes *res, const void *data) __asm__("FUN_080fd860");
int GdmRes_ReadInfo(const void *data, struct GdmResInfo *info) __asm__("FUN_080fdfb4");
int GdmRes_TopInt(struct GdmRes *res, int no) __asm__("FUN_080a7ab2");
int GdmRes_GetInt(struct GdmRes *res, int bank, int no) __asm__("FUN_080a7ca4");
void GdmRes_SetInt(struct GdmRes *res, int bank, int no, int value) __asm__("FUN_080a7cc0");
struct GdmResValue *GdmRes_GetRef(struct GdmRes *res, int bank, int no) __asm__("FUN_080a7cdc");
void GdmRes_SetRef(struct GdmRes *res, int bank, int no, struct GdmResValue *value) __asm__("FUN_080a7cf8");
int GdmRes_ReadUInt8(struct GdmRes *res) __asm__("FUN_080a5350");
int GdmRes_ReadUInt16(struct GdmRes *res) __asm__("FUN_080a5368");
int GdmRes_ReadUInt32(struct GdmRes *res) __asm__("FUN_080a538c");
int GdmRes_ReadInt8(struct GdmRes *res) __asm__("FUN_080a53c0");
int GdmRes_ReadInt16(struct GdmRes *res) __asm__("FUN_080a53d6");
int GdmRes_ReadInt32(struct GdmRes *res) __asm__("FUN_080a53f8");
int GdmRes_ReadInt(struct GdmRes *res, unsigned int size) __asm__("FUN_080a542c");
void GdmRes_AbortCalls(struct GdmRes *res, int func) __asm__("FUN_080a5474");
void GdmRes_OpPushInt(struct GdmRes *res, unsigned int op) __asm__("FUN_080a5620");
void GdmRes_OpPopInt(struct GdmRes *res, unsigned int op) __asm__("FUN_080a5668");
void GdmRes_OpPopRef(struct GdmRes *res, unsigned int op) __asm__("FUN_080a56b4");
void GdmRes_OpPushRef(struct GdmRes *res, unsigned int op) __asm__("FUN_080a5734");
void GdmRes_OpPushIntElement(struct GdmRes *res, unsigned int op) __asm__("FUN_080a57a8");
void GdmRes_OpPushRefElement(struct GdmRes *res, unsigned int op) __asm__("FUN_080a584c");
void GdmRes_OpLoopEnd(struct GdmRes *res, int offset) __asm__("FUN_080a58f4");
void GdmRes_OpJumpNotEqual(struct GdmRes *res, unsigned int op) __asm__("FUN_080a5954");
int GdmRes_OpCase(struct GdmRes *res, unsigned int op) __asm__("FUN_080a59b0");
void GdmRes_OpPushString(struct GdmRes *res, int no) __asm__("FUN_080a5a38");
void GdmRes_Unwind(struct GdmRes *res, unsigned int sp) __asm__("FUN_080a5bb4");
int GdmRes_PopInt(struct GdmRes *res) __asm__("FUN_080a7a66");
struct GdmResValue *GdmRes_PopRef(struct GdmRes *res) __asm__("FUN_080a7a8c");
void GdmRes_PushInt(struct GdmRes *res, int value) __asm__("FUN_080a7aec");
void GdmRes_PushRef(struct GdmRes *res, struct GdmResValue *value) __asm__("FUN_080a7b2c");
void GdmRes_MoveStack(struct GdmRes *res, int count) __asm__("FUN_080a7b6c");
void GdmRes_PushCopy(struct GdmRes *res, int no) __asm__("FUN_080a7b98");
union GdmResSlot *GdmRes_Reserve(struct GdmRes *res, int count) __asm__("FUN_080a7c20");
void *GdmRes_calloc(unsigned int n, unsigned int size) __asm__("FUN_080a7d14");
void GdmRes_free(void *p) __asm__("FUN_080a7d28");
void GdmRes_memset(void *p, int c, unsigned int n) __asm__("FUN_080a7d3c");
int GdmRes_FreeCalls(struct GdmRes *res, int sp) __asm__("FUN_080a7d64");
void GdmRes_FinishCall(struct GdmRes *res) __asm__("FUN_080a7dc0");
void GdmRes_SaveFrame(struct GdmRes *res) __asm__("FUN_080a7e88");
unichar *GdmRes_GetString(struct GdmRes *res, int no, int *len) __asm__("FUN_080a7f40");
int GdmRes_GetResult(struct GdmRes *res, int id, union GdmResSlot **result) __asm__("FUN_080a8040");
int GdmRes_SetEvent(struct GdmRes *res, int event) __asm__("FUN_080a8224");
void GdmRes_StartEvent(struct GdmRes *res) __asm__("FUN_080a859c");

#define GDMRES_EMPTY(v) ((v) == 0 || (v)->type == 0)
