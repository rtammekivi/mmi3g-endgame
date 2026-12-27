/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
enum GCFMsgType {
    GCF_MSG_NONE,
    GCF_MSG_CALL
};

struct GCFStruct {
    enum GCFMsgType type;
    int pad4;
    int id;
    void *src;
    void *dst;
};

struct ChatScript {
    char *script;
    char *pos;
    void *thread;
    void *timer;
    void *sema;
    int state;
    int running;
};

struct ModemRx {
    unsigned char *buf;
    unsigned char *pos;
    int len;
};

struct Modem {
    void *owner;
    void *info;
    char name[64];
    void *strArray;
    const char *codecName;
    void *codecMgr;
    char readName[64];
    char writeName[64];
    void *resp;
    int handle;
    char paddc[0xe4 - 0xdc];
    struct ChatScript chat;
    struct ModemRx rx;
    char *line;
    int lineSize;
};

int GCFStrArray_Init(void **a) __asm__("FUN_08048ea8");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
int GCFStrArray_Add(void *a, const char *s) __asm__("FUN_08047c10");
int GCFStrArray_GetNumOfItems(void *a, unsigned int *n) __asm__("FUN_08047580");
int GCFStrArray_Get(void *a, unsigned int i, char **s) __asm__("FUN_08047334");
int RcSwdl_TimerInit(void *timer, int ms) __asm__("FUN_08046c88");
int StarRec_PAL_TimerDeInit(void *timer) __asm__("FUN_08046dbc");
int StarRec_PAL_TimerStart(void *timer, int ms, int (*cb)(void *timer, struct Modem *m), struct Modem *m, int *id) __asm__("FUN_08046b00");
int StarRec_PAL_TimerStop(void *timer, int id) __asm__("FUN_0804855c");
int StarRec_PAL_SemaTryWait(void *sema) __asm__("FUN_08048524");
int StarRec_PAL_SemaWait(void *sema) __asm__("FUN_08047dd0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
char *StarRec_PAL_strstr(const char *s, const char *t) __asm__("FUN_080490f4");
int StarRec_PAL_atoi32(const char *s) __asm__("FUN_08048a64");
void StarRec_PAL_Sleep(int ms) __asm__("FUN_08049180");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFStruct_Init(struct GCFStruct **gcf) __asm__("FUN_08046fd0");
int GCFStruct_AddGCFAddr(void **field, const char *addr) __asm__("FUN_08048e00");
int GCFStruct_AppendIntFV(void *gcf, const char *name, int value) __asm__("FUN_080470b0");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *fmt, ...) __asm__("FUN_08047b84");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
char *sChat_GetToken(struct ChatScript *c) __asm__("FUN_081657c8");
int sModem_PutItem(struct Modem *m, char *item, int cr) __asm__("FUN_081655c4");
int sModem_RxTimeoutCB(void *timer, struct Modem *m) __asm__("FUN_08166510");

extern int modem_msgId __asm__("d_083b7075+3423");

extern const char str_timeout[] __asm__("s_083537b0");
extern const char str_abort[] __asm__("s_083537b8");
extern const char str_wait[] __asm__("s_083537c0");
extern const char str_escape[] __asm__("s_083537c8");
extern const char msg_init[] __asm__("s_083537d0");
extern const char msg_addSrc[] __asm__("s_083536c4");
extern const char str_handle[] __asm__("s_08353050");
extern const char str_codec[] __asm__("s_083536f4");
extern const char msg_appendInt[] __asm__("s_083536fc");
extern const char msg_send[] __asm__("s_08353768");

static __inline__ int send_driver_rx_request(struct Modem *m)
{
    struct GCFStruct *gcf = 0;
    int ret = 0;

    if (GCFStruct_Init(&gcf) != 0) {
        CDispatcher_SendError2Router(m->owner, msg_init);
        ret = -1;
    } else if (GCFStruct_AddGCFAddr(&gcf->dst, m->readName) != 0) {
        CDispatcher_SendError2Router(m->owner, msg_addSrc);
        ret = -1;
    } else if (GCFStruct_AddGCFAddr(&gcf->src, m->name) != 0) {
        CDispatcher_SendError2Router(m->owner, msg_addSrc);
        ret = -1;
    } else {
        gcf->id = modem_msgId++;
        gcf->type = GCF_MSG_CALL;
        if (GCFStruct_AppendIntFV(gcf, str_handle, m->handle) != 0) {
            CDispatcher_SendError2Router(m->owner, msg_appendInt);
            ret = -1;
        } else if (GCFStruct_AppendIdentFV(gcf, str_codec, m->codecName) != 0) {
            CDispatcher_SendError2Router(m->owner, msg_appendInt);
            ret = -1;
        } else if (CDispatcher_SendGCFStruct2Router(m->owner, gcf) != 0) {
            CDispatcher_SendError2Router(m->owner, msg_send);
            ret = -1;
        }
        if (ret < 0 && gcf != 0)
            GCFStruct_FreeGCFStruct(gcf);
    }
    return ret;
}

static __inline__ int sModem_ReadByte(struct Modem *m)
{
    int c = -1;

    if (m->chat.state == 1 && m->rx.len != 0) {
        c = *m->rx.pos++;
        if (--m->rx.len == 0) {
            internStarRec_PAL_free(m->rx.buf);
            m->rx.buf = 0;
        }
    } else if (send_driver_rx_request(m) == 0 && StarRec_PAL_SemaWait(m->chat.sema) == 0 && m->chat.state == 1 && m->rx.len != 0) {
        c = *m->rx.pos++;
        if (--m->rx.len == 0) {
            internStarRec_PAL_free(m->rx.buf);
            m->rx.buf = 0;
        }
    }
    return c;
}

static __inline__ int sModem_ReadLine(struct Modem *m, char *buf, int size)
{
    char *p = buf;
    int n = 0;
    int c;

    if (size <= 0)
        return 0;
    do {
        c = sModem_ReadByte(m);
        if (c < 0)
            return c;
        if (c == '\r') {
            *p = 0;
            break;
        }
        if (--size == 0)
            *p = 0;
        else {
            *p++ = c;
            n++;
        }
    } while (size != 0);
    return n;
}

static __inline__ int sChat_IsAbort(void *list, const char *line)
{
    unsigned int i = 0;
    char *item = 0;
    unsigned int count = 0;

    if (GCFStrArray_GetNumOfItems(list, &count) != 0)
        return 0;
    while (i < count && GCFStrArray_Get(list, i, &item) == 0) {
        if (StarRec_PAL_strstr(line, item) != 0)
            return 1;
        i++;
    }
    return 0;
}

static __inline__ int sChat_Expect(struct Modem *m, const char *expect, void *abortList, int timeout)
{
    int size = m->lineSize;
    char *line = m->line;
    int ret = -1;
    int id;
    int n;

    StarRec_PAL_TimerStart(m->chat.timer, timeout, sModem_RxTimeoutCB, m, &id);
    for (;;) {
        n = sModem_ReadLine(m, line, size);
        if (n < 0)
            break;
        if (n == 0)
            continue;
        if (sChat_IsAbort(abortList, line))
            break;
        if (StarRec_PAL_strstr(line, expect) != 0) {
            ret = 0;
            break;
        }
    }
    StarRec_PAL_TimerStop(m->chat.timer, id);
    return ret;
}

static __inline__ int sChat_Drain(struct ChatScript *c)
{
    int rc;

    while ((rc = StarRec_PAL_SemaTryWait(c->sema)) == 0)
        ;
    return rc != 1;
}

static __inline__ void sChat_AddAbort(struct ChatScript *c, void *list)
{
    char *tok = sChat_GetToken(c);

    if (tok != 0)
        GCFStrArray_Add(list, tok);
}

int sChat_Run(struct Modem *m) __asm__("FUN_0816584c");

int sChat_Run(struct Modem *m)
{
    struct ChatScript *c = &m->chat;
    struct ModemRx *rx = &m->rx;
    int timeout = 10000;
    char line[50];
    void *abortList;
    int ret = 0;
    char *tok;

    rx->len = 0;
    rx->buf = 0;
    abortList = 0;
    c->timer = 0;
    m->line = line;
    m->lineSize = sizeof(line);
    if (GCFStrArray_Init(&abortList) != 0) {
        ret = 1;
        goto out;
    }
    if (RcSwdl_TimerInit(&c->timer, 1000) != 0) {
        ret = 1;
        goto out;
    }
    c->state = 1;
    if (sChat_Drain(c) != 0) {
        ret = 1;
        goto out;
    }
    for (;;) {
        tok = sChat_GetToken(c);
        if (tok == 0) {
            ret = 0;
            break;
        }
        if (*tok != 0) {
            if (StarRec_PAL_strcmp(str_timeout, tok) == 0) {
                timeout = StarRec_PAL_atoi32(sChat_GetToken(c)) * 1000;
                continue;
            }
            if (StarRec_PAL_strcmp(str_abort, tok) == 0) {
                sChat_AddAbort(c, abortList);
                continue;
            }
            if (StarRec_PAL_strcmp(str_wait, tok) == 0) {
                StarRec_PAL_Sleep(StarRec_PAL_atoi32(sChat_GetToken(c)));
                continue;
            }
            if (StarRec_PAL_strcmp(str_escape, tok) == 0) {
                sModem_PutItem(m, sChat_GetToken(c), 0);
                continue;
            }
            if (sChat_Expect(m, tok, abortList, timeout) < 0) {
                ret = 1;
                break;
            }
        }
        if (sModem_PutItem(m, sChat_GetToken(c), 1) != 0) {
            ret = 1;
            break;
        }
    }
out:
    GCFStrArray_DeInit(&abortList);
    if (StarRec_PAL_TimerDeInit(&c->timer) != 0)
        ret = 1;
    if (ret == 0)
        c->state = 1;
    else if (c->state == 1)
        c->state = 5;
    return c->state;
}
