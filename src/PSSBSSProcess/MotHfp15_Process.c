/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;
struct GPhoneJob;

struct GPhoneReq {
    int id;
    int code;
    void *arg;
    char pad0c[0x4c - 0x0c];
};

struct MotHfp15 {
    unsigned int open : 1;
    unsigned int wait : 1;
    unsigned int vr : 1;
    unsigned int : 29;
    struct GPhoneSrv *srv;
    int ch;
    struct GPhoneReq req;
    char reqData[0x94 - 0x58];
    unsigned char flags[0xa0 - 0x94];
    char task[0x24c - 0xa0];
    char job[0x330 - 0x24c];
    int line;
    char f334[0x33c - 0x334];
    char job2[0x35c - 0x33c];
    unsigned int retries;
    char f360[0x39c - 0x360];
    void (*urc)(struct MotHfp15 *d, char **line, int *status);
    char f3a0[0x450 - 0x3a0];
    char ind[0x9e4 - 0x450];
    char info[0xa34 - 0x9e4];
};

struct MotHfp15Map {
    int key;
    int val;
};

struct MotHfp15Urc {
    const char *prefix;
    void (*handler)(struct MotHfp15 *d, char **line, int *status);
};

typedef void (*MotHfp15ReqFn)(struct MotHfp15 *d, struct GPhoneReq *req);

extern const struct MotHfp15Map mothfp15_reqMap[] __asm__("d_083b4e50");
extern const struct MotHfp15Map mothfp15_cmdMap[] __asm__("d_083b4d88");
extern const struct MotHfp15Urc mothfp15_urcs[] __asm__("d_083b4e70");
extern const char s_mothfp15_ping[] __asm__("d_083592dc");
extern const char s_mothfp15_wake[] __asm__("d_0835900c");
extern const char s_mothfp15_at[] __asm__("d_08359010");

int MotHfp15_MapLookup(int key, const struct MotHfp15Map *m) __asm__("FUN_08192f98");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
void *memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08047040");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhoneSrv_GetSimState(struct GPhoneSrv *d) __asm__("FUN_0815b3aa");
int GPhoneSrv_ReadLine(struct GPhoneSrv *d, char **line, int *len, int ch) __asm__("FUN_0815b488");
int GPhoneParse_Literal(char **p, int *status, const char *s) __asm__("FUN_081639d8");
int GPhoneParse_Skip(char **p, int *status) __asm__("FUN_08163984");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
void GPhoneInfo_Parse(void *p, char **line, int *status) __asm__("FUN_081a5e30");
int GPhoneInd_AtStart(void *p) __asm__("FUN_08167850");
int GPhoneTask_GetCurrent(void *l, struct GPhoneJob **out) __asm__("FUN_08163820");
int GPhoneTask_GetNext(void *l, struct GPhoneJob **out) __asm__("FUN_0816364c");
int GPhoneSrv_SendData(struct GPhoneSrv *d, int type, void *data, int len) __asm__("FUN_0815b2d0");
int GPhoneSrv_Write(struct GPhoneSrv *d, const char *buf, int ch) __asm__("FUN_0815c9bc");
int GPhoneJob_Finish(struct GPhoneJob *j, int result, unsigned int delay) __asm__("FUN_08167340");
int GPhoneSrv_SetSimState(struct GPhoneSrv *s, unsigned int state) __asm__("FUN_0815c694");
int GPhoneJob_Start(void *j, const char *cmd, unsigned int arg, unsigned int delay, unsigned int timeout, void *cb, void *p) __asm__("FUN_081672e4");
int GPhoneJob_Trigger(void *j) __asm__("FUN_08167388");
int GPhoneSrv_FlushChannel(struct GPhoneSrv *d, unsigned int ch) __asm__("FUN_0815b948");
const char *GPhoneJob_GetId(struct GPhoneJob *j) __asm__("FUN_081673e0");
int GPhoneSrv_AddLine(struct GPhoneSrv *d, const char *text, int *out) __asm__("FUN_0815c1c0");

int MotHfp15_Process(struct MotHfp15 *d, struct GPhoneReq *req) __asm__("FUN_081960fc");

static void MotHfp15_HandleReq(struct MotHfp15 *d, struct GPhoneReq *req)
{
    MotHfp15ReqFn fn;

    if (req->id != 0) {
        fn = (MotHfp15ReqFn)MotHfp15_MapLookup(req->code, mothfp15_reqMap);
        if (fn != 0)
            fn(d, req);
        else if (MotHfp15_MapLookup(req->code, mothfp15_cmdMap) != 0) {
            if (d->req.id == 0) {
                StarRec_PAL_memset(d->reqData, 0, sizeof d->reqData);
                memcpy(&d->req, req, sizeof d->req);
                req->id = 0;
            }
        } else
            GPhoneSrv_Dispatch(d->srv, req, 2, 0);
    }
    if (d->req.id != 0) {
        fn = (MotHfp15ReqFn)MotHfp15_MapLookup(d->req.code, mothfp15_cmdMap);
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
}

typedef void (*MotHfp15UrcFn)(struct MotHfp15 *d, char **line, int *status);

static void MotHfp15_FindUrc(char **p, MotHfp15UrcFn *handler)
{
    int status = 1;
    const struct MotHfp15Urc *t = mothfp15_urcs;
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

static void MotHfp15_HandleInfo(struct MotHfp15 *d, char **p, int *st)
{
    struct GPhoneReq *r = &d->req;

    if (GPhoneJob_GetState(d->job) == 3) {
        switch (r->code) {
        case 45:
        case 46:
        case 48:
        case 49:
        case 51:
            GPhoneInfo_Parse(d->info, p, st);
            break;
        default:
            *st = 2;
        }
    } else
        *st = 2;
}

static void MotHfp15_HandleLine(struct MotHfp15 *d, char *line)
{
    char *p = line;
    MotHfp15UrcFn handler;
    int st = 1;

    MotHfp15_FindUrc(&p, &handler);
    if (handler != 0) {
        GPhoneParse_Skip(&p, &st);
        handler(d, &p, &st);
        d->urc = handler;
    } else if (GPhoneSrv_GetSimState(d->srv) == 1)
        return;
    else if (GPhoneJob_GetState(d->job) == 3 && d->req.code == 26)
        return;
    else
        MotHfp15_HandleInfo(d, &p, &st);    if (st != 1)
        GPhoneInd_AtStart(d->ind);
}

static void MotHfp15_ReadLines(struct MotHfp15 *d)
{
    char *line = 0;
    int len = 0;
    int rc;

    do {
        rc = GPhoneSrv_ReadLine(d->srv, &line, &len, d->ch);
        if (line != 0)
            MotHfp15_HandleLine(d, line);
    } while (rc > 0);
}

static void MotHfp15_Poll(struct MotHfp15 *d)
{
    struct GPhoneJob *job;
    const char *id = 0;

    GPhoneTask_GetCurrent(d->task, &job);
    if (job != 0 && GPhoneJob_GetState(job) == 4) {
        const char *ping;

        d->retries++;
        ping = s_mothfp15_ping;
        GPhoneSrv_SendData(d->srv, 15, &ping, 14);
        if (GPhoneJob_GetState(d->job2) == 4)
            GPhoneSrv_Write(d->srv, s_mothfp15_wake, d->ch);
        GPhoneJob_Finish(job, 2, 100);
        if (d->retries > 9)
            GPhoneSrv_SetSimState(d->srv, 6);
        else if (GPhoneJob_GetState(d->job2) == 0)
            GPhoneJob_Start(d->job2, s_mothfp15_at, 5000, 0, 2000, 0, 0);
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
        }
    }
}

int MotHfp15_Process(struct MotHfp15 *d, struct GPhoneReq *req)
{
    int ret = 0;

    if (d == 0)
        return -9999;
    if (!d->open)
        ret = -100;
    else {
        MotHfp15_HandleReq(d, req);
        MotHfp15_ReadLines(d);
        MotHfp15_Poll(d);
    }
    return ret;
}
