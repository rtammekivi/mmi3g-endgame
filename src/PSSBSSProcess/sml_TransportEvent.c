/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "smlc.h"

struct sml;
struct smlt;

struct sml_event {
    unsigned char type;
    unsigned short code;
    struct sml *s;
    char pad8[64];
};

struct sml_target {
    int f0;
    const char *name;
    const char *uri;
    int f12;
};

struct sml_cfg {
    unsigned char kind;
    unsigned int maxObj;
    struct sml_target *targets;
    void (*notify)(struct sml_cfg *cfg, struct sml_event *e);
};

struct sml_tmsg {
    const char *type;
    int quiet;
    int f8;
    int arg;
};

struct sml_tevent {
    int type;
    int status;
    struct smlt *t;
    struct smlc_msg *buf;
    struct sml_tmsg *msg;
};

struct sml {
    struct smlc_cb cb;
    char pad18[96 - sizeof(struct smlc_cb)];
    unsigned char phase;
    unsigned char tgt;
    unsigned char flags;
    char pad63[0x40c - 99];
    struct smlt *transports[5];
    struct sml_tmsg *pending;
    char pad424[0x42c - 0x424];
    struct sml_cfg *cfg;
};

extern const char sml_wbxmlType[] __asm__("s_082d2f50");

unsigned char bt_os_strcmp(const char *a, const char *b) __asm__("FUN_081d5c94");
int smlc_Open(struct smlc_cb *cb, int mode) __asm__("FUN_080c3fd0");
int smlc_ReleaseMsg(struct smlc_msg *m, int restart) __asm__("FUN_080c4e1c");
int smlc_Send(void *data, const char *type, int arg, int quiet) __asm__("FUN_080c4748");
int smlc_Suspend(void) __asm__("FUN_080c4da4");
int smlt_Dispatch(void *ev) __asm__("FUN_080b3ab4");
int smlt_Abort(struct smlt *t) __asm__("FUN_080b3b44");
int smlt_Deliver(struct smlt *t) __asm__("FUN_080b3c04");
int smlt_Recv(struct smlt *t, void *buf, struct sml_tmsg *msg) __asm__("FUN_080b3cb8");
int sml_Process(void *s) __asm__("FUN_080b31e4");

int sml_TransportEvent(void *p, struct sml_tevent *e) __asm__("FUN_080b3794");

int sml_TransportEvent(void *p, struct sml_tevent *e)
{
    struct sml *s = p;
    struct sml_event ev;
    int i;

    switch (e->type) {
    case 1:
        if (e->status == 0) {
            s->flags |= 1;
            smlc_ReleaseMsg(e->buf, 0);
            if (e->msg->quiet != 0)
                break;
            if (smlc.state == 14)
                break;
            smlt_Deliver(s->transports[s->tgt]);
        } else {
            smlc_ReleaseMsg(e->buf, 1);
        }
        break;
    case 2:
        if (e->status == 0) {
            if (s->phase == 3 && s->cb.mode == 0) {
                struct sml_cfg *cfg = s->cfg;

                s->cb.name = cfg->targets[s->tgt].name;
                s->cb.uri = cfg->targets[s->tgt].uri;
                if (cfg->kind == 5)
                    if (bt_os_strcmp(sml_wbxmlType, e->msg->type) == 0)
                        s->cb.mode = 1;
                    else
                        s->cb.mode = 4;
                else
                    s->cb.mode = cfg->kind;
                s->cb.seq = 0;
                s->cb.maxObj = s->cfg->maxObj;
                s->cb.notify = (void (*)(void *))smlt_Dispatch;
                s->cb.maxSize = 0x3408;
                s->cb.maxMsg = 0;
                smlc_Open(&s->cb, 1);
                s->phase = 2;
            }
            if (s->phase == 0)
                break;
            if (e->buf->len == 0)
                break;
            s->pending = e->msg;
            if (smlc_Send(e->buf, e->msg->type, e->msg->arg, e->msg->quiet) == 2)
                break;
            s->pending = 0;
            smlt_Recv(s->transports[s->tgt], e->buf, e->msg);
        }
        sml_Process(p);
        break;
    case 3:
        if (e->status != 0 && s->phase == 2) {
            smlc_Suspend();
            break;
        }
        if (s->phase == 4 || s->phase == 0) {
            s->phase = 0;
            s->tgt = 1;
        }
        ev.type = 14;
        ev.code = 200;
        ev.s = s;
        s->cfg->notify(s->cfg, &ev);
        break;
    case 4:
        for (i = 0; i < 1; i++)
            if (e->t == s->transports[i]) {
                s->cb.name = s->cfg->targets[i].name;
                s->tgt = i;
                break;
            }
        if (s->phase != 3)
            smlt_Abort(s->transports[s->tgt]);
        else {
            s->flags |= 1;
            smlt_Deliver(s->transports[s->tgt]);
        }
        break;
    }
    return 0;
}
