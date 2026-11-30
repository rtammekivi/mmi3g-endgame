/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PB {
    void *owner;
    char pad4[4];
    void *sysCallMgr;
    char pad0c[0x20 - 0x0c];
    char router[0x60 - 0x20];
    char daPrefix[1];
};

struct GCFStruct {
    int type;
    int pad4;
    int seq;
    void *src;
    void *dst;
};

void *memset(void *d, int c, unsigned n) __asm__("FUN_08048230");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_Init(struct GCFStruct **gcf) __asm__("FUN_08046fd0");
int GCFStruct_AddGCFAddr(void **field, const char *addr) __asm__("FUN_08048e00");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");

extern const char d_0825abb3[] __asm__("d_0825abb3");
extern const char str_sysCall[] __asm__("s_0825e910");
extern const char msg_tooLong[] __asm__("s_0825fbf4");
extern const char msg_headerFailed[] __asm__("s_0825fc50");
extern const char msg_sendFailed[] __asm__("s_0825fbb0");

static inline int sPhonebook_CreateGCFHeader(struct GCFStruct **ppGcf, const char *dst, const char *src, int callId)
{
    int ret = 0;

    if (*ppGcf != 0)
        ret = 1;
    else if (dst == 0)
        ret = 1;
    else if (src == 0)
        ret = 1;
    else if (GCFStruct_Init(ppGcf) != 0)
        ret = 5;
    else if (GCFStruct_AddGCFAddr(&(*ppGcf)->dst, dst) != 0 || GCFStruct_AddGCFAddr(&(*ppGcf)->src, src) != 0) {
        ret = 2;
        GCFStruct_FreeGCFStruct(*ppGcf);
    } else {
        (*ppGcf)->seq = callId;
        (*ppGcf)->type = 3;
    }
    return ret;
}

int Phonebook_DASynchronize_Abort(struct PB *m, int callId) __asm__("FUN_0805fa9c");

int Phonebook_DASynchronize_Abort(struct PB *m, int callId)
{
    int ret = 1;
    char name[64];
    struct GCFStruct *gcf = 0;

    name[0] = d_0825abb3[1];
    memset(name + 1, 0, sizeof(name) - 1);
    if (m != 0) {
        if (StarRec_PAL_strlen(m->daPrefix) + StarRec_PAL_strlen(str_sysCall) > 63)
            CDispatcher_SendError2Router(m->owner, msg_tooLong);
        else {
            StarRec_PAL_strcpy(name, m->daPrefix);
            StarRec_PAL_strcat(name, str_sysCall);
            if (sPhonebook_CreateGCFHeader(&gcf, name, m->router, callId) != 0)
                CDispatcher_SendError2Router(m->owner, msg_headerFailed);
            else if (CDispatcher_SendGCFStruct2Router(m->owner, gcf) != 0) {
                GCFStruct_FreeGCFStruct(gcf);
                CDispatcher_SendError2Router(m->owner, msg_sendFailed);
            } else
                ret = 0;
        }
    }
    return ret;
}
