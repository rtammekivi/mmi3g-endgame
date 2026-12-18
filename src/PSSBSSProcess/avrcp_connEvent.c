/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "a2dpdev.h"

struct avrcp_ep_conn {
    int state;
    int handle;
    int type;
    char addr[20];
    struct a2dp_slot *slot;
    int id;
};

struct avrcp_ev_item {
    int id;
    unsigned short charset;
    unsigned short len;
    char *text;
};

union avrcp_ev_data {
    struct {
        void *p;
        int f12;
        int f16;
        int f20;
        int f24;
        int f28;
        int f32;
        int f36;
    } w;
    struct {
        unsigned char n;
        char pad[3];
        struct avrcp_ev_item item[7];
    } l;
    struct {
        const char *name;
        const char *state;
    } key;
};

struct avrcp_bt_ev {
    unsigned char type;
    unsigned char status;
    unsigned char reason;
    char pad3;
    int f4;
    union avrcp_ev_data u;
};

struct avrcp_ntf {
    int type;
    char *addr;
    void *list;
    int pad[3];
};

struct avrcp_cev {
    unsigned char type;
    char status;
    char reason;
    char pad3;
    int conn;
    union avrcp_ev_data u;
};

extern int avrcp_count[2] __asm__("d_083b6cc8");
extern void *avrcp_ctCfg __asm__("d_083b8b78");
extern void *avrcp_tgCfg __asm__("d_083b8b7c");
extern struct a2dp_slot *avrcp_ctStreams __asm__("d_083b8b88");
extern struct a2dp_slot *avrcp_tgStreams __asm__("d_083b8b8c");

extern const char str_press[] __asm__("s_083863fc");
extern const char str_release[] __asm__("s_08386404");
extern const char str_hold[] __asm__("s_083864b0");
extern const char str_unknown[] __asm__("s_083864b8");

int avrcp_connChanClose(int handle) __asm__("FUN_08209b0c");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
void avrcpctrl_notify(void *ev) __asm__("FUN_081dc8ec");
void avrcp_connNotify(struct avrcp_ep_conn *c, void *ev) __asm__("FUN_081dc910");
int avrcp_keyName(const unsigned short *key, const char **name) __asm__("FUN_081dab44");

void avrcp_connEvent(struct avrcp_bt_ev *ev, struct avrcp_ep_conn *ctx) __asm__("FUN_081dc940");
void *avrcp_keyTake(void *conn, int ev);

#define OK(evt) \
    { \
        (evt).status = 0; \
        (evt).reason = -2; \
    }
#define FAIL(evt) \
    { \
        (evt).status = 1; \
        (evt).reason = -1; \
    }

void avrcp_connEvent(struct avrcp_bt_ev *ev, struct avrcp_ep_conn *ctx)
{
    struct avrcp_ntf ntf;
    struct avrcp_cev evt;
    int i = 0;
    int t;
    int count = 0;
    struct a2dp_slot *arr = 0;
    void *list = 0;
    unsigned int k;
    void *key;

    if (ctx == 0)
        return;
    if ((key = avrcp_keyTake(ctx, ev->type)) != 0)
        ctx->id = (int)key;
    switch (t = ev->type) {
    case 48:
        if (ctx->type == 0) {
            arr = avrcp_tgStreams;
            count = avrcp_count[1];
            list = avrcp_tgCfg;
        } else if (ctx->type == 1) {
            arr = avrcp_ctStreams;
            count = avrcp_count[0];
            list = avrcp_ctCfg;
        }
        i = 0;
        if (arr == 0)
            break;
        for (; arr[i].active != 0 && i < count; i++)
            ;
        if (arr[i].active != 0) {
            avrcp_connChanClose(ctx->handle);
            break;
        }
        ntf.type = 34;
        ntf.addr = ev->u.w.p;
        ntf.list = list;
        ctx->slot = &arr[i];
        ctx->state = 1;
        StarRec_PAL_strcpy(ctx->addr, ev->u.w.p);
        avrcpctrl_notify(&ntf);
        break;
    case 2:
        {
            int st;

            if (ctx->type == 0)
                list = avrcp_tgCfg;
            else if (ctx->type == 1)
                list = avrcp_ctCfg;
            if ((st = ev->status) == 0) {
                ntf.type = 35;
                ntf.addr = ctx->addr;
                ntf.list = list;
                avrcpctrl_notify(&ntf);
                ctx->state = 2;
                evt.status = st;
                evt.reason = -2;
                evt.conn = ctx->id;
                evt.type = 4;
                avrcp_connNotify(ctx, &evt);
            } else {
                ntf.type = 36;
                ntf.addr = ctx->addr;
                ntf.list = list;
                avrcpctrl_notify(&ntf);
                ctx->state = 0;
                FAIL(evt)
                evt.conn = ctx->id;
                evt.type = 4;
                avrcp_connNotify(ctx, &evt);
            }
            break;
        }
    case 4:
        if (ev->status == 0) {
            OK(evt)
            evt.conn = ctx->id;
            evt.type = 7;
            avrcp_connNotify(ctx, &evt);
        } else {
            evt.status = 1;
            if (ev->reason == 3)
                evt.reason = 12;
            else
                evt.reason = -1;
            evt.conn = ctx->id;
            evt.type = 7;
            avrcp_connNotify(ctx, &evt);
        }
        break;
    case 51:
        if (ev->status == 0) {
            OK(evt)
            evt.conn = ctx->id;
            evt.type = 48;
            avrcp_keyName(ev->u.w.p, &evt.u.key.name);
            if (*(int *)ev->u.w.f12 == 0)
                evt.u.key.state = str_release;
            else if (*(int *)ev->u.w.f12 == 1)
                evt.u.key.state = str_press;
            avrcp_connNotify(ctx, &evt);
        } else {
            FAIL(evt)
            evt.conn = ctx->id;
            evt.type = 48;
            avrcp_connNotify(ctx, &evt);
        }
        break;
    case 52:
        if (ev->status == 0) {
            OK(evt)
            evt.conn = ctx->id;
            evt.type = 48;
            avrcp_keyName(ev->u.w.p, &evt.u.key.name);
            if (ev->u.w.f12 == 0)
                evt.u.key.state = str_press;
            else if (ev->u.w.f12 == 1)
                evt.u.key.state = str_hold;
            else if (ev->u.w.f12 == 2)
                evt.u.key.state = str_release;
            else
                evt.u.key.state = str_unknown;
            avrcp_connNotify(ctx, &evt);
        } else {
            FAIL(evt)
            evt.conn = ctx->id;
            evt.type = 48;
            avrcp_connNotify(ctx, &evt);
        }
        break;
    case 1:
        {
            int st;

            if (ctx->type == 0)
                list = avrcp_tgCfg;
            else if (ctx->type == 1)
                list = avrcp_ctCfg;
            if ((st = ev->status) == 0) {
                ntf.type = 35;
                ntf.addr = ctx->addr;
                ntf.list = list;
                avrcpctrl_notify(&ntf);
                evt.status = st;
                evt.reason = -2;
                evt.conn = ctx->id;
                evt.type = 3;
                avrcp_connNotify(ctx, &evt);
            } else {
                ntf.type = 36;
                ntf.addr = ctx->addr;
                ntf.list = list;
                avrcpctrl_notify(&ntf);
                FAIL(evt)
                evt.conn = ctx->id;
                evt.type = 3;
                avrcp_connNotify(ctx, &evt);
            }
            break;
        }
    case 5:
    case 49:
        if (ctx->type == 0)
            list = avrcp_tgCfg;
        else if (ctx->type == 1)
            list = avrcp_ctCfg;
        if (ev->type == 5) {
            evt.type = 6;
            evt.conn = ctx->id;
        } else {
            evt.type = 50;
            evt.conn = 0;
        }
        OK(evt)
        if (ctx->slot->fn != 0)
            avrcp_connNotify(ctx, &evt);
        ntf.type = 36;
        ntf.addr = ctx->addr;
        ntf.list = list;
        avrcpctrl_notify(&ntf);
        ctx->state = 0;
        ctx->addr[0] = 0;
        break;
    case 0xa6:
        if (ev->status == 0) {
            k = 0;
            OK(evt)
            evt.conn = ctx->id;
            evt.type = 0xa6;
            evt.u.l.n = ev->u.l.n;
            for (; k < ev->u.l.n; k++) {
                evt.u.l.item[k].id = ev->u.l.item[k].id;
                evt.u.l.item[k].charset = ev->u.l.item[k].charset;
                evt.u.l.item[k].len = ev->u.l.item[k].len;
                evt.u.l.item[k].text = ev->u.l.item[k].text;
            }
            avrcp_connNotify(ctx, &evt);
        } else {
            FAIL(evt)
            evt.conn = ctx->id;
            evt.type = 0xa6;
            avrcp_connNotify(ctx, &evt);
        }
        break;
    case 0xa0:
        if (ev->status == 0) {
            OK(evt)
            evt.conn = ctx->id;
            evt.type = 0xa0;
            evt.u.w.p = ev->u.w.p;
            evt.u.w.f12 = ev->u.w.f12;
            avrcp_connNotify(ctx, &evt);
        } else {
            FAIL(evt)
            evt.conn = ctx->id;
            evt.type = 0xa1;
            avrcp_connNotify(ctx, &evt);
        }
        break;
    case 0xa1:
        if (ev->status == 0) {
            OK(evt)
            evt.conn = ctx->id;
            evt.type = 0xa1;
            evt.u.w.p = ev->u.w.p;
            evt.u.w.f12 = ev->u.w.f12;
            evt.u.w.f16 = ev->u.w.f16;
            evt.u.w.f20 = ev->u.w.f20;
            evt.u.w.f24 = ev->u.w.f24;
            evt.u.w.f28 = ev->u.w.f28;
            evt.u.w.f32 = ev->u.w.f32;
            evt.u.w.f36 = ev->u.w.f36;
            avrcp_connNotify(ctx, &evt);
        } else {
            FAIL(evt)
            evt.conn = ctx->id;
            evt.type = 0xa1;
            avrcp_connNotify(ctx, &evt);
        }
        break;
    case 0xa7:
        if (ev->status == 0) {
            OK(evt)
            evt.conn = ctx->id;
            evt.type = 0xa7;
            evt.u.w.p = ev->u.w.p;
            evt.u.w.f12 = ev->u.w.f12;
            evt.u.w.f16 = ev->u.w.f16;
            avrcp_connNotify(ctx, &evt);
        } else {
            FAIL(evt)
            evt.conn = ctx->id;
            evt.type = 0xa7;
            avrcp_connNotify(ctx, &evt);
        }
        break;
    case 0xa4:
        if (ev->status == 0) {
            OK(evt)
            evt.conn = ctx->id;
            evt.type = 0xa4;
            evt.u.w.p = ev->u.w.p;
            evt.u.w.f12 = ev->u.w.f12;
            avrcp_connNotify(ctx, &evt);
        } else {
            FAIL(evt)
            evt.conn = ctx->id;
            evt.type = 0xa4;
            avrcp_connNotify(ctx, &evt);
        }
        break;
    case 0xa5:
        if (ev->status == 0) {
            OK(evt)
            evt.conn = ctx->id;
            evt.type = 0xa5;
            avrcp_connNotify(ctx, &evt);
        } else {
            FAIL(evt)
            evt.conn = ctx->id;
            evt.type = 0xa5;
            avrcp_connNotify(ctx, &evt);
        }
        break;
    case 0xa3:
        if (ev->status == 0) {
            OK(evt)
            evt.conn = ctx->id;
            evt.type = 0xa3;
            evt.u.l.n = ev->u.l.n;
            evt.u.w.f12 = ev->u.w.f12;
            avrcp_connNotify(ctx, &evt);
        } else {
            FAIL(evt)
            evt.conn = ctx->id;
            evt.type = 0xa3;
            avrcp_connNotify(ctx, &evt);
        }
        break;
    case 0xa2:
        if (ev->status == 0) {
            OK(evt)
            evt.conn = ctx->id;
            evt.type = 0xa2;
            evt.u.l.n = ev->u.l.n;
            evt.u.w.f12 = ev->u.w.f12;
            avrcp_connNotify(ctx, &evt);
        } else {
            FAIL(evt)
            evt.conn = ctx->id;
            evt.type = 0xa2;
            avrcp_connNotify(ctx, &evt);
        }
        break;
    case 0xa8:
        if (ev->status == 0) {
            OK(evt)
            evt.conn = ctx->id;
            evt.type = 0xa8;
            avrcp_connNotify(ctx, &evt);
        } else {
            FAIL(evt)
            evt.conn = ctx->id;
            evt.type = 0xa8;
            avrcp_connNotify(ctx, &evt);
        }
        break;
    case 0xa9:
        if (ev->status == 0) {
            OK(evt)
            evt.conn = ctx->id;
            evt.type = 0xa9;
            avrcp_connNotify(ctx, &evt);
        } else {
            FAIL(evt)
            evt.conn = ctx->id;
            evt.type = 0xa9;
            avrcp_connNotify(ctx, &evt);
        }
        break;
    case 80:
        evt.type = t;
        evt.conn = 0;
        if (ev->status == 0) {
            OK(evt)
            evt.u.w.p = ev->u.w.p;
        } else
            FAIL(evt)
        avrcp_connNotify(ctx, &evt);
        break;
    case 81:
        {
            int st;

            evt.type = 81;
            evt.conn = 0;
            if ((st = ev->status) == 0) {
                evt.status = st;
                evt.reason = -2;
                evt.u.w.p = ev->u.w.p;
            } else
                FAIL(evt)
            avrcp_connNotify(ctx, &evt);
        }
        break;
    case 82:
        evt.type = t;
        evt.conn = 0;
        if (ev->status == 0) {
            OK(evt)
        } else
            FAIL(evt)
        avrcp_connNotify(ctx, &evt);
        break;
    case 83:
        evt.type = 83;
        evt.conn = 0;
        if (ev->status == 0) {
            OK(evt)
        } else
            FAIL(evt)
        avrcp_connNotify(ctx, &evt);
        break;
    case 84:
        evt.type = t;
        evt.conn = 0;
        evt.u.w.p = ev->u.w.p;
        if (ev->status == 0) {
            OK(evt)
        } else
            FAIL(evt)
        avrcp_connNotify(ctx, &evt);
        break;
    case 85:
        evt.type = t;
        evt.conn = 0;
        evt.u.w.p = ev->u.w.p;
        if (ev->status == 0) {
            OK(evt)
        } else
            FAIL(evt)
        avrcp_connNotify(ctx, &evt);
        break;
    case 86:
        evt.type = t;
        evt.conn = 0;
        evt.u.w.p = ev->u.w.p;
        if (ev->status == 0) {
            OK(evt)
        } else
            FAIL(evt)
        avrcp_connNotify(ctx, &evt);
        break;
    case 87:
        {
            int st;

            evt.type = t;
            evt.conn = 0;
            evt.u.w.p = ev->u.w.p;
            evt.u.w.f12 = ev->u.w.f12;
            if ((st = ev->status) == 0) {
                evt.status = st;
                evt.reason = -2;
            } else
                FAIL(evt)
            avrcp_connNotify(ctx, &evt);
        }
        break;
    case 50:
        {
            int st;

            if ((st = ev->status) == 0) {
                evt.status = st;
                evt.reason = -2;
            } else
                FAIL(evt)
            evt.type = 51;
            evt.conn = 0;
            evt.u.w.p = ev->u.w.p;
            avrcp_connNotify(ctx, &evt);
        }
        break;
    }
}
