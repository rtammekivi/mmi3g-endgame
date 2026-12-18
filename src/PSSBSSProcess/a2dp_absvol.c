/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "pss.h"
#include "avctp.h"
#include "mediarm_ext.h"

struct a2dp_absvol {
    struct avctp *c;
    int label;
    int vol;
    int streaming;
    int car;
    int pending;
    struct avrcp *self;
    char *dest;
    struct avctp_req req;
    unsigned char buf[2];
};

struct MediaRm_ringHead {
    char pad0[0x34];
    void (*notify)(void *arg);
    void *notifyArg;
};

extern struct MediaRm_ringHead *MediaRm_rings[16] __asm__("d_083e929c");

void MediaRm_ReplyPending(void *dev) __asm__("FUN_081fed0c");
void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08048e38");
void BSS_NotifyEvm(void) __asm__("FUN_081a93d0");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
int GCFMsgMgr_InsertEvent(void *mgr, void *ctx, void (*cb)(void *arg, int ok)) __asm__("FUN_08047d7c");
int avctp_vendor(struct avctp *c, struct avctp_req *r, unsigned char pdu, unsigned char arg, unsigned char type) __asm__("FUN_0821ff54");
void a2dp_dbg_conn(const char *tag, int a, int b, int c);

int a2dp_absvol_register(struct avctp *c, unsigned char label);
int a2dp_absvol_set(int v);
void a2dp_absvol_init(void *dev);
void a2dp_absvol_car(void *mgr, unsigned int dcmd);
void a2dp_absvol_phone(int state);
void a2dp_absvol_stop(void);
int a2dp_absvol_gcfInit(struct avrcp *self);

static const char str_register[] = "BSS_AVRCP_RegisterAbsoluteVolume";
static const char str_registerArgs[] = "destination:STRING";
static const char str_set[] = "BSS_AVRCP_SetAbsoluteVolume";
static const char str_setArgs[] = "volume:INT";
static const char str_stop[] = "BSS_AVRCP_StopAbsoluteVolume";
static const char str_empty[] = "";
static const char str_result[] = "result:[BSS_AVRCP_OK, BSS_AVRCP_ERROR], reason:STRING";
static const char str_event[] = "BSS_AVRCP_ABSOLUTE_VOLUME";
static const char str_destination[] = "destination";
static const char str_volume[] = "volume";

static struct a2dp_absvol *absvol_get(void)
{
    struct MediaRm_ringHead *r;
    struct MediaRm_ext *s;
    int i;

    for (i = 0; i < 16; i++) {
        r = MediaRm_rings[i];
        if (r != 0 && r->notify == MediaRm_ReplyPending) {
            s = MediaRm_Ext(r->notifyArg);
            return s != 0 ? s->absvol : 0;
        }
    }
    return 0;
}

static int absvol_live(struct a2dp_absvol *a)
{
    struct avctp *c = a->c;

    if (c != 0 && dl_contains(&avct.chans, &c->ch.link) && c->ch.sm.state == 5)
        return 1;
    a->c = 0;
    a->pending = 0;
    return 0;
}

static void absvol_changed(struct a2dp_absvol *a)
{
    struct avctp *c = a->c;
    int ok;

    if (!absvol_live(a)) {
        a2dp_dbg_conn("absvolchg", a->vol, -1, a->streaming);
        return;
    }
    a->buf[0] = 0x0d;
    a->buf[1] = a->vol;
    a->req.pdu = 0x31;
    a->req.len = 2;
    a->req.data = a->buf;
    a->req.cont = 0;
    ok = avctp_vendor(c, &a->req, 13, 0, a->label) == 2;
    if (ok) {
        a->c = 0;
        a->pending = 0;
    } else {
        a->pending = 1;
    }
    a2dp_dbg_conn("absvolchg", a->vol, ok, a->streaming);
}

static void absvol_event(struct a2dp_absvol *a, int v)
{
    void *evt = 0;

    if (a->dest == 0 || a->self == 0)
        return;
    if (GCFStruct_CreateEvnt(a->dest, str_event, &evt) != 0)
        return;
    if (GCFStruct_AppendIntFV(evt, str_volume, v) != 0 || CDispatcher_SendGCFStruct2Router(a->self->owner, evt) != 0)
        GCFStruct_FreeGCFStruct(evt);
}

int a2dp_absvol_register(struct avctp *c, unsigned char label)
{
    struct a2dp_absvol *a = absvol_get();

    if (a == 0 || label > 15)
        return -1;
    a->c = c;
    a->label = label;
    a->pending = 0;
    a2dp_dbg_conn("absvolreg", label, a->vol, a->streaming);
    return a->vol;
}

int a2dp_absvol_set(int v)
{
    struct a2dp_absvol *a = absvol_get();

    if (a == 0)
        return -1;
    if (!a->streaming) {
        a2dp_dbg_conn("absvolset", v, a->vol, 0);
        return a->vol;
    }
    a->vol = v;
    a2dp_dbg_conn("absvolset", v, v, 1);
    absvol_event(a, v);
    return v;
}

static int absvol_stream(struct a2dp_absvol *a, int on)
{
    if (a->streaming == on)
        return 0;
    a->streaming = on;
    if (on)
        absvol_changed(a);
    return on;
}

static void absvol_carEvent(void *arg, int ok)
{
    unsigned int *dcmd = arg;
    struct a2dp_absvol *a;
    int sent = 0;

    if (ok == 1) {
        int car = -1;
        int streaming = -1;

        bss_lock();
        a = absvol_get();
        if (a != 0) {
            if (*dcmd == 0x50a || *dcmd == 0x50d) {
                a->car = 1;
                sent = absvol_stream(a, 1);
            } else if (*dcmd == 0x50c)
                absvol_stream(a, 0);
            else {
                a->car = 0;
                absvol_stream(a, 0);
            }
            car = a->car;
            streaming = a->streaming;
        }
        bss_unlock();
        if (car >= 0)
            a2dp_dbg_conn("absvolst", *dcmd & 0xff, car, streaming);
        if (sent)
            BSS_NotifyEvm();
    }
    internStarRec_PAL_free(dcmd);
}

void a2dp_absvol_car(void *mgr, unsigned int dcmd)
{
    unsigned int *e;

    if (dcmd != 0x50a && dcmd != 0x50c && dcmd != 0x50d && dcmd != 0x514)
        return;
    e = internStarRec_PAL_malloc(sizeof(*e));
    if (e == 0)
        return;
    *e = dcmd;
    if (GCFMsgMgr_InsertEvent(mgr, e, absvol_carEvent) != 0)
        internStarRec_PAL_free(e);
}

void a2dp_absvol_phone(int state)
{
    struct a2dp_absvol *a;
    int sent = 0;
    int car = -1;
    int streaming = -1;

    bss_lock();
    a = absvol_get();
    if (a != 0) {
        if (a->car) {
            if (state == 1)
                sent = absvol_stream(a, 1);
            else if (state == 2 || state == 3)
                absvol_stream(a, 0);
        }
        car = a->car;
        streaming = a->streaming;
    }
    bss_unlock();
    if (car >= 0)
        a2dp_dbg_conn("absvolst", 100 + state, car, streaming);
    if (sent)
        BSS_NotifyEvm();
}

void a2dp_absvol_stop(void)
{
    struct a2dp_absvol *a;
    int had = 0;

    bss_lock();
    a = absvol_get();
    if (a != 0) {
        a->car = 0;
        absvol_stream(a, 0);
        had = 1;
    }
    bss_unlock();
    if (had)
        a2dp_dbg_conn("absvolst", 0, 0, 0);
}

static int absvol_respond(struct avrcp *self, void *req, const char *error, const char *reason)
{
    void *resp = 0;

    if (GCFStruct_CreateRespHeader(req, &resp) != 0)
        return 1;
    if (avrcp_SendErrorResponse(self, resp, error, reason) != 0) {
        GCFStruct_FreeGCFStruct(resp);
        return 1;
    }
    return 0;
}

static int absvol_callRegister(struct avrcp *self, void *req)
{
    struct a2dp_absvol *a;
    const char *dest = 0;
    const char *error = BSS_AVRCP_ERROR;
    const char *reason = BSS_AVRCP_REASON_INVALID_PARAMETER;
    int n;
    char *copy;
    int ret;

    bss_lock();
    if (avrcp_CheckInstance(self, req) != 0) {
        bss_unlock();
        return 1;
    }
    a = absvol_get();
    if (a == 0)
        reason = BSS_AVRCP_REASON_NO_RESOURCES;
    else if (GCFStruct_GetString(req, str_destination, &dest) == 0 && dest != 0) {
        n = StarRec_PAL_strlen(dest);
        copy = internStarRec_PAL_calloc(n + 1, 1);
        if (copy == 0)
            reason = BSS_AVRCP_REASON_NO_RESOURCES;
        else {
            StarRec_PAL_memcpy(copy, dest, n);
            if (a->dest != 0)
                internStarRec_PAL_free(a->dest);
            a->dest = copy;
            a->self = self;
            error = BSS_AVRCP_OK;
            reason = BSS_AVRCP_REASON_DEFAULT;
        }
    }
    ret = absvol_respond(self, req, error, reason);
    bss_unlock();
    return ret;
}

static int absvol_callSet(struct avrcp *self, void *req)
{
    struct a2dp_absvol *a;
    int *v = 0;
    const char *error = BSS_AVRCP_ERROR;
    const char *reason = BSS_AVRCP_REASON_INVALID_PARAMETER;
    int ret;

    bss_lock();
    if (avrcp_CheckInstance(self, req) != 0) {
        bss_unlock();
        return 1;
    }
    a = absvol_get();
    if (a == 0)
        reason = BSS_AVRCP_REASON_NO_RESOURCES;
    else if (GCFStruct_GetInteger(req, str_volume, &v) == 0 && v != 0 && *v >= 0 && *v <= 127) {
        if (a->vol != *v || a->pending) {
            a->vol = *v;
            if (a->streaming)
                absvol_changed(a);
        }
        error = BSS_AVRCP_OK;
        reason = BSS_AVRCP_REASON_DEFAULT;
    }
    ret = absvol_respond(self, req, error, reason);
    bss_unlock();
    BSS_NotifyEvm();
    return ret;
}

static int absvol_callStop(struct avrcp *self, void *req)
{
    struct a2dp_absvol *a;
    const char *error = BSS_AVRCP_ERROR;
    const char *reason = BSS_AVRCP_REASON_NO_RESOURCES;
    int ret;

    bss_lock();
    if (avrcp_CheckInstance(self, req) != 0) {
        bss_unlock();
        return 1;
    }
    a = absvol_get();
    if (a != 0) {
        a->car = 0;
        absvol_stream(a, 0);
        error = BSS_AVRCP_OK;
        reason = BSS_AVRCP_REASON_DEFAULT;
    }
    ret = absvol_respond(self, req, error, reason);
    bss_unlock();
    if (a != 0)
        a2dp_dbg_conn("absvolst", 1, 0, 0);
    return ret;
}

int a2dp_absvol_gcfInit(struct avrcp *self)
{
    if (CDispatcher_AddCallMsgListener(self->owner, *self->dispatcher, (int)str_register, (int)str_registerArgs,
                                       (int)str_result, (int)absvol_callRegister, self) != 0)
        return 1;
    if (CDispatcher_AddCallMsgListener(self->owner, *self->dispatcher, (int)str_set, (int)str_setArgs,
                                       (int)str_result, (int)absvol_callSet, self) != 0)
        return 1;
    return CDispatcher_AddCallMsgListener(self->owner, *self->dispatcher, (int)str_stop, (int)str_empty,
                                          (int)str_result, (int)absvol_callStop, self) != 0;
}

void a2dp_absvol_init(void *dev)
{
    struct MediaRm_ext *x = MediaRm_Ext(dev);
    struct a2dp_absvol *a;

    if (x == 0 || x->absvol != 0)
        return;
    a = internStarRec_PAL_calloc(1, sizeof(*a));
    if (a == 0)
        return;
    a->vol = 64;
    x->absvol = a;
}
