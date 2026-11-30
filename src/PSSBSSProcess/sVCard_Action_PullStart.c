/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct OppObject {
    void *ring;
    int size;
    char name[128];
    unsigned int b0 : 1;
    unsigned int b1 : 1;
    unsigned int b2 : 1;
    unsigned int b3 : 1;
    unsigned int b4 : 1;
    unsigned int b5 : 1;
    unsigned int b6 : 1;
};

struct OppQueue {
    void *list;
    int pending;
    char pad08[0x20 - 0x08];
    void *mutex;
};

struct VCard {
    void *owner;
    char pad04[0xf0 - 0x04];
    unsigned int state;
    char padf4[0xfc - 0xf4];
    struct OppQueue opp;
};

extern const char msg_name[] __asm__("s_082433e4");
extern const char msg_notOpened[] __asm__("s_0824341c");
extern const char msg_wait[] __asm__("s_0824345c");
extern const char msg_isEmpty[] __asm__("s_082434a8");
extern const char msg_getFirst[] __asm__("s_082434f0");
extern const char msg_malloc[] __asm__("s_08243538");
extern const char msg_ringBuf[] __asm__("s_0824357c");
extern const char msg_addFirst[] __asm__("s_082435c0");
extern const char msg_added[] __asm__("s_08243604");
extern const char msg_new[] __asm__("s_08243620");
extern const char msg_insObject[] __asm__("s_08243668");
extern const char msg_insName[] __asm__("s_082436b0");
extern const char msg_insert[] __asm__("s_082436f4");
extern const char msg_trigger[] __asm__("s_0824374c");
extern const char msg_signal[] __asm__("s_08243798");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int StarRec_PAL_MutexWait(void *m) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *m) __asm__("FUN_08048b7c");
int StarRec_LL_isEmpty(void *list, int *empty) __asm__("FUN_08047628");
int StarRec_LL_getFirst(void *list, void *item) __asm__("FUN_080480fc");
int StarRec_LL_addFirst(void *list, void *item) __asm__("FUN_080475f0");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
int RingBuf_Create(void *rb, int size, int chunk) __asm__("FUN_08051a48");
int RingBuf_Destroy(void *rb) __asm__("FUN_08051a00");
int sVCard_OppObject_Trigger(struct VCard *p) __asm__("FUN_0804d3bc");

static inline int sVCard_OppObject_New(struct VCard *vc, struct OppObject **pp)
{
    int st = 5;
    int r;

    if (vc != 0) {
        if ((*pp = internStarRec_PAL_malloc(sizeof(**pp))) == 0)
            CDispatcher_SendError2Router(vc->owner, msg_malloc);
        else {
            StarRec_PAL_memset(*pp, 0, sizeof(**pp));
            if (RingBuf_Create(*pp, 0x800, 0x400) != 0)
                CDispatcher_SendError2Router(vc->owner, msg_ringBuf);
            else if ((r = StarRec_LL_addFirst(vc->opp.list, *pp)) != 0)
                CDispatcher_SendError2Router(vc->owner, msg_addFirst);
            else {
                st = 1;
                CDispatcher_SendInfo2Router(vc->owner, msg_added);
                (*pp)->size = 0;
                (*pp)->b0 = 0;
                (*pp)->b1 = 0;
                (*pp)->b2 = 0;
                (*pp)->b3 = 0;
                (*pp)->b5 = 0;
                (*pp)->b4 = 0;
                (*pp)->b6 = 0;
            }
            if (st == 5) {
                __asm__("" : : "r"(st));
                if ((*pp)->ring != 0)
                    RingBuf_Destroy(*pp);
                if (*pp != 0) {
                    internStarRec_PAL_free(*pp);
                    *pp = 0;
                }
            }
        }
    }
    return st;
}

static inline int sVCard_OppObject_InsertPullStartInfo(struct VCard *vc, struct OppObject *obj, const char *name,
                                                       int size)
{
    int st = 1;

    if (vc != 0) {
        if (obj == 0)
            CDispatcher_SendError2Router(vc->owner, msg_insObject);
        else if (name == 0)
            CDispatcher_SendError2Router(vc->owner, msg_insName);
        else {
            obj->size = size;
            StarRec_PAL_strncpy(obj->name, name, 127);
        }
    }
    return st;
}

int sVCard_Action_PullStart(struct VCard *vc, const char *name, int size) __asm__("FUN_0804d518");

int sVCard_Action_PullStart(struct VCard *vc, const char *name, int size)
{
    int ret = 5;
    struct OppObject *obj = 0;
    int empty = 1;
    struct OppQueue *q;

    if (vc != 0) {
        if (name == 0)
            CDispatcher_SendError2Router(vc->owner, msg_name);
        else if (!(vc->state & 1)) {
            ret = 3;
            CDispatcher_SendError2Router(vc->owner, msg_notOpened);
        } else {
            q = &vc->opp;
            if (StarRec_PAL_MutexWait(q->mutex) != 0)
                CDispatcher_SendError2Router(vc->owner, msg_wait);
            else {
                if (StarRec_LL_isEmpty(q->list, &empty) != 0)
                    CDispatcher_SendError2Router(vc->owner, msg_isEmpty);
                else {
                    if (empty == 0) {
                        if (StarRec_LL_getFirst(q->list, &obj) != 0)
                            CDispatcher_SendError2Router(vc->owner, msg_getFirst);
                        else
                            obj->b5 = 1;
                    }
                    obj = 0;
                    if (sVCard_OppObject_New(vc, &obj) != 1) {
                        obj = 0;
                        CDispatcher_SendError2Router(vc->owner, msg_new);
                    } else if (sVCard_OppObject_InsertPullStartInfo(vc, obj, name, size) != 1)
                        CDispatcher_SendError2Router(vc->owner, msg_insert);
                    else {
                        obj->b1 = 1;
                        if (sVCard_OppObject_Trigger(vc) != 1)
                            CDispatcher_SendError2Router(vc->owner, msg_trigger);
                        else
                            ret = 1;
                    }
                }
                if (StarRec_PAL_MutexSignal(vc->opp.mutex) != 0)
                    CDispatcher_SendError2Router(vc->owner, msg_signal);
            }
        }
    }
    return ret;
}
