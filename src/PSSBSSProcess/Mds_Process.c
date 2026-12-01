/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;
struct GPhoneJob;
struct GPhoneSms;

struct MdsPdu {
    int f0;
    unsigned int type;
    char f8[0x34 - 0x08];
    char pdu[0x128 - 0x34];
};

struct GPhoneBuf {
    int pos;
    char *data;
};

struct GPhoneReq {
    int id;
    int code;
    void *arg;
    union {
        struct GPhoneBuf buf;
        struct {
            int f0c;
            struct MdsPdu *pdus;
            unsigned int count;
        } sms;
        char pad[0x4c - 0xc];
    } u;
};

struct Mds;

typedef void (*MdsUrcFn)(struct Mds *d, char **line, int *status);

struct Mds {
    unsigned int open : 1;
    unsigned int wait : 1;
    unsigned int vr : 1;
    unsigned int : 29;
    void *srv;
    int ch;
    int ch2;
    struct GPhoneReq req;
    char reqData[0x98 - 0x5c];
    char f98[0x9c - 0x98];
    struct GPhoneReq req2;
    char req2Data[0x124 - 0xe8];
    struct GPhoneReq req3;
    char req3Data[0x1ac - 0x170];
    char f1ac[0x1b0 - 0x1ac];
    int dataState;
    char f1b4[0x1bc - 0x1b4];
    MdsUrcFn urc;
    int mode;
    char f1c4[0x208 - 0x1c4];
    char task[0x3b4 - 0x208];
    char job2[0x3d4 - 0x3b4];
    unsigned int retries;
    char job[0x4e8 - 0x3d8];
    char task3[0x588 - 0x4e8];
    int line;
    int busy;
    char f590[0x658 - 0x590];
    char ind[0xb68 - 0x658];
    char info[0xd1c - 0xb68];
    char sms[4];
};

struct MdsMsg {
    int id;
    char text[0x2d9];
    int type;
};

struct MdsMap {
    int key;
    int val;
};

struct MdsUrc {
    const char *prefix;
    MdsUrcFn handler;
};

enum MdsCode {
    MDS_CODE_DIAL = 10
};

typedef void (*MdsReqFn)(struct Mds *d, struct GPhoneReq *req);

extern const struct MdsMap mds_reqMap[] __asm__("d_083b3440");
extern const struct MdsMap mds_cmdMap[] __asm__("d_083b32d8");
extern const struct MdsMap mds_cmd2Map[] __asm__("d_083b32c8");
extern const struct MdsMap mds_cmd3Map[] __asm__("d_083b32b8");
extern const struct MdsUrc mds_urcs[] __asm__("d_083b3460");
extern const char s_mds_ok[] __asm__("d_08356d4c");
extern const char s_mds_error[] __asm__("d_08356d20");
extern const char s_mds_noCarrier[] __asm__("d_08357204");
extern const char s_mds_noDialtone[] __asm__("d_08357210");
extern const char s_mds_ping[] __asm__("d_0835721c");
extern const char s_mds_wake[] __asm__("d_08356e8c");
extern const char s_mds_at[] __asm__("d_08356e28");

int Mds_MapLookup(int key, const struct MdsMap *m) __asm__("FUN_08178820");
void Mds_UrcOk(struct Mds *h, char **line, int *status) __asm__("FUN_0817b900");
void Mds_UrcError(struct Mds *h, char **line, int *status) __asm__("FUN_0817ba14");
void GPhoneSms_ParseCmtPdu(struct GPhoneSms *s, char **line, int *status) __asm__("FUN_081a7320");
int pdu_InitString(void *pdu, const char *str, int flag) __asm__("FUN_08159bcc");
void GPhoneInfo_Parse(void *p, char **line, int *status) __asm__("FUN_081a5e30");
int GPhoneSs_IsDial(const char *s) __asm__("FUN_081a5198");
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
int Mds_Process(struct Mds *d, struct GPhoneReq *req) __asm__("FUN_0817ca1c");

static void Mds_HandleReq(struct Mds *d, struct GPhoneReq *req)
{
    MdsReqFn fn;

    if (req->id != 0) {
        fn = (MdsReqFn)Mds_MapLookup(req->code, mds_reqMap);
        if (fn != 0)
            fn(d, req);
        else if (Mds_MapLookup(req->code, mds_cmdMap) != 0) {
            if (d->req.id == 0) {
                StarRec_PAL_memset(d->reqData, 0, sizeof d->reqData);
                memcpy(&d->req, req, sizeof d->req);
                req->id = 0;
            }
        } else if (Mds_MapLookup(req->code, mds_cmd2Map) != 0) {
            if (d->req2.id == 0) {
                StarRec_PAL_memset(d->req2Data, 0, sizeof d->req2Data);
                memcpy(&d->req2, req, sizeof d->req2);
                req->id = 0;
            }
        } else if (Mds_MapLookup(req->code, mds_cmd3Map) != 0) {
            if (d->req3.id == 0) {
                StarRec_PAL_memset(d->req3Data, 0, sizeof d->req3Data);
                memcpy(&d->req3, req, sizeof d->req3);
                req->id = 0;
            }
        } else
            GPhoneSrv_Dispatch(d->srv, req, 2, 0);
    }
    if (d->req.id != 0) {
        fn = (MdsReqFn)Mds_MapLookup(d->req.code, mds_cmdMap);
        if (fn != 0) {
            int s = GPhoneSrv_GetSimState(d->srv);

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
        fn = (MdsReqFn)Mds_MapLookup(d->req2.code, mds_cmd2Map);
        if (fn != 0) {
            int s = GPhoneSrv_GetSimState(d->srv);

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
        fn = (MdsReqFn)Mds_MapLookup(d->req3.code, mds_cmd3Map);
        if (fn != 0) {
            int s = GPhoneSrv_GetSimState(d->srv);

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

static void Mds_FindUrc(char **p, MdsUrcFn *handler)
{
    int status;
    const struct MdsUrc *t;
    int i;

    *handler = 0;
    status = 1;
    t = mds_urcs;
    i = 0;
    while (t[i].prefix != 0 && t[i].handler != 0) {
        if (GPhoneParse_Literal(p, &status, t[i].prefix) != 0) {
            *handler = t[i].handler;
            break;
        }
        i++;
    }
}

static void Mds_HandleInfo(struct Mds *d, char **p, int *st)
{
    unsigned short *n = (unsigned short *)d->reqData;
    struct GPhoneReq *r = &d->req;
    struct MdsMsg m;
    char text[0x81];
    void *ptr;
    struct MdsPdu *e;

    memset(&m, 0, sizeof m);
    memset(text, 0, sizeof text);
    if (d->urc != 0 || GPhoneJob_GetState(d->job) != 3) {
        d->urc = 0;
        GPhoneSms_ParseCmtPdu((struct GPhoneSms *)d->sms, p, st);
    } else {
        switch ((enum MdsCode)r->code) {
        case 45:
            StarRec_PAL_strncpy(text, *p, sizeof text);
            GPhoneSrv_SendData(d->srv, 10, (ptr = text, &ptr), sizeof text);
        case 46:
        case 48:
        case 49:
        case 51:
            GPhoneInfo_Parse(d->info, p, st);
            break;
        case 54:
        case 56:
            e = r->u.sms.pdus;
            pdu_InitString(e->pdu, *p, e->type > 1);
            break;
        case 55:
        case 57:
            if (*n < r->u.sms.count) {
                e = &r->u.sms.pdus[(*n)++];
                pdu_InitString(e->pdu, *p, e->type > 1);
            }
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
            d->vr = 0;
            break;
        default:
            *st = 2;
        }
    }
}

static void Mds_HandleLine(struct Mds *d, char *line)
{
    char *p = line;
    MdsUrcFn handler;
    int st = 1;

    Mds_FindUrc(&p, &handler);
    if (handler != 0) {
        GPhoneParse_Skip(&p, &st);
        handler(d, &p, &st);
    } else if (GPhoneSrv_GetSimState(d->srv) == 1)
        return;
    else if (GPhoneJob_GetState(d->job) == 3 && d->req.code == 26)
        return;
    else
        Mds_HandleInfo(d, &p, &st);
    if (st != 1)
        GPhoneInd_AtStart(d->ind);
}

static void Mds_ReadLines(struct Mds *d)
{
    char *line;
    int len;
    int rc;
    struct GPhoneReq *r;
    char *data;
    int st;
    unsigned int n;

    line = 0;
    len = 0;
    r = &d->req3;
    data = d->req3Data;
    st = 1;

    do {
        if (d->req2.id == 0) {
            rc = GPhoneSrv_ReadLine(d->srv, &line, &len, d->ch);
            if (line != 0)
                Mds_HandleLine(d, line);
        } else if (d->req3.id == 0)
            rc = 0;
        else {
            {
                rc = GPhoneSrv_ReadLine(d->srv, &line, &len, d->ch);
                if (line != 0) {
                    n = r->u.buf.pos;
                    while (line[n] != 0) {
                        r->u.buf.data[n] = line[n];
                        n++;
                        if (n + 2 > (int)r->arg)
                            break;
                    }
                    r->u.buf.data[n++] = 13;
                    r->u.buf.data[n++] = 10;
                    r->u.buf.data[n] = 0;
                    r->u.buf.pos = n;
                    if (StarRec_PAL_strncmp(line, s_mds_ok, 3) == 0)
                        Mds_UrcOk(d, &line, &st);
                    else if (StarRec_PAL_strncmp(line, s_mds_error, 6) == 0
                             || StarRec_PAL_strncmp(line, s_mds_noCarrier, 11) == 0
                             || StarRec_PAL_strncmp(line, s_mds_noDialtone, 11) == 0)
                        Mds_UrcError(d, &line, &st);
                    GPhoneSrv_Complete(d->srv, r, data);
                }
            }
        }
        if (d->req3.id != 0 && r->u.buf.pos == 0) {
            r->u.buf.pos = GPhoneSrv_Read(d->srv, r->u.buf.data, (int)r->arg, d->ch2);
            if (r->u.buf.pos != 0) {
                if (d->dataState == 3)
                    GPhoneSrv_Complete(d->srv, r, data);
                else
                    GPhoneSrv_Dispatch(d->srv, r, 3, 0);
            }
        }
    } while (rc > 0);
}

static void Mds_Poll3(struct Mds *d)
{
    struct GPhoneJob *job;

    GPhoneTask_GetCurrent(d->task3, &job);
    if (job != 0)
        GPhoneTask_Restart(d->task3, job);
    GPhoneTask_GetNext(d->task3, &job);
}

static void Mds_Poll(struct Mds *d)
{
    struct GPhoneJob *job;
    const char *id = 0;

    GPhoneTask_GetCurrent(d->task, &job);
    if (job != 0 && GPhoneJob_GetState(job) == 4) {
        const char *ping;

        d->retries++;
        ping = s_mds_ping;
        GPhoneSrv_SendData(d->srv, 15, &ping, 14);
        if (GPhoneJob_GetState(d->job2) == 4)
            GPhoneSrv_Write(d->srv, s_mds_wake, d->ch);
        GPhoneJob_Finish(job, 2, 100);
        if (d->retries > 9)
            GPhoneSrv_SetSimState(d->srv, 6);
        else if (GPhoneJob_GetState(d->job2) == 0)
            GPhoneJob_Start(d->job2, s_mds_at, 5000, 0, 2000, 0, 0);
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
            GPhoneSrv_AddLine(d->srv, (const char *)d->req.arg, &d->line);
            *(int *)d->reqData = d->line;
            if (d->req.arg != 0 && GPhoneSs_IsDial((const char *)d->req.arg) != 0)
                d->vr = 1;
        }
    }
    Mds_Poll3(d);
}

int Mds_Process(struct Mds *d, struct GPhoneReq *req)
{
    int ret = 0;

    if (d == 0)
        return -9999;
    if (!d->open)
        ret = -100;
    else {
        Mds_HandleReq(d, req);
        Mds_ReadLines(d);
        if (d->busy == 0)
            Mds_Poll(d);
    }
    return ret;
}
