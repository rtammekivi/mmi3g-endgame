/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avrcpconn.h"

extern const char fmt_register_ok[] __asm__("s_08390114");
extern const char fmt_register_error[] __asm__("s_083900d4");

struct bt_addr {
    unsigned char b[6];
};

struct avrcp_cmd {
    unsigned char f0[10];
    unsigned char fa;
    unsigned char fb;
    unsigned char opcode;
    unsigned char fd[7];
    unsigned short len;
    unsigned char f16[2];
    unsigned char *data;
    int f1c;
};

struct avrcp_evtext {
    unsigned char id;
    unsigned char f1;
    unsigned short charset;
    unsigned char len;
    unsigned char f5[3];
    char *text;
};

struct avrcp_evelem {
    int id;
    unsigned short charset;
    short len;
    char *text;
};

struct avrcp_vals {
    unsigned char mask;
    unsigned char v[4];
};

struct avrcp_ev {
    unsigned char type;
    unsigned char f1[3];
    struct avrcp_conn *c;
    int err;
    unsigned char pdu;
    unsigned char fd[3];
    union {
        void *arg;
        struct avrcp_cmd *cmd;
        struct {
            unsigned short key;
            unsigned char f12[2];
            int press;
        } key;
        struct {
            unsigned char id;
            unsigned char f11[3];
            unsigned char n;
            unsigned char f15[3];
            unsigned char *data;
        } caps;
        struct avrcp_vals vals;
        struct {
            unsigned char n;
            unsigned char f11[3];
            struct avrcp_evtext t[1];
        } texts;
        struct {
            unsigned char n;
            unsigned char f11[3];
            struct avrcp_evelem a[1];
        } elems;
        struct {
            int len;
            int pos;
            unsigned char status;
        } play;
        struct {
            unsigned char id;
            unsigned char f11[3];
            union {
                unsigned char b;
                int i;
                struct avrcp_vals vals;
            } u;
        } notif;
    } u;
};

int avctp_send(struct avrcp_conn *c, struct avct_pkt *b) __asm__("FUN_0821f868");
void bt_lnkGetAddr(void *l, unsigned char *addr) __asm__("FUN_081f121c");
int bt_addrFormat(struct bt_addr addr, char *buf) __asm__("FUN_0820230c");
int avrcp_copyText(const char *src, short len, unsigned short charset, char **out) __asm__("FUN_0820a38c");
int avrcp_batteryFromStatus(unsigned char s) __asm__("FUN_0820a1bc");
int avrcp_batteryToStatus(unsigned char s) __asm__("FUN_0820a204");
int avrcp_playStatusMap(unsigned char s) __asm__("FUN_0820a23c");
void a2dp_dbg_conn(const char *tag, int a, int b, int c);
int avrcp_reqAttrText(struct avrcp_conn *c, unsigned char mask) __asm__("FUN_08222430");

int avctp_idleSignal(void);
static unsigned int avrcp_retry;
static int avrcp_playSeen;

static void avrcp_playStatus(struct avrcp_conn *c, unsigned char status)
{
    avrcp_playSeen = status + 1;
    c->msg.status = 0x50;
    c->msg.err = 0;
    c->msg.v[0] = avrcp_batteryFromStatus(status);
    avrcp_connMsgNotify(c);
}

static void avrcp_retryAdd(int ev)
{
    avrcp_retry |= 1u << ev;
    a2dp_dbg_conn("avrcpreg", ev, 0, avrcp_retry);
}

static void avrcp_retryRun(struct avrcp_conn *c)
{
    int ev;
    unsigned int r;

    for (ev = 1; ev <= 8; ev++)
        if (avrcp_retry & (1u << ev))
            break;
    if (ev > 8)
        return;
    r = avrcp_connSetEvent(c, ev, ev == 5);
    a2dp_dbg_conn("avrcpreg", ev, r, avrcp_retry);
    if (r != 2)
        return;
    avrcp_retry &= ~(1u << ev);
    switch (ev) {
    case 1:
        c->evPlayStatusReg = 1;
        break;
    case 2:
        c->evTrackReg = 1;
        break;
    case 3:
        c->evTrackEndReg = 1;
        break;
    case 4:
        c->evTrackStartReg = 1;
        break;
    case 5:
        c->evPosReg = 1;
        break;
    case 6:
        c->evBatteryReg = 1;
        break;
    case 7:
        c->evSystemReg = 1;
        break;
    case 8:
        c->evAppSettingReg = 1;
        break;
    }
}

static void avrcp_onConnectInd(struct avrcp_conn *c, struct avrcp_ev *e)
{
    struct bt_addr a;
    int role;

    role = 0;
    if (c->uuid == 0x110e)
        c->msg.v[1] = role;
    else if (c->uuid == 0x110c)
        c->msg.v[1] = 1;
    bt_lnkGetAddr(e->u.arg, a.b);
    bt_addrFormat(a, c->addr);
    c->msg.status = 0x30;
    c->msg.err = 0;
    c->msg.text = c->addr;
    avrcp_connMsgNotify(c);
}

static void avrcp_onConnectCfm(struct avrcp_conn *c, struct avrcp_ev *e)
{
    if (c->nconnect > 0) {
        c->nconnect--;
        c->nsent--;
        c->msg.status = 1;
    } else if (c->nchanOpen > 0) {
        c->nchanOpen--;
        c->nsent--;
        c->msg.status = 2;
    }
    c->msg.v[0] = 0;
    if (c->uuid == 0x110e)
        c->msg.v[1] = 0;
    else if (c->uuid == 0x110c)
        c->msg.v[1] = 1;
    c->msg.err = 0;
    avrcp_connMsgNotify(c);
}

static void avrcp_onCommand(struct avrcp_conn *c, struct avrcp_ev *e)
{
    unsigned short k;

    if (c == 0)
        return;
    for (k = 0; k < e->u.cmd->len; k++)
        ;
    if (e->u.cmd->f1c != 0)
        return;
    c->pkt.f9 = 9;
    c->pkt.fa = e->u.cmd->fa;
    c->pkt.fb = e->u.cmd->fb;
    c->pkt.fc = e->u.cmd->opcode;
    c->pkt.f18 = (int)e->u.cmd->data;
    c->pkt.f14 = e->u.cmd->len;
    avctp_send(c, &c->pkt);
    if (e->u.cmd->opcode != 0x7c || e->u.cmd->len != 2)
        return;
    c->msg.status = 0x34;
    c->msg.err = 0;
    c->msg.p = e->u.cmd->data;
    if (*(signed char *)e->u.cmd->data >= 0)
        c->msg.v[1] = 0;
    else {
        c->msg.v[1] = 2;
        *e->u.cmd->data &= 0x7f;
    }
    avrcp_connMsgNotify(c);
}

static void avrcp_onDisconnect(struct avrcp_conn *c, struct avrcp_ev *e)
{
    int sent;

    sent = 0;
    if (c->nsent > 0) {
        while (c->nconnect > 0) {
            c->nconnect--;
            c->nsent--;
            c->msg.status = 1;
            c->msg.err = 1;
            c->msg.code = 3;
            sent = 1;
            avrcp_connMsgNotify(c);
        }
        while (c->nchanOpen > 0) {
            c->nchanOpen--;
            c->nsent--;
            c->msg.status = 2;
            c->msg.err = 1;
            c->msg.code = 3;
            sent = 1;
            avrcp_connMsgNotify(c);
        }
        while (c->nkey > 0) {
            c->nkey--;
            c->nsent--;
            c->msg.status = 4;
            c->msg.err = 1;
            c->msg.code = 3;
            avrcp_connMsgNotify(c);
        }
        while (c->ncompanyIds > 0) {
            c->ncompanyIds--;
            c->nsent--;
            c->msg.status = 0xa0;
            c->msg.err = 1;
            c->msg.code = 3;
            avrcp_connMsgNotify(c);
        }
        while (c->nevents > 0) {
            c->nevents--;
            c->nsent--;
            c->msg.status = 0xa1;
            c->msg.err = 1;
            c->msg.code = 3;
            avrcp_connMsgNotify(c);
        }
        while (c->nlistAttrs > 0) {
            c->nlistAttrs--;
            c->nsent--;
            c->msg.status = 0xa2;
            c->msg.err = 1;
            c->msg.code = 3;
            avrcp_connMsgNotify(c);
        }
        while (c->nlistValues > 0) {
            c->nlistValues--;
            c->nsent--;
            c->msg.status = 0xa3;
            c->msg.err = 1;
            c->msg.code = 3;
            avrcp_connMsgNotify(c);
        }
        while (c->ngetAttrText > 0) {
            c->ngetAttrText--;
            c->nsent--;
            c->msg.status = 0xa4;
            c->msg.err = 1;
            c->msg.code = 3;
            avrcp_connMsgNotify(c);
        }
        while (c->nsetValues > 0) {
            c->nsetValues--;
            c->nsent--;
            c->msg.status = 0xa5;
            c->msg.err = 1;
            c->msg.code = 3;
            avrcp_connMsgNotify(c);
        }
        while (c->ngetElementAttrs > 0) {
            c->ngetElementAttrs--;
            c->nsent--;
            c->msg.status = 0xa6;
            c->msg.err = 1;
            c->msg.code = 3;
            avrcp_connMsgNotify(c);
        }
        while (c->ngetPlayStatus > 0) {
            c->ngetPlayStatus--;
            c->nsent--;
            c->msg.status = 0xa7;
            c->msg.err = 1;
            c->msg.code = 3;
            avrcp_connMsgNotify(c);
        }
        while (c->ninformBattery > 0) {
            c->ninformBattery--;
            c->nsent--;
            c->msg.status = 0xa8;
            c->msg.err = 1;
            c->msg.code = 3;
            avrcp_connMsgNotify(c);
        }
        while (c->nregisterEvent > 0) {
            c->nregisterEvent--;
            c->nsent--;
            c->msg.status = 0xa9;
            c->msg.err = 1;
            c->msg.code = 3;
            avrcp_connMsgNotify(c);
        }
        while (c->ndisconnect > 0) {
            c->ndisconnect--;
            c->nsent--;
            c->msg.status = 5;
            c->msg.err = 0;
            c->msg.code = 0;
            sent = 1;
            avrcp_connMsgNotify(c);
        }
        while (c->nchanClose > 0) {
            c->nchanClose--;
            c->nsent--;
            c->msg.status = 3;
            c->msg.err = 0;
            c->msg.code = 0;
            sent = 1;
            avrcp_connMsgNotify(c);
        }
        if (sent == 0) {
            c->msg.status = 0x31;
            c->msg.err = 0;
            c->msg.code = 3;
            c->msg.text = c->addr;
            avrcp_connMsgNotify(c);
        }
    } else {
        c->msg.status = 0x31;
        c->msg.err = 0;
        c->msg.code = 3;
        c->msg.text = c->addr;
        avrcp_connMsgNotify(c);
    }
}

static void avrcp_onPassThrough0(struct avrcp_conn *c, struct avrcp_ev *e)
{
    if (c == 0)
        return;
    c->msg.status = 0x34;
    c->msg.err = 0;
    c->msg.p = &e->u;
    c->msg.v[1] = 0;
    avrcp_connMsgNotify(c);
}

static void avrcp_onPassThrough1(struct avrcp_conn *c, struct avrcp_ev *e)
{
    if (c == 0)
        return;
    c->msg.status = 0x34;
    c->msg.err = 0;
    c->msg.p = &e->u;
    c->msg.v[1] = 1;
    avrcp_connMsgNotify(c);
}

static void avrcp_onPassThrough2(struct avrcp_conn *c, struct avrcp_ev *e)
{
    if (c == 0)
        return;
    c->msg.status = 0x34;
    c->msg.err = 0;
    c->msg.p = &e->u;
    c->msg.v[1] = 2;
    avrcp_connMsgNotify(c);
}

static void avrcp_onKey(struct avrcp_conn *c, struct avrcp_ev *e)
{
    unsigned char st;

    if (c->nsent > 0 && c->nkey > 0) {
        c->nsent--;
        c->nkey--;
        st = 4;
    } else
        st = 0x33;
    c->msg.status = st;
    c->msg.err = 0;
    c->msg.p = &e->u;
    c->msg.v[1] = (int)&e->u.key.press;
    avrcp_connMsgNotify(c);
}

static void avrcp_onResponse(struct avrcp_conn *c, struct avrcp_ev *e)
{

    switch (e->pdu) {
    case 0x16: {
        unsigned int k, i, j;
        struct avrcp_evtext *t;
        if (c->nsent <= 0)
            return;
        c->nsent--;
        if (c->nlistValues <= 0)
            return;
        c->nlistValues--;
        c->msg.status = 0xa3;
        if (e->err == 0) {
            c->msg.texts.list = internStarRec_PAL_calloc(c->msg.texts.n = e->u.texts.n, 12);
            if (c->msg.texts.list != 0) {
                k = i = 0;
                for (k = 0, j = 0; k < c->msg.texts.n; j++, k++, e = (struct avrcp_ev *)((char *)e + sizeof(struct avrcp_evtext))) {
                    c->msg.texts.list[j].text = 0;
                    t = e->u.texts.t;
                    if (avrcp_copyText(e->u.texts.t[0].text, t->len, e->u.texts.t[0].charset, &c->msg.texts.list[j].text) == 0) {
                        c->msg.texts.list[j].id = t->id;
                        c->msg.texts.list[j].charset = e->u.texts.t[0].charset;
                        c->msg.texts.list[j].len = t->len;
                    }
                }
                c->msg.err = 0;
                avrcp_connMsgNotify(c);
                for (i = 0; i < c->msg.texts.n; i++) {
                    if (c->msg.texts.list[i].text) {
                        internStarRec_PAL_free(c->msg.texts.list[i].text);
                        c->msg.texts.list[i].text = 0;
                    }
                }
                if (c->msg.texts.list) {
                    internStarRec_PAL_free(c->msg.texts.list);
                    c->msg.texts.list = 0;
                }
                return;
            } else {
                c->msg.err = 13;
                avrcp_connMsgNotify(c);
                return;
            }
        } else {
            c->msg.err = 1;
            avrcp_connMsgNotify(c);
            return;
        }
    }
    case 0x13: {
        unsigned int i;
        if (c->nsent <= 0)
            return;
        c->nsent--;
        if (c->ngetAttrText <= 0)
            return;
        c->ngetAttrText--;
        c->msg.status = 0xa4;
        if (e->err == 0) {
            c->msg.pairs.n = 0;
            if (e->u.vals.mask & 1)
                c->msg.pairs.n = 1;
            if (e->u.vals.mask & 2)
                c->msg.pairs.n++;
            if (e->u.vals.mask & 4)
                c->msg.pairs.n++;
            if (e->u.vals.mask & 8)
                c->msg.pairs.n++;
            c->msg.pairs.list = internStarRec_PAL_calloc(c->msg.pairs.n, 8);
            if (c->msg.pairs.list != 0) {
                i = 0;
                if (e->u.vals.mask & 1) {
                    c->msg.pairs.list[i].id = 1;
                    c->msg.pairs.list[i].value = e->u.vals.v[0];
                    i++;
                }
                if (e->u.vals.mask & 2) {
                    c->msg.pairs.list[i].id = 2;
                    c->msg.pairs.list[i].value = e->u.vals.v[1];
                    i++;
                }
                if (e->u.vals.mask & 4) {
                    c->msg.pairs.list[i].id = 3;
                    c->msg.pairs.list[i].value = e->u.vals.v[2];
                    i++;
                }
                if (e->u.vals.mask & 8) {
                    c->msg.pairs.list[i].id = 4;
                    c->msg.pairs.list[i].value = e->u.vals.v[3];
                }
                c->msg.err = 0;
                avrcp_connMsgNotify(c);
                internStarRec_PAL_free(c->msg.pairs.list);
                c->msg.pairs.list = 0;
                return;
            } else {
                c->msg.err = 13;
                avrcp_connMsgNotify(c);
                return;
            }
        } else {
            c->msg.err = 1;
            avrcp_connMsgNotify(c);
            return;
        }
    }
    case 0x20: {
        unsigned int i, j, n, k;
        if (c->nsent <= 0)
            return;
        c->nsent--;
        if (c->ngetElementAttrs <= 0)
            return;
        c->ngetElementAttrs--;
        c->msg.status = 0xa6;
        if (e->err == 0) {
            n = e->u.elems.n;
            c->msg.elems.n = e->u.elems.n;
            k = i = 0;
            for (k = 0, j = 0; k < c->msg.elems.n; k++) {
                if (e->u.elems.a[k].text != 0) {
                    c->msg.elems.elem[j].text = 0;
                    if (avrcp_copyText(e->u.elems.a[k].text, e->u.elems.a[k].len, e->u.elems.a[k].charset,
                                       &c->msg.elems.elem[j].text) == 0) {
                        c->msg.elems.elem[j].id = e->u.elems.a[k].id;
                        c->msg.elems.elem[j].charset = e->u.elems.a[k].charset;
                        c->msg.elems.elem[j].len = e->u.elems.a[k].len;
                    }
                    j++;
                }
            }
            c->msg.err = 0;
            avrcp_connMsgNotify(c);
            for (i = 0; i < n; i++) {
                if (c->msg.elems.elem[i].text) {
                    internStarRec_PAL_free(c->msg.elems.elem[i].text);
                    c->msg.elems.elem[i].text = 0;
                }
            }
            return;
        } else {
            c->msg.err = 1;
            avrcp_connMsgNotify(c);
            return;
        }
    }
    case 0x10: {
        unsigned int i, j, n;
        unsigned char ev;
        if (e->u.caps.id == 2) {
            if (c->nsent <= 0)
                return;
            c->nsent--;
            if (c->ncompanyIds <= 0)
                return;
            c->ncompanyIds--;
            c->msg.status = 0xa0;
            if (e->err == 0) {
                n = e->u.caps.n;
                c->msg.ids.n = n;
                c->msg.ids.ids = internStarRec_PAL_calloc(n, 4);
                if (c->msg.ids.ids != 0) {
                    for (i = 0; i < n; i++) {
                        c->msg.ids.ids[i] = 0;
                        c->msg.ids.ids[i] |= e->u.caps.data[i * 3];
                        c->msg.ids.ids[i] <<= 8;
                        c->msg.ids.ids[i] |= e->u.caps.data[i * 3 + 1];
                        c->msg.ids.ids[i] <<= 8;
                        c->msg.ids.ids[i] |= e->u.caps.data[i * 3 + 2];
                    }
                    c->msg.err = 0;
                    avrcp_connMsgNotify(c);
                    internStarRec_PAL_free(c->msg.ids.ids);
                    c->msg.ids.ids = 0;
                    return;
                } else {
                    c->msg.err = 13;
                    avrcp_connMsgNotify(c);
                    return;
                }
            } else {
                c->msg.err = 1;
                avrcp_connMsgNotify(c);
                return;
            }
        } else if (e->u.caps.id == 3) {
            if (c->nsent <= 0)
                return;
            c->nsent--;
            if (c->nevents <= 0)
                return;
            c->nevents--;
            c->msg.status = 0xa1;
            if (e->err == 0) {
                ev = e->u.caps.n;
                if (ev & 1)
                    c->msg.flags[0] = 1;
                if (ev & 2)
                    c->msg.flags[1] = 1;
                if (ev & 4)
                    c->msg.flags[2] = 1;
                if (ev & 8)
                    c->msg.flags[3] = 1;
                if (ev & 0x10)
                    c->msg.flags[4] = 1;
                if (ev & 0x20)
                    c->msg.flags[5] = 1;
                if (ev & 0x40)
                    c->msg.flags[6] = 1;
                if (ev & 0x80)
                    c->msg.flags[7] = 1;
                c->msg.err = 0;
                avrcp_connMsgNotify(c);
                return;
            } else {
                c->msg.err = 1;
                avrcp_connMsgNotify(c);
                return;
            }
        }
        return;
    }
    case 0x11:
        if (e->err == 0) {
            avrcp_reqAttrText(c, e->u.vals.mask);
            return;
        }
        c->msg.status = 0xa3;
        c->msg.err = 1;
        avrcp_connMsgNotify(c);
        return;
    case 0x14:
        if (c->nsent <= 0)
            return;
        c->nsent--;
        if (c->nsetValues <= 0)
            return;
        c->nsetValues--;
        c->msg.status = 0xa5;
        if (e->err == 0)
            c->msg.err = 0;
        else
            c->msg.err = 1;
        avrcp_connMsgNotify(c);
        return;
    case 0x15: {
        unsigned int m, i, j;
        struct avrcp_evtext *t;
        if (c->nsent <= 0)
            return;
        c->nsent--;
        if (c->nlistAttrs <= 0)
            return;
        c->nlistAttrs--;
        c->msg.status = 0xa2;
        if (e->err == 0) {
            c->msg.texts.list = internStarRec_PAL_calloc(c->msg.texts.n = e->u.texts.n, 12);
            if (c->msg.texts.list != 0) {
                m = i = 0;
                for (m = 0, j = 0; m < c->msg.texts.n; j++, m++, e = (struct avrcp_ev *)((char *)e + sizeof(struct avrcp_evtext))) {
                    c->msg.texts.list[j].text = 0;
                    t = e->u.texts.t;
                    if (avrcp_copyText(e->u.texts.t[0].text, t->len, e->u.texts.t[0].charset, &c->msg.texts.list[j].text) == 0) {
                        c->msg.texts.list[j].id = t->id;
                        c->msg.texts.list[j].charset = e->u.texts.t[0].charset;
                        c->msg.texts.list[j].len = t->len;
                    }
                }
                c->msg.err = 0;
                avrcp_connMsgNotify(c);
                for (i = 0; i < c->msg.texts.n; i++) {
                    if (c->msg.texts.list[i].text) {
                        internStarRec_PAL_free(c->msg.texts.list[i].text);
                        c->msg.texts.list[i].text = 0;
                    }
                }
                if (c->msg.texts.list) {
                    internStarRec_PAL_free(c->msg.texts.list);
                    c->msg.texts.list = 0;
                }
                return;
            } else {
                c->msg.err = 13;
                avrcp_connMsgNotify(c);
                return;
            }
        } else {
            c->msg.err = 1;
            avrcp_connMsgNotify(c);
            return;
        }
    }
    case 0x30:
        if (c->nsent <= 0)
            return;
        c->nsent--;
        if (c->ngetPlayStatus <= 0)
            return;
        c->ngetPlayStatus--;
        c->msg.status = 0xa7;
        if (e->err == 0) {
            c->msg.v[0] = avrcp_batteryFromStatus(e->u.play.status);
            c->msg.v[1] = e->u.play.len;
            c->msg.v[2] = e->u.play.pos;
            c->msg.err = 0;
            avrcp_connMsgNotify(c);
            return;
        } else {
            c->msg.err = 1;
            avrcp_connMsgNotify(c);
            return;
        }
    case 0x31: {
        char buf[256];
        unsigned int ev;
        unsigned int r;
        const char *fmt;
        register unsigned int t __asm__("r0");
        a2dp_dbg_conn("avrcprsp", c->event, e->err, c->active);
        t = c->event;
        ev = t;
        if (c->active != 1) {
            if (e->err == 0 && e->u.notif.id == 1 && e->u.notif.u.b + 1 != avrcp_playSeen)
                avrcp_playStatus(c, e->u.notif.u.b);
            return;
        }
        if (e->err == 0) {
            c->msg.err = 0;
            switch (ev) {
            case 1:
                avrcp_playSeen = e->u.notif.u.b + 1;
                c->msg.status = 0x50;
                c->msg.v[0] = avrcp_batteryFromStatus(e->u.notif.u.b);
                break;
            case 2:
                c->msg.status = 0x51;
                c->msg.v[0] = e->u.notif.u.i + 1;
                break;
            case 5:
                c->msg.status = 0x54;
                c->msg.v[0] = e->u.notif.u.i;
                break;
            case 6:
                c->msg.status = 0x55;
                c->msg.v[0] = avrcp_batteryToStatus(e->u.notif.u.b);
                break;
            case 7:
                c->msg.status = 0x56;
                c->msg.v[0] = avrcp_playStatusMap(e->u.notif.u.b);
                break;
            case 8: {
                unsigned int i;
                c->msg.status = 0x57;
                c->msg.pairs.n = 0;
                if (e->u.notif.u.vals.mask & 1)
                    c->msg.pairs.n = 1;
                if (e->u.notif.u.vals.mask & 2)
                    c->msg.pairs.n++;
                if (e->u.notif.u.vals.mask & 4)
                    c->msg.pairs.n++;
                if (e->u.notif.u.vals.mask & 8)
                    c->msg.pairs.n++;
                c->msg.pairs.list = internStarRec_PAL_calloc(c->msg.pairs.n, 8);
                if (c->msg.pairs.list == 0) {
                    c->msg.err = 13;
                    break;
                }
                i = 0;
                if (e->u.notif.u.vals.mask & 1) {
                    c->msg.pairs.list[i].id = 1;
                    c->msg.pairs.list[i].value = e->u.notif.u.vals.v[0];
                    i++;
                }
                if (e->u.notif.u.vals.mask & 2) {
                    c->msg.pairs.list[i].id = 2;
                    c->msg.pairs.list[i].value = e->u.notif.u.vals.v[1];
                    i++;
                }
                if (e->u.notif.u.vals.mask & 4) {
                    c->msg.pairs.list[i].id = 3;
                    c->msg.pairs.list[i].value = e->u.notif.u.vals.v[2];
                    i++;
                }
                if (e->u.notif.u.vals.mask & 8) {
                    c->msg.pairs.list[i].id = 4;
                    c->msg.pairs.list[i].value = e->u.notif.u.vals.v[3];
                }
                break;
            }
            default:
                c->msg.err = 1;
                break;
            }
            if (c->msg.err == 0) {
                avrcp_connMsgNotify(c);
                if (ev == 8 && c->msg.pairs.list) {
                    internStarRec_PAL_free(c->msg.pairs.list);
                    c->msg.pairs.list = 0;
                }
            }
        }
        if ((unsigned char)ev >= 1 && (unsigned char)ev <= 7) {
            if (ev == 4) {
                if (avrcp_connSetEvent(c, 5, 1) != 2) {
                    StarRec_PAL_sprintf(buf, fmt_register_error, 5, e->err);
                    avrcp_retryAdd(5);
                }
                else
                    StarRec_PAL_sprintf(buf, fmt_register_ok, 5, e->err);
            } else {
                unsigned char n = ev + 1;
                if (avrcp_connSetEvent(c, n, 0) != 2) {
                    StarRec_PAL_sprintf(buf, fmt_register_error, n, e->err);
                    avrcp_retryAdd(n);
                }
                else
                    StarRec_PAL_sprintf(buf, fmt_register_ok, n, e->err);
            }
        } else
            c->active = 0;
        return;
    }
    case 0x18:
        if (c->nsent <= 0)
            return;
        c->nsent--;
        if (c->ninformBattery <= 0)
            return;
        c->ninformBattery--;
        c->msg.status = 0xa8;
        if (e->err == 0)
            c->msg.err = 0;
        else
            c->msg.err = 1;
        avrcp_connMsgNotify(c);
        return;
    case 0x17:
        if (c->nsent <= 0)
            return;
        c->nsent--;
        if (c->nregisterEvent <= 0)
            return;
        c->nregisterEvent--;
        c->msg.status = 0xa9;
        if (e->err == 0)
            c->msg.err = 0;
        else
            c->msg.err = 1;
        avrcp_connMsgNotify(c);
        return;
    default:
        return;
    }
    avrcp_connMsgNotify(c);
}

static void avrcp_onNotify(struct avrcp_conn *c, struct avrcp_ev *e)
{
    unsigned int i;

    a2dp_dbg_conn("avrcpnot", e->u.notif.id, e->u.notif.u.i, c->event);
    switch (e->u.notif.id) {
    case 1:
        avrcp_playStatus(c, e->u.notif.u.b);
        if (c->evPlayStatusOn != 1)
            return;
        if (avrcp_connSetEvent(c, 1, 0) == 2) {
            c->evPlayStatusReg = 1;
            c->evPlayStatusOn = 1;
        } else {
            c->evPlayStatusReg = 0;
            avrcp_retryAdd(1);
        }
        return;
    case 2:
        c->msg.status = 0x51;
        c->msg.err = 0;
        c->msg.v[0] = e->u.notif.u.i + 1;
        avrcp_connMsgNotify(c);
        if (c->evTrackOn != 1)
            return;
        if (avrcp_connSetEvent(c, 2, 0) == 2) {
            c->evTrackReg = 1;
            c->evTrackOn = 1;
        } else {
            c->evTrackReg = 0;
            avrcp_retryAdd(2);
        }
        return;
    case 3:
        c->msg.status = 0x52;
        c->msg.err = 0;
        avrcp_connMsgNotify(c);
        if (c->evTrackEndOn != 1)
            return;
        if (avrcp_connSetEvent(c, 3, 0) == 2) {
            c->evTrackEndReg = 1;
            c->evTrackEndOn = 1;
        } else {
            c->evTrackEndReg = 0;
            avrcp_retryAdd(3);
        }
        return;
    case 4:
        c->msg.status = 0x53;
        c->msg.err = 0;
        avrcp_connMsgNotify(c);
        if (c->evTrackStartOn != 1)
            return;
        if (avrcp_connSetEvent(c, 4, 0) == 2) {
            c->evTrackStartReg = 1;
            c->evTrackStartOn = 1;
        } else {
            c->evTrackStartReg = 0;
            avrcp_retryAdd(4);
        }
        return;
    case 5:
        c->msg.status = 0x54;
        c->msg.err = 0;
        c->msg.v[0] = e->u.notif.u.i;
        avrcp_connMsgNotify(c);
        if (c->evPosOn != 1)
            return;
        if (avrcp_connSetEvent(c, 5, 1) == 2) {
            c->evPosReg = 1;
            c->evPosOn = 1;
        } else {
            c->evPosReg = 0;
            avrcp_retryAdd(5);
        }
        return;
    case 6:
        c->msg.status = 0x55;
        c->msg.err = 0;
        c->msg.v[0] = avrcp_batteryToStatus(e->u.notif.u.b);
        avrcp_connMsgNotify(c);
        if (c->evBatteryOn != 1)
            return;
        if (avrcp_connSetEvent(c, 6, 0) == 2) {
            c->evBatteryReg = 1;
            c->evBatteryOn = 1;
        } else {
            c->evBatteryReg = 0;
            avrcp_retryAdd(6);
        }
        return;
    case 7:
        c->msg.status = 0x56;
        c->msg.err = 0;
        c->msg.v[0] = avrcp_playStatusMap(e->u.notif.u.b);
        avrcp_connMsgNotify(c);
        if (c->evSystemOn != 1)
            return;
        if (avrcp_connSetEvent(c, 7, 0) == 2) {
            c->evSystemReg = 1;
            c->evSystemOn = 1;
        } else {
            c->evSystemReg = 0;
            avrcp_retryAdd(7);
        }
        return;
    case 8:
        c->msg.status = 0x57;
        c->msg.err = 0;
        c->msg.pairs.n = 0;
        if (e->u.notif.u.vals.mask & 1)
            c->msg.pairs.n = 1;
        if (e->u.notif.u.vals.mask & 2)
            c->msg.pairs.n++;
        if (e->u.notif.u.vals.mask & 4)
            c->msg.pairs.n++;
        if (e->u.notif.u.vals.mask & 8)
            c->msg.pairs.n++;
        c->msg.pairs.list = internStarRec_PAL_calloc(c->msg.pairs.n, 8);
        if (c->msg.pairs.list != 0) {
            i = 0;
            if (e->u.notif.u.vals.mask & 1) {
                c->msg.pairs.list[i].id = 1;
                c->msg.pairs.list[i].value = e->u.notif.u.vals.v[0];
                i++;
            }
            if (e->u.notif.u.vals.mask & 2) {
                c->msg.pairs.list[i].id = 2;
                c->msg.pairs.list[i].value = e->u.notif.u.vals.v[1];
                i++;
            }
            if (e->u.notif.u.vals.mask & 4) {
                c->msg.pairs.list[i].id = 3;
                c->msg.pairs.list[i].value = e->u.notif.u.vals.v[2];
                i++;
            }
            if (e->u.notif.u.vals.mask & 8) {
                c->msg.pairs.list[i].id = 4;
                c->msg.pairs.list[i].value = e->u.notif.u.vals.v[3];
            }
        } else
            c->msg.err = 13;
        avrcp_connMsgNotify(c);
        if (c->msg.pairs.list == 0) {
            internStarRec_PAL_free(c->msg.pairs.list);
            c->msg.pairs.list = 0;
        }
        if (c->evAppSettingOn != 1)
            return;
        if (avrcp_connSetEvent(c, 8, 0) == 2) {
            c->evAppSettingReg = 1;
            c->evAppSettingOn = 1;
        } else {
            c->evAppSettingReg = 0;
            avrcp_retryAdd(8);
        }
        return;
    default:
        return;
    }
}

void avrcp_connAvctpEvent(struct avrcp_conn *c, struct avrcp_ev *e)
{
    switch (e->type) {
    case 2:
        avrcp_onConnectInd(c, e);
        break;
    case 1:
        avrcp_onConnectCfm(c, e);
        break;
    case 4:
        avrcp_onCommand(c, e);
        break;
    case 3:
        avrcp_onDisconnect(c, e);
        break;
    case 10:
        avrcp_onPassThrough0(c, e);
        break;
    case 11:
        avrcp_onPassThrough1(c, e);
        break;
    case 12:
        avrcp_onPassThrough2(c, e);
        break;
    case 13:
        avrcp_onKey(c, e);
        break;
    case 15:
        avrcp_onResponse(c, e);
        break;
    case 16:
        avrcp_onNotify(c, e);
        break;
    }
    if (e->type == 3) {
        avrcp_retry = 0;
        avrcp_playSeen = 0;
    }
    if (!avctp_idleSignal() && avrcp_retry)
        avrcp_retryRun(c);
}
