/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;
struct GPhoneJob;

struct GPhoneReq {
    int id;
    int code;
    int arg;
    int result;
    void *buf;
    char pad14[0x4c - 0x14];
};

struct AC75 {
    unsigned int open : 1;
    unsigned int wait : 1;
    unsigned int vr : 1;
    unsigned int : 29;
    char f04[0x18 - 0x04];
    void *srv;
    int ch;
    int ch2;
    int ch3;
    struct GPhoneReq req;
    struct GPhoneReq req2;
    char reqData[0xfc - 0xc0];
    char req2Data[0x138 - 0xfc];
    struct GPhoneReq req3;
    char req3Data[0x1c0 - 0x184];
    struct GPhoneReq req4;
    char req4Data[0x248 - 0x20c];
    char f248[0x24c - 0x248];
    unsigned int dataState;
    char f250[0x258 - 0x250];
    int mode;
    char f25c[0x284 - 0x25c];
    char task[0x2a0 - 0x284];
    char task2[0x66c - 0x2a0];
    char job[0xaf8 - 0x66c];
    char task3[0xb98 - 0xaf8];
    int line;
    char job2[0xbbc - 0xb9c];
    char job3[0xbdc - 0xbbc];
    unsigned int retries;
    unsigned int retries2;
    struct GPhoneReq req5;
};

enum AC75Code {
    AC75_CODE_DIAL = 10
};

typedef void (*AC75ReqFn)(struct AC75 *d, struct GPhoneReq *req);

extern const char ac75_reqMap[] __asm__("d_083b286c");
extern const char ac75_cmdMap[] __asm__("d_083b2744");
extern const char ac75_cmd2Map[] __asm__("d_083b268c");
extern const char ac75_cmd3Map[] __asm__("d_083b267c");
extern const char ac75_cmd4Map[] __asm__("d_083b266c");
extern const char s_ac75_ping[] __asm__("d_08355d48");
extern const char s_ac75_wake[] __asm__("d_08355810");
extern const char s_ac75_at[] __asm__("d_08355518");

int GPhoneTable_Lookup(int key, const char *tab) __asm__("FUN_08168110");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
void *memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08047040");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhoneSrv_GetSimState(struct GPhoneSrv *d) __asm__("FUN_0815b3aa");
int GPhoneSrv_ReadLine(struct GPhoneSrv *d, char **line, int *len, int ch) __asm__("FUN_0815b488");
int AC75_HandleLine(struct AC75 *d, char *line, int ch) __asm__("FUN_0816e034");
int GPhoneSrv_Read(struct GPhoneSrv *d, void *buf, int len, int ch) __asm__("FUN_0815b470");
int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, void *p) __asm__("FUN_0815b8ec");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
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
int GPhoneSs_IsDial(const char *s) __asm__("FUN_081a5198");
int GPhoneSrv_SetParam7(struct GPhoneSrv *s, unsigned int v) __asm__("FUN_0815ae9c");
int AC75_Process(struct AC75 *d, struct GPhoneReq *req) __asm__("FUN_0816ec04");

static void AC75_HandleReq(struct AC75 *d, struct GPhoneReq *req)
{
    AC75ReqFn fn;
    int s = GPhoneSrv_GetSimState(d->srv);

    if (req->id != 0) {
        fn = (AC75ReqFn)GPhoneTable_Lookup(req->code, ac75_reqMap);
        if (fn != 0)
            fn(d, req);
        else if (GPhoneTable_Lookup(req->code, ac75_cmdMap) != 0) {
            if (d->req.id == 0) {
                StarRec_PAL_memset(d->reqData, 0, sizeof d->reqData);
                memcpy(&d->req, req, sizeof d->req);
                req->id = 0;
            }
        } else if (GPhoneTable_Lookup(req->code, ac75_cmd2Map) != 0) {
            if (req->code == 53) {
                if (d->req5.id == 0) {
                    memcpy(&d->req5, req, sizeof d->req5);
                    req->id = 0;
                }
            } else if (d->req2.id == 0) {
                StarRec_PAL_memset(d->req2Data, 0, sizeof d->req2Data);
                memcpy(&d->req2, req, sizeof d->req2);
                req->id = 0;
            }
        } else if (GPhoneTable_Lookup(req->code, ac75_cmd3Map) != 0) {
            if (d->req3.id == 0) {
                StarRec_PAL_memset(d->req3Data, 0, sizeof d->req3Data);
                memcpy(&d->req3, req, sizeof d->req3);
                req->id = 0;
            }
        } else if (GPhoneTable_Lookup(req->code, ac75_cmd4Map) != 0) {
            if (d->req4.id == 0) {
                StarRec_PAL_memset(d->req4Data, 0, sizeof d->req4Data);
                memcpy(&d->req4, req, sizeof d->req4);
                req->id = 0;
            }
        } else
            GPhoneSrv_Dispatch(d->srv, req, 2, 0);
    }
    if (d->req.id != 0) {
        fn = (AC75ReqFn)GPhoneTable_Lookup(d->req.code, ac75_cmdMap);
        if (fn != 0) {
            switch (s) {
            case 1:
            case 2:
            case 4:
                break;
            case 5:
                fn(d, &d->req);
                break;
            default:
                GPhoneSrv_Dispatch(d->srv, &d->req, 3, 0);
            }
        } else
            GPhoneSrv_Dispatch(d->srv, &d->req, 2, 0);
    }
    if (d->req2.id != 0) {
        fn = (AC75ReqFn)GPhoneTable_Lookup(d->req2.code, ac75_cmd2Map);
        if (fn != 0) {
            switch (s) {
            case 1:
            case 2:
            case 4:
                break;
            case 5:
                fn(d, &d->req2);
                break;
            default:
                GPhoneSrv_Dispatch(d->srv, &d->req2, 3, 0);
            }
        } else
            GPhoneSrv_Dispatch(d->srv, &d->req2, 2, 0);
    }
    if (d->req5.id != 0) {
        fn = (AC75ReqFn)GPhoneTable_Lookup(d->req5.code, ac75_cmd2Map);
        if (fn != 0) {
            switch (s) {
            case 1:
            case 2:
            case 4:
                break;
            case 5:
                fn(d, &d->req5);
                break;
            default:
                GPhoneSrv_Dispatch(d->srv, &d->req5, 3, 0);
            }
        } else
            GPhoneSrv_Dispatch(d->srv, &d->req5, 2, 0);
    }
    if (d->req3.id != 0) {
        fn = (AC75ReqFn)GPhoneTable_Lookup(d->req3.code, ac75_cmd3Map);
        if (fn != 0) {
            int t = GPhoneSrv_GetSimState(d->srv);

            if (t == 1)
                ;
            else if (t == 5)
                fn(d, &d->req3);
            else
                GPhoneSrv_Dispatch(d->srv, &d->req3, 3, 0);
        } else
            GPhoneSrv_Dispatch(d->srv, &d->req3, 2, 0);
    }
    if (d->req4.id != 0) {
        fn = (AC75ReqFn)GPhoneTable_Lookup(d->req4.code, ac75_cmd4Map);
        if (fn != 0) {
            int t = GPhoneSrv_GetSimState(d->srv);

            if (t == 1)
                ;
            else if (t == 5)
                fn(d, &d->req4);
            else
                GPhoneSrv_Dispatch(d->srv, &d->req4, 3, 0);
        } else
            GPhoneSrv_Dispatch(d->srv, &d->req4, 2, 0);
    }
}

static void AC75_ReadLines(struct AC75 *d)
{
    char *line;
    int len;
    char *line2;
    int len2;
    int rc, rc2;
    struct GPhoneReq *r;
    char *data;

    line = 0;
    line2 = 0;
    len = 0;
    len2 = 0;
    r = &d->req4;
    data = d->req4Data;

    do {
        rc = GPhoneSrv_ReadLine(d->srv, &line, &len, d->ch);
        if (line != 0)
            AC75_HandleLine(d, line, d->ch);
        rc2 = GPhoneSrv_ReadLine(d->srv, &line2, &len2, d->ch2);
        if (line2 != 0)
            AC75_HandleLine(d, line2, d->ch2);
        if (d->req4.id != 0) {
            r->result = GPhoneSrv_Read(d->srv, r->buf, r->arg, d->ch3);
            if (r->result != 0) {
                if (d->dataState - 2 < 2)
                    GPhoneSrv_Complete(d->srv, r, data);
                else
                    GPhoneSrv_Dispatch(d->srv, r, 3, 0);
            }
        }
    } while (rc2 > 0 || rc > 0);
}

static void AC75_Poll3(struct AC75 *d)
{
    struct GPhoneJob *job;

    GPhoneTask_GetCurrent(d->task3, &job);
    if (job != 0)
        GPhoneTask_Restart(d->task3, job);
    GPhoneTask_GetNext(d->task3, &job);
}

static void AC75_Poll(struct AC75 *d)
{
    struct GPhoneJob *job;
    const char *id;
    void *ping[1];

    GPhoneTask_GetCurrent(d->task, &job);
    if (job != 0 && GPhoneJob_GetState(job) == 4) {
        d->retries++;
        GPhoneSrv_SendData(d->srv, 15, (ping[0] = (void *)s_ac75_ping, ping), 14);
        if (GPhoneJob_GetState(d->job2) == 4)
            GPhoneSrv_Write(d->srv, s_ac75_wake, d->ch);
        GPhoneJob_Finish(job, 2, 100);
        if (d->retries > 9)
            GPhoneSrv_SetSimState(d->srv, 6);
        else if (d->retries > 2 && d->mode != 0 && (d->mode != 1 || GPhoneSrv_GetSimState(d->srv) == 2)) {
            GPhoneSrv_SetSimState(d->srv, 3);
            d->retries = 3;
        } else if (GPhoneSrv_GetSimState(d->srv) == 3)
            d->retries = 3;
        else if (GPhoneJob_GetState(d->job2) == 0)
            GPhoneJob_Start(d->job2, s_ac75_at, 5000, 0, 2000, 0, 0);
        else
            GPhoneJob_Trigger(d->job2);
        GPhoneSrv_FlushChannel(d->srv, d->ch);
    }
    GPhoneTask_GetNext(d->task, &job);
    if (job != 0) {
        id = GPhoneJob_GetId(job);
        if (id != 0) {
            if (GPhoneSrv_GetSimState(d->srv) != 3)
                GPhoneSrv_Write(d->srv, id, d->ch);
        } else
            GPhoneJob_Finish(job, 0, 0);
        if (GPhoneJob_GetState(d->job) == 3) {
            switch ((enum AC75Code)d->req.code) {
            case 10:
                if (d->line == 0) {
                    GPhoneSrv_AddLine(d->srv, (const char *)d->req.arg, &d->line);
                    *(int *)d->reqData = d->line;
                    if (d->req.arg != 0 && GPhoneSs_IsDial((const char *)d->req.arg) != 0)
                        d->vr = 1;
                }
                break;
            case 9:
                GPhoneSrv_SetParam7(d->srv, 1);
                break;
            case 44:
                GPhoneSrv_SetSimState(d->srv, 2);
                break;
            }
        }
    }
    GPhoneTask_GetCurrent(d->task2, &job);
    if (job != 0 && GPhoneJob_GetState(job) == 4) {
        d->retries2++;
        ping[0] = (void *)s_ac75_ping;
        GPhoneSrv_SendData(d->srv, 15, ping, 14);
        if (GPhoneJob_GetState(d->job3) == 4)
            GPhoneSrv_Write(d->srv, s_ac75_wake, d->ch2);
        GPhoneJob_Finish(job, 2, 100);
        if (d->retries2 > 9)
            GPhoneSrv_SetSimState(d->srv, 6);
        else if (d->retries2 > 2 && d->mode != 0 && (d->mode != 1 || GPhoneSrv_GetSimState(d->srv) == 2)) {
            GPhoneSrv_SetSimState(d->srv, 3);
            d->retries2 = 3;
        } else if (GPhoneSrv_GetSimState(d->srv) == 3)
            d->retries2 = 3;
        else if (GPhoneJob_GetState(d->job3) == 0)
            GPhoneJob_Start(d->job3, s_ac75_at, 5000, 0, 2000, 0, 0);
        else
            GPhoneJob_Trigger(d->job3);
        GPhoneSrv_FlushChannel(d->srv, d->ch2);
    }
    GPhoneTask_GetNext(d->task2, &job);
    if (job != 0) {
        id = GPhoneJob_GetId(job);
        if (id != 0) {
            if (GPhoneSrv_GetSimState(d->srv) != 3)
                GPhoneSrv_Write(d->srv, id, d->ch2);
        } else
            GPhoneJob_Finish(job, 0, 0);
    }
    AC75_Poll3(d);
}

int AC75_Process(struct AC75 *d, struct GPhoneReq *req)
{
    int ret = 0;

    if (d == 0)
        return -9999;
    if (!d->open)
        ret = -100;
    else {
        AC75_HandleReq(d, req);
        AC75_ReadLines(d);
        AC75_Poll(d);
    }
    return ret;
}
