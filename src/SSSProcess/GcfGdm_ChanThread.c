/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gcfgdm.h"

typedef struct {
    char *str;
} dynstring_t;

struct GdmChan {
    int f0;
    int f4;
    int f8;
    int f12;
    struct GdmData *ctx;
};

struct GdmDisp {
    int f0;
    int (*fn)(struct GdmDisp *disp, const char *msg);
};

struct GcfHdr {
    int type;
    unsigned int cmd;
    int id;
    char **from;
    char **to;
};

enum GdmCmd {
    GDM_CMD_CALL,
    GDM_CMD_END,
    GDM_CMD_SEND,
    GDM_CMD_RESET,
    GDM_CMD_LAST_CALL,
    GDM_CMD_NONE
};

enum GdmError {
    GDM_ERROR_NONE
};

struct GdmPending {
    int id;
    char *name;
    int timeout;
    struct GdmPending *next;
};

struct GdmHandler {
    int id;
    const char *name;
    int (*fn)(struct GdmChan *c, char *msg, struct GcfHdr *hdr);
};

struct MsgQueueStatus {
    int count;
    int f4;
    int size;
};

int GCFParse_ParseHeader(void *parser, const char *text, struct GcfHdr **result);
int GCFParse_FreeGCFStruct(void *parser, struct GcfHdr *msg);
unsigned int StarRec_PAL_strlen(const char *s);
int StarRec_PAL_strcmp(const char *a, const char *b);
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n);
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n);
void *internStarRec_PAL_malloc(unsigned int n);
void internStarRec_PAL_free(void *p);
int MsgQueue_GetStatus(void *queue, struct MsgQueueStatus *st);
int MsgQueue_SendMsg(void *queue, const char *msg, int prio);
int MsgQueue_ReceiveMsg(void *queue, char **msg);
int MsgQueue_ReceiveMsg_by_Prio(void *queue, char **msg, int prio);
int dynstring_init(dynstring_t **ds);
int dynstring_append(dynstring_t *ds, const char *fmt, ...);
int dynstring_reset(dynstring_t *ds);
int dynstring_deInit(dynstring_t **ds);
int GcfGdmData_GetQueue(struct GdmData *d, void **out) __asm__("FUN_0804e610");
int GcfGdmData_GetReplyQueue(struct GdmData *d, void **out) __asm__("FUN_0804e6b4");
int GcfGdmData_SetMode(struct GdmData *d, int v) __asm__("FUN_0804e7c4");
int GcfGdmData_GetMode(struct GdmData *d, unsigned int *out) __asm__("FUN_0804e804");
int GcfGdmData_GetF44(struct GdmData *d, struct GdmDisp **out) __asm__("FUN_0804e89c");
int GcfGdmData_GetF52(struct GdmData *d, void **out) __asm__("FUN_0804e9fc");
int GcfGdmData_GetHandle(struct GdmData *d, void **out) __asm__("FUN_0804ebf8");
int GcfGdmData_GetName(struct GdmData *d, char ***out) __asm__("FUN_0804efa0");
int GcfGdmData_GetF68(struct GdmData *d, struct GdmPending **out) __asm__("FUN_0804f0a8");
int GcfGdmData_SetF72(struct GdmData *d, int v) __asm__("FUN_0804f104");
int GcfGdmData_GetF72(struct GdmData *d, int *out) __asm__("FUN_0804f148");
int GcfGdmData_SetCalls(struct GdmData *d, struct GdmHandler *calls) __asm__("FUN_0804f198");
int GcfGdmData_GetCalls(struct GdmData *d, struct GdmHandler **out) __asm__("FUN_0804f20c");
int GcfGdmData_GetCallId(struct GdmData *d, const char *name, int *id) __asm__("FUN_0804f25c");
void GcfGdm_Reset(struct GdmChan *c) __asm__("FUN_0804c298");
void GcfGdm_AddPending(struct GdmChan *c, char *text, int timeout) __asm__("FUN_0804c350");
int GcfGdm_SetStateName(struct GdmChan *c, const char *state) __asm__("FUN_0804c488");
int GcfGdm_ReportError(struct GdmChan *c, int src, int code) __asm__("FUN_0804c568");
int GcfGdm_Send(struct GdmChan *c, char *msg) __asm__("FUN_0804e340");
int GcfGdm_SendError(struct GdmChan *c, int src, int code, int *result) __asm__("FUN_0804e3a0");
int GcfGdm_Error(struct GdmChan *c, const char *msg) __asm__("FUN_0804e50c");
int GDM_BuildCommand(void *g, char *from, char **out, enum GdmCmd *kind, int *slot, int *timeout) __asm__("FUN_08050e04");
int GDM_ParseResult(void *g, const char *msg, int *id) __asm__("FUN_08050f74");
int GDM_CheckList(void *g, int id) __asm__("FUN_0805133c");
int GDM_IsComplete(void *g, char *name, int *out) __asm__("FUN_08051380");
int GDM_FreeMsg(char **msg) __asm__("FUN_080513e8");
int GDM_GetBuffers(void *g, int *src, enum GdmError *code) __asm__("FUN_0805141c");

extern struct GdmHandler gdm_handlers[] __asm__("d_0817f568");
extern const char str_REGF[] __asm__("s_0811be3c");
extern const char str_OK[] __asm__("s_0811be4c");
extern const char str_INTERNAL_[] __asm__("s_0811be6c");
extern const char str_stateInit[] __asm__("s_0811be78");
extern const char str_stateInitDone[] __asm__("s_0811be90");
extern const char str_sendRack[] __asm__("s_0811beac");
extern const char fmt_ctrlRack[] __asm__("s_0811bec0");
extern const char fmt_callTimeout[] __asm__("s_0811bed0");
extern const char fmt_abrt[] __asm__("s_0811bf20");
extern const char str_parseFailed[] __asm__("s_0811bf30");
extern const char fmt_invalidResponse[] __asm__("s_0811bf4c");
extern const char fmt_noCall[] __asm__("s_0811bf9c");
extern const char str_timer[] __asm__("s_0811be5c");

static int GcfGdm_Timeouts(struct GdmChan *c)
{
    int done = 0;
    struct GdmPending *p = 0;
    dynstring_t *ds = 0;
    void *handle = 0;
    char **name = 0;
    struct GdmData *d;
    int t;

    if (c == 0) {
        done = 0;
    } else {
        d = c->ctx;
        GcfGdmData_GetHandle(d, &handle);
        GcfGdmData_GetName(d, &name);
        GcfGdmData_GetF68(d, &p);
        for (; p != 0; p = p->next) {
            if (p->id <= -1)
                continue;
            t = p->timeout;
            if (t == -1)
                continue;
            if (t <= 1000)
                p->timeout = 0;
            else
                p->timeout = t - 1000;
            if (p->timeout != 0)
                continue;
            if (dynstring_init(&ds) == 0) {
                if (dynstring_append(ds, fmt_callTimeout, *name, p->id, p->name) == 0)
                    GcfGdm_Error(c, ds->str);
                if (dynstring_reset(ds) == 0 && dynstring_append(ds, fmt_abrt, *name, p->id, p->name) == 0)
                    GcfGdm_Send(c, ds->str);
                dynstring_deInit(&ds);
            }
            if (handle != 0)
                done = GDM_CheckList(handle, p->id) == 0;
            p->id = -1;
            if (p->name != 0) {
                internStarRec_PAL_free(p->name);
                p->name = 0;
            }
        }
    }
    return done;
}

static int GcfGdm_Internal(struct GdmChan *c, char *msg)
{
    void *reply = 0;
    unsigned int mode = 0;
    int ret = 1;
    char *m = 0;
    dynstring_t *ds = 0;
    char **name = 0;
    struct GdmData *d;
    unsigned int n;

    if (c == 0 || msg == 0) {
        ret = 1;
    } else {
        d = c->ctx;
        GcfGdmData_GetReplyQueue(d, &reply);
        GcfGdmData_GetName(d, &name);
        if (StarRec_PAL_strcmp(str_stateInit, msg) == 0) {
            GcfGdmData_GetMode(d, &mode);
            if (mode > 1) {
                GcfGdmData_SetF72(d, 0);
                GcfGdm_Reset(c);
                GcfGdm_SetStateName(c, str_OK);
            }
            n = StarRec_PAL_strlen(str_stateInitDone) + 1;
            m = internStarRec_PAL_malloc(n);
            if (m != 0 && StarRec_PAL_strncpy(m, str_stateInitDone, n) != 0)
                MsgQueue_SendMsg(reply, m, 256);
            ret = 1;
        } else if (StarRec_PAL_strcmp(str_sendRack, msg) == 0) {
            if (dynstring_init(&ds) == 0) {
                if (dynstring_append(ds, fmt_ctrlRack, *name) == 0)
                    GcfGdm_Send(c, ds->str);
                dynstring_deInit(&ds);
            }
        } else if (StarRec_PAL_strcmp(str_timer, msg) == 0) {
            ret = GcfGdm_Timeouts(c) == 1 ? 2 : 1;
        }
    }
    return ret;
}

static int GcfGdm_MatchResponse(struct GdmChan *c, char *msg, int *id)
{
    struct GcfHdr *hdr = 0;
    int matched = 0;
    int found = 0;
    dynstring_t *ds = 0;
    struct GdmPending *p = 0;
    void *parser = 0;
    struct GdmData *d = c->ctx;

    GcfGdmData_GetF52(d, &parser);
    if (GCFParse_ParseHeader(parser, msg, &hdr) != 0) {
        GcfGdm_Error(c, str_parseFailed);
    } else {
        GcfGdmData_GetF68(d, &p);
        for (; p != 0 && !matched; p = p->next) {
            if (p->id == hdr->id) {
                if (StarRec_PAL_strcmp(p->name, *hdr->from) == 0) {
                    *id = p->id;
                    internStarRec_PAL_free(p->name);
                    p->name = 0;
                    p->timeout = 0;
                    p->id = -1;
                    matched = 1;
                } else {
                    matched = 0;
                    if (dynstring_init(&ds) == 0) {
                        if (dynstring_append(ds, fmt_invalidResponse, p->id, p->name, *hdr->from) == 0)
                            GcfGdm_Error(c, ds->str);
                        dynstring_deInit(&ds);
                    }
                }
                found = 1;
            }
        }
        if (found == 0 && dynstring_init(&ds) == 0) {
            if (dynstring_append(ds, fmt_noCall, *hdr->to, hdr->id, *hdr->from, hdr->id) == 0)
                GcfGdm_Error(c, ds->str);
            dynstring_deInit(&ds);
        }
        GCFParse_FreeGCFStruct(parser, hdr);
    }
    return matched;
}

static int GcfGdm_Response(struct GdmChan *c, char *msg)
{
    int ret;
    int src;
    enum GdmError code = GDM_ERROR_NONE;
    void *handle = 0;
    int id = -1;

    if (c == 0 || msg == 0)
        return 2;
    GcfGdmData_GetHandle(c->ctx, &handle);
    ret = 1;
    if (GcfGdm_MatchResponse(c, msg, &id) == 1) {
        if (GDM_ParseResult(handle, msg, &id) != 0) {
            GDM_GetBuffers(handle, &src, &code);
            if (GcfGdm_ReportError(c, src, code) == 1)
                return 2;
        }
        ret = 1;
    }
    return ret;
}

static int GcfGdm_Event(struct GdmChan *c, char *msg)
{
    int ret = 0;
    int code = 0;
    int id = -1;
    int src = 0;
    void *handle = 0;

    if (c == 0 || msg == 0)
        return 2;
    GcfGdmData_GetHandle(c->ctx, &handle);
    ret = GDM_ParseResult(handle, msg, &id);
    if (ret != 0) {
        GDM_GetBuffers(handle, &src, (enum GdmError *)&code);
        if (GcfGdm_ReportError(c, src, code) == 1)
            return 2;
    }
    return 1;
}

static int GcfGdm_Message(struct GdmChan *c, char *msg)
{
    unsigned int mode = 0;
    int id = 0;
    int found = 0;
    int done = 0;
    struct GdmHandler *h = 0;
    int ret = 1;
    struct GcfHdr *hdr = 0;
    void *handle = 0;
    void *parser = 0;
    struct GdmData *d;
    int r;

    if (c == 0 || msg == 0) {
        ret = 1;
    } else {
        d = c->ctx;
        GcfGdmData_GetHandle(d, &handle);
        GcfGdmData_GetF52(d, &parser);
        r = GCFParse_ParseHeader(parser, msg, &hdr);
        if (r != 0) {
            GcfGdm_ReportError(c, 4, r);
        } else {
            switch (hdr->type) {
            case 1:
            case 3:
                GcfGdmData_GetCalls(d, &h);
                GcfGdmData_GetCallId(d, *hdr->to, &id);
                for (; StarRec_PAL_strncmp(str_REGF, h->name, 4) != 0 && found != 1; h++) {
                    if (id == h->id && StarRec_PAL_strcmp(*hdr->to, h->name) == 0) {
                        ret = h->fn(c, msg, hdr);
                        found = 1;
                    }
                }
                break;
            case 2:
                GcfGdmData_GetMode(d, &mode);
                if (mode > 1) {
                    if (GDM_IsComplete(handle, *hdr->from, &done) == 0 && done == 1)
                        GcfGdmData_SetF72(d, 0);
                    if (GcfGdm_Response(c, msg) == 1)
                        ret = 2;
                }
                break;
            case 4:
                GcfGdmData_GetMode(d, &mode);
                if (mode > 1) {
                    if (GcfGdm_Event(c, msg) == 1)
                        ret = 2;
                }
                break;
            case 0:
            case 5:
                ret = 1;
                break;
            }
            GCFParse_FreeGCFStruct(parser, hdr);
        }
    }
    return ret;
}

static int GcfGdm_Run(struct GdmChan *c)
{
    char *msg = 0;
    enum GdmCmd kind = GDM_CMD_CALL;
    int slot = 0;
    int ret = 1;
    int timeout = 0;
    int r = 0;
    int src = 0;
    enum GdmError code = GDM_ERROR_NONE;
    void *handle = 0;
    char **name = 0;
    struct GdmData *d;

    if (c == 0) {
        ret = 2;
    } else {
        d = c->ctx;
        GcfGdmData_GetHandle(d, &handle);
        GcfGdmData_GetName(d, &name);
        r = GDM_BuildCommand(handle, *name, &msg, &kind, &slot, &timeout);
        if (r != 0) {
            if (GDM_GetBuffers(handle, &src, &code) != 0)
                ret = 2;
            else if (GcfGdm_ReportError(c, src, code) == 1)
                ret = 2;
            else
                r = 0;
        }
        if (r == 0) {
            switch (kind) {
            case GDM_CMD_SEND:
                if (GcfGdm_Send(c, msg) != 0)
                    GcfGdm_SendError(c, 0, 24, 0);
                r = GDM_FreeMsg(&msg);
                if (r != 0)
                    GcfGdm_SendError(c, 0, r, 0);
                ret = 1;
                break;
            case GDM_CMD_RESET:
                GcfGdm_Reset(c);
                if (GcfGdm_SetStateName(c, str_OK) != 0)
                    GcfGdm_SendError(c, 0, 24, 0);
                ret = 0;
                break;
            case GDM_CMD_END:
                ret = 0;
                break;
            case GDM_CMD_CALL:
                GcfGdm_AddPending(c, msg, timeout);
                if (GcfGdm_Send(c, msg) != 0)
                    GcfGdm_SendError(c, 0, 24, 0);
                r = GDM_FreeMsg(&msg);
                if (r != 0)
                    GcfGdm_SendError(c, 0, r, 0);
                ret = 1;
                break;
            case GDM_CMD_LAST_CALL:
                GcfGdmData_SetF72(d, 1);
                GcfGdm_AddPending(c, msg, timeout);
                if (GcfGdm_Send(c, msg) != 0)
                    GcfGdm_SendError(c, 0, 24, 0);
                r = GDM_FreeMsg(&msg);
                if (r != 0)
                    GcfGdm_SendError(c, 0, r, 0);
                ret = 1;
                break;
            case GDM_CMD_NONE:
                ret = 1;
                break;
            default:
                ret = 1;
                break;
            }
        }
    }
    return ret;
}

static int GcfGdm_CompareInternal(const char *msg)
{
    if (msg == 0)
        return 1;
    return StarRec_PAL_strncmp(str_INTERNAL_, msg, 9);
}

int GcfGdm_ChanThread(void *arg) __asm__("FUN_0804ce84");

int GcfGdm_ChanThread(void *arg)
{
    int ret;
    struct GdmChan *c;
    struct GdmDisp *disp = 0;
    char *msg = 0;
    unsigned int mode = 0;
    void *queue = 0;
    int r = 0;
    int busy = 0;
    struct GdmData *d = 0;
    struct MsgQueueStatus st;
    int run;
    int step;
    int more;

    if (arg != 0) {
        c = arg;
        d = c->ctx;
        GcfGdmData_GetQueue(d, &queue);
        GcfGdmData_SetCalls(d, gdm_handlers);
        GcfGdmData_SetMode(d, 1);
        do {
            msg = 0;
            GcfGdmData_GetF72(d, &busy);
            if (busy == 1)
                r = MsgQueue_ReceiveMsg_by_Prio(queue, &msg, 255);
            else
                r = MsgQueue_ReceiveMsg(queue, &msg);
            if (r == 0 && msg != 0) {
                if (GcfGdm_CompareInternal(msg) == 0) {
                    ret = GcfGdm_Internal(c, msg);
                    internStarRec_PAL_free(msg);
                    msg = 0;
                } else {
                    ret = GcfGdm_Message(c, msg);
                    GcfGdmData_GetF44(d, &disp);
                    disp->fn(disp, msg);
                }
                GcfGdmData_GetMode(d, &mode);
                if (ret == 2) {
                    for (run = mode > 1; run; run = st.count > 0) {
                        step = GcfGdm_Run(c);
                        more = MsgQueue_GetStatus(queue, &st) == 0;
                        more = -more & step;
                        if (more != 1)
                            break;
                    }
                }
            } else {
                ret = 0;
            }
        } while (ret != 0);
    }
    GcfGdmData_SetMode(d, 0);
    return 0;
}
