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

struct GdmResCode {
    int f0;
    int nfuncs;
    void *funcs;
    int nevents;
    int *events;
    int f20[3];
    unichar *strings;
    int nnumbers;
    struct GdmResNumber *numbers;
    int f44;
    char *texts;
    int nexterns;
    void *externs;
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
    int grow;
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

struct GdmRes {
    int magic;
    int ready;
    int f8[6];
    int stackSize;
    int f36[6];
    int nevents;
    int f64;
    struct GdmResCode *code;
    int error;
    union GdmResSlot *stack;
    int sp;
    int f84[4];
    union GdmResSlot *frame;
    int f104[2];
    int pc;
    int entry;
    int f120[2];
    int state;
    int f132[4];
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
int GdmRes_PopInt(struct GdmRes *res) __asm__("FUN_080a7a66");
struct GdmResValue *GdmRes_PopRef(struct GdmRes *res) __asm__("FUN_080a7a8c");
void GdmRes_PushInt(struct GdmRes *res, int value) __asm__("FUN_080a7aec");
void GdmRes_PushRef(struct GdmRes *res, struct GdmResValue *value) __asm__("FUN_080a7b2c");
void GdmRes_MoveStack(struct GdmRes *res, int count) __asm__("FUN_080a7b6c");
void GdmRes_PushCopy(struct GdmRes *res, int no) __asm__("FUN_080a7b98");
union GdmResSlot *GdmRes_Reserve(struct GdmRes *res, int count) __asm__("FUN_080a7c20");
void *GdmRes_calloc(unsigned int n, unsigned int size) __asm__("FUN_080a7d14");
void GdmRes_free(void *p) __asm__("FUN_080a7d28");
void *GdmRes_memset(void *p, int c, unsigned int n) __asm__("FUN_080a7d3c");
int GdmRes_FreeCalls(struct GdmRes *res, int sp) __asm__("FUN_080a7d64");
void GdmRes_FinishCall(struct GdmRes *res) __asm__("FUN_080a7dc0");
void GdmRes_SaveFrame(struct GdmRes *res) __asm__("FUN_080a7e88");
unichar *GdmRes_GetString(struct GdmRes *res, int no, int *len) __asm__("FUN_080a7f40");
int GdmRes_GetResult(struct GdmRes *res, int id, union GdmResSlot **result) __asm__("FUN_080a8040");
int GdmRes_SetEvent(struct GdmRes *res, int event) __asm__("FUN_080a8224");
void GdmRes_StartEvent(struct GdmRes *res) __asm__("FUN_080a859c");

#define GDMRES_EMPTY(v) ((v) == 0 || (v)->type == 0)
