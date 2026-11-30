/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;
struct GPhoneJob;

struct GPhoneBuf {
    int len;
    int pos;
    char *data;
};

struct GPhoneReq {
    int id;
    int code;
    union {
        struct GPhoneBuf buf;
        char pad[0x4c - 0x8];
    } u;
};

struct EcallBuf {
    char *buf;
    unsigned int len;
};

struct Ecall {
    unsigned int open : 1;
    unsigned int wait : 1;
    unsigned int : 30;
    void *srv;
    int ch;
    int ch2;
    int ch3;
    struct GPhoneReq req;
    char reqData[0x9c - 0x60];
    struct GPhoneReq req2;
    char req2Data[0x124 - 0xe8];
    struct GPhoneReq req3;
    char req3Data[0x1ac - 0x170];
    char f1ac[0x1b0 - 0x1ac];
    int dataState;
    unsigned int matched;
    char f1b8[0x1c0 - 0x1b8];
    int mode;
    char f1c4[0x1cc - 0x1c4];
    char task[0x378 - 0x1cc];
    char job0[0x39c - 0x378];
    char job[0x5e4 - 0x39c];
    char task3[0x684 - 0x5e4];
    int line;
    char job2[0x6a8 - 0x688];
    unsigned int retries;
    char f6ac[0x740 - 0x6ac];
    char ind[4];
};

struct EcallMsg {
    int id;
    char text[0x2d9];
    int type;
};

enum EcallCode {
    ECALL_CODE_DIAL = 10
};

struct EcallMap {
    int key;
    int val;
};

struct EcallUrc {
    const char *prefix;
    void (*handler)(struct Ecall *d, char **line, int *status);
};

typedef void (*EcallReqFn)(struct Ecall *d, struct GPhoneReq *req);
typedef void (*EcallUrcFn)(struct Ecall *d, char **line, int *status);

extern const struct EcallMap ecall_reqMap[] __asm__("d_083b5664");
extern const struct EcallMap ecall_cmdMap[] __asm__("d_083b55dc");
extern const struct EcallMap ecall_cmd2Map[] __asm__("d_083b55cc");
extern const struct EcallMap ecall_cmd3Map[] __asm__("d_083b55bc");
extern const struct EcallUrc ecall_urcs[] __asm__("d_083b567c");
extern const char s_ecall_connect[] __asm__("d_0835a1f4");
extern const char s_ecall_ping[] __asm__("d_0835a1fc");
extern const char s_ecall_wake[] __asm__("d_08359fa4");
extern const char s_ecall_at[] __asm__("d_08359f68");

int Ecall_MapLookup(int key, const struct EcallMap *m) __asm__("FUN_0819f1c0");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
void *memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08047040");
void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n) __asm__("FUN_08046da0");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhoneSrv_GetSimState(struct GPhoneSrv *d) __asm__("FUN_0815b3aa");
int GPhoneSrv_ReadLine(struct GPhoneSrv *d, char **line, int *len, int ch) __asm__("FUN_0815b488");
int GPhoneSrv_Read(struct GPhoneSrv *d, char *buf, int len, int ch) __asm__("FUN_0815b470");
int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, void *p) __asm__("FUN_0815b8ec");
int GPhoneParse_Literal(char **p, int *status, const char *s) __asm__("FUN_081639d8");
int GPhoneParse_Skip(char **p, int *status) __asm__("FUN_08163984");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneInd_AtStart(void *p) __asm__("FUN_08167850");
int GPhoneTask_GetCurrent(void *l, struct GPhoneJob **out) __asm__("FUN_08163820");
int GPhoneTask_GetNext(void *l, struct GPhoneJob **out) __asm__("FUN_0816364c");
int GPhoneTask_Restart(void *l, struct GPhoneJob *j) __asm__("FUN_081635b0");
int GPhoneSrv_SendData(struct GPhoneSrv *d, int type, void *data, int len) __asm__("FUN_0815b2d0");
int GPhoneSrv_Write(struct GPhoneSrv *d, const char *buf, int ch) __asm__("FUN_0815c9bc");
int GPhoneJob_Finish(struct GPhoneJob *j, int result, unsigned int delay) __asm__("FUN_08167340");
int GPhoneSrv_SetSimState(struct GPhoneSrv *s, unsigned int state) __asm__("FUN_0815c694");
int GPhoneJob_Start(void *j, const char *cmd, unsigned int arg, unsigned int delay, unsigned int timeout, void *cb, void *p) __asm__("FUN_081672e4");
int GPhoneJob_Trigger(void *j) __asm__("FUN_08167388");
int GPhoneSrv_FlushChannel(struct GPhoneSrv *d, unsigned int ch) __asm__("FUN_0815b948");
const char *GPhoneJob_GetId(struct GPhoneJob *j) __asm__("FUN_081673e0");
int GPhoneSrv_AddLine(struct GPhoneSrv *d, const char *text, int *out) __asm__("FUN_0815c1c0");
int Ecall_Process(struct Ecall *d, struct GPhoneReq *req) __asm__("FUN_081a11bc");

static void Ecall_HandleReq(struct Ecall *d, struct GPhoneReq *req)
{
    EcallReqFn fn;
    int s = GPhoneSrv_GetSimState(d->srv);

    if (req->id != 0) {
        fn = (EcallReqFn)Ecall_MapLookup(req->code, ecall_reqMap);
        if (fn != 0)
            fn(d, req);
        else if (Ecall_MapLookup(req->code, ecall_cmdMap) != 0) {
            if (d->req.id == 0) {
                StarRec_PAL_memset(d->reqData, 0, sizeof d->reqData);
                memcpy(&d->req, req, sizeof d->req);
                req->id = 0;
            }
        } else if (Ecall_MapLookup(req->code, ecall_cmd2Map) != 0) {
            if (d->req2.id == 0) {
                StarRec_PAL_memset(d->req2Data, 0, sizeof d->req2Data);
                memcpy(&d->req2, req, sizeof d->req2);
                req->id = 0;
            }
        } else if (Ecall_MapLookup(req->code, ecall_cmd3Map) != 0) {
            if (d->req3.id == 0) {
                StarRec_PAL_memset(d->req3Data, 0, sizeof d->req3Data);
                memcpy(&d->req3, req, sizeof d->req3);
                req->id = 0;
            }
        } else
            GPhoneSrv_Dispatch(d->srv, req, 2, 0);
    }
    if (d->req.id != 0) {
        fn = (EcallReqFn)Ecall_MapLookup(d->req.code, ecall_cmdMap);
        if (fn != 0) {
            if (s == 1)
                ;
            else if (s == 5)
                fn(d, &d->req);
            else
                GPhoneSrv_Dispatch(d->srv, &d->req, 3, 0);
        } else
            GPhoneSrv_Dispatch(d->srv, &d->req, 2, 0);
    }
    if (d->req2.id != 0) {
        fn = (EcallReqFn)Ecall_MapLookup(d->req2.code, ecall_cmd2Map);
        if (fn != 0) {
            if (s == 1)
                ;
            else if (s == 5)
                fn(d, &d->req2);
            else
                GPhoneSrv_Dispatch(d->srv, &d->req2, 3, 0);
        } else
            GPhoneSrv_Dispatch(d->srv, &d->req2, 2, 0);
    }
    if (d->req3.id != 0) {
        fn = (EcallReqFn)Ecall_MapLookup(d->req3.code, ecall_cmd3Map);
        if (fn != 0) {
            if (s == 1)
                ;
            else if (s == 5)
                fn(d, &d->req3);
            else
                GPhoneSrv_Dispatch(d->srv, &d->req3, 3, 0);
        } else
            GPhoneSrv_Dispatch(d->srv, &d->req3, 2, 0);
    }
}

static void Ecall_FindUrc(char **p, EcallUrcFn *handler)
{
    int status = 1;
    const struct EcallUrc *t = ecall_urcs;
    int i = 0;

    *handler = 0;
    while (t[i].prefix != 0 && t[i].handler != 0) {
        if (GPhoneParse_Literal(p, &status, t[i].prefix) != 0) {
            *handler = t[i].handler;
            break;
        }
        i++;
    }
}

static void Ecall_HandleInfo(struct Ecall *d, char **p, int *st)
{
    struct GPhoneReq *r = &d->req;
    struct EcallBuf *data = (struct EcallBuf *)d->reqData;
    struct EcallMsg m;
    char text[0x81];
    void *ptr;
    unsigned int n;

    memset(&m, 0, sizeof m);
    memset(text, 0, sizeof text);
    if (GPhoneJob_GetState(d->job) != 3)
        *st = 2;
    else {
        switch ((enum EcallCode)r->code) {
        case 45:
            StarRec_PAL_strncpy(text, *p, sizeof text);
            GPhoneSrv_SendData(d->srv, 10, (ptr = text, &ptr), sizeof text);
        case 46:
        case 48:
        case 49:
        case 51:
            StarRec_PAL_strncpy(data->buf, *p, data->len);
            n = StarRec_PAL_strlen(*p);
            data->len = n < data->len ? 0 : n + 1;
            break;
        case 10:
            if (d->mode == 2) {
                StarRec_PAL_strncpy(text, *p, sizeof text);
                ptr = text;
                GPhoneSrv_SendData(d->srv, 10, &ptr, sizeof text);
            } else {
                m.id = 0;
                StarRec_PAL_strncpy(m.text, *p, sizeof m.text);
                m.type = 15;
                ptr = &m;
                GPhoneSrv_SendData(d->srv, 9, &ptr, sizeof m);
            }
            break;
        default:
            *st = 2;
        }
    }
}

static void Ecall_HandleLine(struct Ecall *d, char *line)
{
    char *p = line;
    EcallUrcFn handler;
    int st = 1;

    Ecall_FindUrc(&p, &handler);
    if (handler != 0) {
        GPhoneParse_Skip(&p, &st);
        handler(d, &p, &st);
    } else if (GPhoneJob_GetState(d->job0) == 3)
        return;
    else if (GPhoneJob_GetState(d->job) == 3 && d->req.code == 26)
        return;
    else
        Ecall_HandleInfo(d, &p, &st);
    if (st != 1)
        GPhoneInd_AtStart(d->ind);
}

static void Ecall_ReadLines(struct Ecall *d)
{
    char *line;
    int len;
    int rc;
    struct GPhoneReq *r;
    char *data;
    unsigned int i;
    unsigned int n;
    unsigned int k;

    line = 0;
    len = 0;
    r = &d->req3;
    data = d->req3Data;

    do {
        rc = GPhoneSrv_ReadLine(d->srv, &line, &len, d->ch);
        if (line != 0)
            Ecall_HandleLine(d, line);
        if (d->req3.id != 0) {
            switch (d->dataState) {
            case 2:
                r->u.buf.pos = GPhoneSrv_Read(d->srv, r->u.buf.data, r->u.buf.len, d->ch2);
                if (r->u.buf.pos != 0) {
                    char pat[8];

                    memcpy(pat, s_ecall_connect, sizeof pat);
                    i = 0;
                    n = r->u.buf.pos;
                    if (d->matched == 0)
                        for (; i < r->u.buf.pos && r->u.buf.data[i] != 'C'; i++)
                            n--;
                    k = 7 - d->matched;
                    if (k > n)
                        k = n;
                    if (k != 0 && StarRec_PAL_strncmp(pat + d->matched, r->u.buf.data + i, k) == 0) {
                        d->matched += k;
                        if (d->matched == 7)
                            d->dataState = 3;
                    } else
                        d->matched = 0;
                    GPhoneSrv_Complete(d->srv, r, data);
                }
                break;
            case 3:
                r->u.buf.pos = GPhoneSrv_Read(d->srv, r->u.buf.data, r->u.buf.len, d->ch3);
                if (r->u.buf.pos != 0)
                    GPhoneSrv_Complete(d->srv, r, data);
                else {
                    r->u.buf.pos = GPhoneSrv_Read(d->srv, r->u.buf.data, r->u.buf.len, d->ch2);
                    if (r->u.buf.pos != 0) {
                        d->dataState = 2;
                        GPhoneSrv_Complete(d->srv, r, data);
                    }
                }
                break;
            default:
                r->u.buf.pos = GPhoneSrv_Read(d->srv, r->u.buf.data, r->u.buf.len, d->ch2);
                r->u.buf.pos = GPhoneSrv_Read(d->srv, r->u.buf.data, r->u.buf.len, d->ch3);
                GPhoneSrv_Dispatch(d->srv, r, 3, 0);
            }
        }
    } while (rc > 0);
}

static void Ecall_Poll3(struct Ecall *d)
{
    struct GPhoneJob *job;

    GPhoneTask_GetCurrent(d->task3, &job);
    if (job != 0)
        GPhoneTask_Restart(d->task3, job);
    GPhoneTask_GetNext(d->task3, &job);
}

static void Ecall_Poll(struct Ecall *d)
{
    struct GPhoneJob *job;
    const char *id = 0;

    GPhoneTask_GetCurrent(d->task, &job);
    if (job != 0 && GPhoneJob_GetState(job) == 4) {
        const char *ping;

        d->retries++;
        ping = s_ecall_ping;
        GPhoneSrv_SendData(d->srv, 15, &ping, 14);
        if (GPhoneJob_GetState(d->job2) == 4)
            GPhoneSrv_Write(d->srv, s_ecall_wake, d->ch);
        GPhoneJob_Finish(job, 2, 100);
        if (d->retries > 9)
            GPhoneSrv_SetSimState(d->srv, 6);
        else if (GPhoneJob_GetState(d->job2) == 0)
            GPhoneJob_Start(d->job2, s_ecall_at, 5000, 0, 2000, 0, 0);
        else
            GPhoneJob_Trigger(d->job2);
        GPhoneSrv_FlushChannel(d->srv, d->ch);
    }
    GPhoneTask_GetNext(d->task, &job);
    if (job != 0) {
        id = GPhoneJob_GetId(job);
        if (id != 0)
            GPhoneSrv_Write(d->srv, id, d->ch);
        else
            GPhoneJob_Finish(job, 0, 0);
        if (GPhoneJob_GetState(d->job) == 3 && d->req.code == 10 && d->line == 0) {
            GPhoneSrv_AddLine(d->srv, (const char *)d->req.u.buf.len, &d->line);
            *(int *)d->reqData = d->line;
        }
    }
    Ecall_Poll3(d);
}

int Ecall_Process(struct Ecall *d, struct GPhoneReq *req)
{
    int ret = 0;

    if (d == 0)
        return -9999;
    if (!d->open)
        ret = -100;
    else {
        Ecall_HandleReq(d, req);
        Ecall_ReadLines(d);
        Ecall_Poll(d);
    }
    return ret;
}
