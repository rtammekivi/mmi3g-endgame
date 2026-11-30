/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;
struct GPhoneJob;

struct GPhoneReq {
    int id;
    int code;
    void *arg;
    char pad0c[0x4c - 0x0c];
};

struct MotV3Hfp {
    unsigned int open : 1;
    unsigned int wait : 1;
    unsigned int vr : 1;
    unsigned int : 29;
    struct GPhoneSrv *srv;
    int ch;
    struct GPhoneReq req;
    char reqData[0x94 - 0x58];
    unsigned char flags[0x9c - 0x94];
    char task[0x248 - 0x9c];
    char job[0x2cc - 0x248];
    int line;
    char f2d0[0x2d8 - 0x2d0];
    char job2[0x2f8 - 0x2d8];
    unsigned int retries;
    char f2fc[0x380 - 0x2fc];
    char ind[0x790 - 0x380];
    char info[0x7e0 - 0x790];
};

struct MotV3HfpMap {
    int key;
    int val;
};

struct MotV3HfpUrc {
    const char *prefix;
    void (*handler)(struct MotV3Hfp *d, char **line, int *status);
};

typedef void (*MotV3HfpReqFn)(struct MotV3Hfp *d, struct GPhoneReq *req);

extern const struct MotV3HfpMap motv3hfp_reqMap[] __asm__("d_083b4a70");
extern const struct MotV3HfpMap motv3hfp_cmdMap[] __asm__("d_083b49d8");
extern const struct MotV3HfpUrc motv3hfp_urcs[] __asm__("d_083b4a90");
extern const char s_motv3hfp_ping[] __asm__("d_08358a8c");
extern const char s_motv3hfp_wake[] __asm__("d_08358828");
extern const char s_motv3hfp_at[] __asm__("d_08358a9c");

int MotV3Hfp_MapLookup(int key, const struct MotV3HfpMap *m) __asm__("FUN_0818e00c");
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

int GPhoneSrv_SetParam7(struct GPhoneSrv *s, unsigned int v) __asm__("FUN_0815ae9c");
int MotV3Hfp_Process(struct MotV3Hfp *d, struct GPhoneReq *req) __asm__("FUN_08190394");

static void MotV3Hfp_HandleReq(struct MotV3Hfp *d, struct GPhoneReq *req)
{
    MotV3HfpReqFn fn;

    if (req->id != 0) {
        fn = (MotV3HfpReqFn)MotV3Hfp_MapLookup(req->code, motv3hfp_reqMap);
        if (fn != 0)
            fn(d, req);
        else if (MotV3Hfp_MapLookup(req->code, motv3hfp_cmdMap) != 0) {
            if (d->req.id == 0) {
                StarRec_PAL_memset(d->reqData, 0, sizeof d->reqData);
                memcpy(&d->req, req, sizeof d->req);
                req->id = 0;
            }
        } else
            GPhoneSrv_Dispatch(d->srv, req, 2, 0);
    }
    if (d->req.id != 0) {
        fn = (MotV3HfpReqFn)MotV3Hfp_MapLookup(d->req.code, motv3hfp_cmdMap);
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

typedef void (*MotV3HfpUrcFn)(struct MotV3Hfp *d, char **line, int *status);

static void MotV3Hfp_FindUrc(char **p, MotV3HfpUrcFn *handler)
{
    int status = 1;
    const struct MotV3HfpUrc *t = motv3hfp_urcs;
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

static void MotV3Hfp_HandleInfo(struct MotV3Hfp *d, char **p, int *st)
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

static void MotV3Hfp_HandleLine(struct MotV3Hfp *d, char *line)
{
    char *p = line;
    MotV3HfpUrcFn handler;
    int st = 1;

    MotV3Hfp_FindUrc(&p, &handler);
    if (handler != 0) {
        GPhoneParse_Skip(&p, &st);
        handler(d, &p, &st);
    } else if (GPhoneSrv_GetSimState(d->srv) == 1)
        return;
    else if (GPhoneJob_GetState(d->job) == 3 && d->req.code == 26)
        return;
    else
        MotV3Hfp_HandleInfo(d, &p, &st);    if (st != 1)
        GPhoneInd_AtStart(d->ind);
}

static void MotV3Hfp_ReadLines(struct MotV3Hfp *d)
{
    char *line = 0;
    int len = 0;
    int rc;

    do {
        rc = GPhoneSrv_ReadLine(d->srv, &line, &len, d->ch);
        if (line != 0)
            MotV3Hfp_HandleLine(d, line);
    } while (rc > 0);
}

static void MotV3Hfp_Poll(struct MotV3Hfp *d)
{
    struct GPhoneJob *job;
    const char *id = 0;

    GPhoneTask_GetCurrent(d->task, &job);
    if (job != 0 && GPhoneJob_GetState(job) == 4) {
        const char *ping;

        d->retries++;
        ping = s_motv3hfp_ping;
        GPhoneSrv_SendData(d->srv, 15, &ping, 14);
        if (GPhoneJob_GetState(d->job2) == 4)
            GPhoneSrv_Write(d->srv, s_motv3hfp_wake, d->ch);
        GPhoneJob_Finish(job, 2, 100);
        if (d->retries > 9)
            GPhoneSrv_SetSimState(d->srv, 6);
        else if (GPhoneJob_GetState(d->job2) == 0)
            GPhoneJob_Start(d->job2, s_motv3hfp_at, 5000, 0, 2000, 0, 0);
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
        if (GPhoneJob_GetState(d->job) == 3) {
            switch (d->req.code) {
            case 10:
                if (d->line == 0) {
                    GPhoneSrv_AddLine(d->srv, (const char *)d->req.arg, &d->line);
                    *(int *)d->reqData = d->line;
                }
                break;
            case 9:
                GPhoneSrv_SetParam7(d->srv, 1);
                break;
            }
        }
    }
}

int MotV3Hfp_Process(struct MotV3Hfp *d, struct GPhoneReq *req)
{
    int ret = 0;

    if (d == 0)
        return -9999;
    if (!d->open)
        ret = -100;
    else {
        MotV3Hfp_HandleReq(d, req);
        MotV3Hfp_ReadLines(d);
        MotV3Hfp_Poll(d);
    }
    return ret;
}
