/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "a2dpdev.h"

struct a2dp_ep_conn {
    int state;
    void *conn;
    int type;
    int seid;
    char addr[20];
    struct a2dp_slot *slot;
    int id;
};

struct a2dp_bt_ev {
    unsigned char type;
    unsigned char status;
    unsigned char reason;
    char pad3;
    int f4;
    union {
        char *str;
        int i;
        char b[4];
    } f8;
    int f12;
    union {
        void *p;
        int i;
        char b[4];
    } f16;
    union {
        short h;
        char b[4];
    } f20;
    int f24;
    char b28;
    char pad29[3];
    short h32;
    short pad34;
    int f36;
    char b40;
    char pad41[3];
    int f44;
};

struct a2dp_ntf {
    int type;
    char *addr;
    void *list;
    int pad[3];
};

struct a2dp_cev {
    unsigned char type;
    char status;
    char reason;
    char pad3;
    int conn;
    union {
        struct {
            char *hex;
            int f44;
            void *addr;
            short h20;
            short pad;
            int f24;
            char b28;
        } e4;
        struct {
            void *p20;
            void *addr;
            char *hex;
            int f24;
        } e7;
        struct {
            char *hex;
            void *addr;
        } e48;
        struct {
            void *p16;
            char *hex;
            short h20;
            short pad;
            int f24;
            char b28;
            char pad29[3];
            short h32;
            short pad34;
            int f36;
            char b40;
            char pad41[3];
            int f44;
        } e16;
        struct {
            int i;
        } e54;
    } u;
};

extern void *a2dp_srcCtrl __asm__("d_083b8b58");
extern void *a2dp_sinkCtrl __asm__("d_083b8b5c");

int a2dp_connDiscover(void *conn) __asm__("FUN_08202fa4");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
void a2dpctrl_notify(void *ev) __asm__("FUN_081da330");
void a2dp_connNotify(struct a2dp_ep_conn *c, void *ev) __asm__("FUN_081da354");
int btaudio_encodeHex(const void *data, int len, char **out) __asm__("FUN_0820522c");
char a2dp_mapReason(unsigned char reason) __asm__("FUN_081da374");

void a2dp_dbg_conn(const char *tag, int a, int b, int c);
void a2dp_connEvent(struct a2dp_bt_ev *ev, struct a2dp_ep_conn *ctx) __asm__("FUN_081da514");

int a2dp_aacConnectReason = 0;
int a2dp_connectFailed = 0;

#define STATUS(ev, evt) \
    { \
        int st = (ev)->status; \
        if (st == 0) { \
            (evt).status = st; \
            (evt).reason = -1; \
        } else { \
            (evt).status = 1; \
            (evt).reason = a2dp_mapReason((ev)->reason); \
        } \
    }

void a2dp_connEvent(struct a2dp_bt_ev *ev, struct a2dp_ep_conn *ctx)
{
    struct a2dp_ntf ntf;
    struct a2dp_cev evt;
    void *list = 0;
    int count = 0;
    struct a2dp_slot *arr = 0;
    int i;
    struct a2dp_cev *e11;

    if (ctx == 0)
        return;
    a2dp_dbg_conn("connev", ev->type, ev->status, ctx->state);
    switch (ev->type) {
    case 48:
        if (ctx->type == 1) {
            arr = a2dp_sinkStreams;
            count = a2dp_count[1];
            list = a2dp_sinkCtrl;
        } else if (ctx->type == 0) {
            arr = a2dp_srcStreams;
            count = a2dp_count[0];
            list = a2dp_srcCtrl;
        }
        if (arr == 0)
            break;
        for (i = 0; i < count && arr[i].active != 0; i++)
            ;
        a2dp_dbg_conn("conn48", i, i >= count, count);
        if (i >= count) {
            a2dp_connDiscover(ctx->conn);
            break;
        }
        ntf.type = 34;
        ntf.addr = ev->f8.str;
        ctx->slot = &arr[i];
        ctx->state = 1;
        ntf.list = list;
        StarRec_PAL_strcpy(ctx->addr, ev->f8.str);
        a2dpctrl_notify(&ntf);
        break;
    case 49:
        {
            struct a2dp_cev *e;
            int st = ev->status;

            if (st != 0)
                break;
            evt.status = st;
            evt.reason = -1;
            evt.conn = ctx->id;
            evt.u.e48.addr = ev->f8.b;
            e = &evt;
            if (btaudio_encodeHex(ev->f16.p, ev->f12, &evt.u.e48.hex) != 0)
                break;
            e->type = 48;
            a2dp_connNotify(ctx, e);
        }
        break;
    case 4:
        {
            struct a2dp_cev *e;
            int st;

            if (ctx->type == 1)
                list = a2dp_sinkCtrl;
            else if (ctx->type == 0)
                list = a2dp_srcCtrl;
            if (list == 0)
                break;
            if ((st = ev->status) == 0) {
                ntf.type = 35;
                ntf.addr = ctx->addr;
                ntf.list = list;
                e = &evt;
                a2dpctrl_notify(&ntf);
                evt.status = st;
                evt.reason = -1;
                evt.conn = ctx->id;
                evt.u.e7.p20 = ev->f20.b;
                evt.u.e7.addr = ev->f8.b;
                evt.u.e7.f24 = ev->f24;
                btaudio_encodeHex(ev->f16.p, ev->f12, &evt.u.e7.hex);
                e->type = 7;
                a2dp_connNotify(ctx, e);
            } else {
                ntf.type = 36;
                ntf.addr = ctx->addr;
                ntf.list = list;
                e = &evt;
                a2dpctrl_notify(&ntf);
                evt.status = 1;
                evt.reason = a2dp_mapReason(ev->reason);
                evt.conn = ctx->id;
                evt.u.e7.p20 = ev->f20.b;
                evt.u.e7.addr = ev->f8.b;
                evt.u.e7.f24 = ev->f24;
                btaudio_encodeHex(ev->f16.p, ev->f12, &evt.u.e7.hex);
                e->type = 7;
                a2dp_connNotify(ctx, e);
            }
        }
        break;
    case 1:
        {
            struct a2dp_cev *e;
            int st;

            if (ctx->type == 1)
                list = a2dp_sinkCtrl;
            else if (ctx->type == 0)
                list = a2dp_srcCtrl;
            if (list == 0)
                break;
            if ((st = ev->status) == 0) {
                ntf.type = 35;
                ntf.addr = ctx->addr;
                ntf.list = list;
                e = &evt;
                a2dpctrl_notify(&ntf);
                evt.status = st;
                evt.reason = -1;
                evt.conn = ctx->id;
                evt.u.e4.addr = ev->f8.b;
                btaudio_encodeHex((void *)ev->f12, ev->f16.i, &evt.u.e4.hex);
                evt.u.e4.h20 = ev->f20.h;
                evt.u.e4.f24 = ev->f24;
                evt.u.e4.b28 = ev->b28;
                evt.u.e4.f44 = ev->f44;
                e->type = 4;
                a2dp_connNotify(ctx, e);
            } else {
                ntf.type = 36;
                ntf.addr = ctx->addr;
                ntf.list = list;
                e = &evt;
                a2dp_dbg_conn("connfail", ctx->seid, ev->reason, ctx->type);
                if (ctx->seid == 2)
                    a2dp_aacConnectReason = ev->reason;
                else {
                    a2dp_connectFailed = 1;
                    a2dpctrl_notify(&ntf);
                    a2dp_connectFailed = 0;
                }
                evt.status = 1;
                evt.reason = a2dp_mapReason(ev->reason);
                evt.conn = ctx->id;
                e->type = 4;
                a2dp_connNotify(ctx, e);
            }
        }
        break;
    case 2:
        STATUS(ev, evt);
        evt.type = 5;
        evt.conn = ctx->id;
        a2dp_connNotify(ctx, &evt);
        break;
    case 50:
        STATUS(ev, evt);
        evt.type = 49;
        evt.conn = 0;
        a2dp_connNotify(ctx, &evt);
        break;
    case 3:
    case 6:
        STATUS(ev, evt);
        evt.type = 6;
        evt.conn = ctx->id;
        a2dp_connNotify(ctx, &evt);
        break;
    case 7:
        STATUS(ev, evt);
        evt.type = 7;
        evt.conn = ctx->id;
        a2dp_connNotify(ctx, &evt);
        break;
    case 8:
        STATUS(ev, evt);
        evt.type = 13;
        evt.conn = ctx->id;
        a2dp_connNotify(ctx, &evt);
        break;
    case 52:
        STATUS(ev, evt);
        evt.type = 51;
        evt.conn = ctx->id;
        a2dp_connNotify(ctx, &evt);
        break;
    case 9:
        STATUS(ev, evt);
        evt.type = 14;
        evt.conn = ctx->id;
        a2dp_connNotify(ctx, &evt);
        break;
    case 51:
        STATUS(ev, evt);
        evt.type = 50;
        evt.conn = 0;
        a2dp_connNotify(ctx, &evt);
        break;
    case 10:
    case 54:
        if (ctx->type == 1)
            list = a2dp_sinkCtrl;
        else if (ctx->type == 0)
            list = a2dp_srcCtrl;
        evt.type = ev->type == 10 ? 15 : 53;
        evt.conn = ctx->id;
        evt.status = 0;
        evt.reason = -1;
        if (ctx->slot != 0 && ctx->slot->fn != 0)
            a2dp_connNotify(ctx, &evt);
        ntf.type = 36;
        ntf.addr = ctx->addr;
        ntf.list = list;
        a2dpctrl_notify(&ntf);
        ctx->state = 0;
        break;
    case 12:
    case 53:
        if (ev->type == 12)
            evt.type = 17;
        else {
            evt.type = 52;
            btaudio_encodeHex(ev->f8.str, ev->f12, &evt.u.e48.hex);
        }
        evt.status = 0;
        evt.reason = -1;
        evt.conn = ctx->id;
        a2dp_connNotify(ctx, &evt);
        break;
    case 13:
        evt.type = 18;
        evt.status = 0;
        evt.reason = -1;
        evt.conn = ctx->id;
        a2dp_connNotify(ctx, &evt);
        break;
    case 11:
        evt.status = 0;
        evt.reason = -1;
        evt.conn = ctx->id;
        evt.u.e16.p16 = ev->f16.b;
        e11 = &evt;
        btaudio_encodeHex(ev->f8.str, ev->f12, &evt.u.e16.hex);
        evt.u.e16.h20 = ev->f20.h;
        evt.u.e16.f24 = ev->f24;
        evt.u.e16.b28 = ev->b28;
        evt.u.e16.h32 = ev->h32;
        evt.u.e16.f36 = ev->f36;
        evt.u.e16.b40 = ev->b40;
        e11->type = 16;
        a2dp_connNotify(ctx, e11);
        break;
    case 55:
        STATUS(ev, evt);
        evt.type = 54;
        evt.conn = 0;
        evt.u.e54.i = ev->f8.i;
        a2dp_connNotify(ctx, &evt);
        break;
    }
}
