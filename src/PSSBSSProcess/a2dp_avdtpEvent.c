/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "a2dpconn.h"

struct bt_addr {
    unsigned char b[6];
};

struct a2dp_avdtpEv {
    unsigned char type;
    char pad1;
    unsigned short len;
    int f4;
    unsigned char status;
    char pad9[3];
    union {
        struct a2dp_avdtpCfg *p;
        unsigned char *data;
    } u;
};

struct a2dp_avdtpCfg {
    unsigned char seid;
    unsigned char len;
    char pad2[2];
    unsigned char *data;
    unsigned short h8;
    unsigned char b10;
    char pad11;
    int f12;
};

extern const char msg_packetsDropped[] __asm__("s_0839001c");

int btaudio_encodeHex(const void *data, int len, char **out) __asm__("FUN_0820522c");
void *avdt_connAddr(void *l) __asm__("FUN_0821c9f0");
void bt_lnkGetAddr(void *l, struct bt_addr *addr) __asm__("FUN_081f121c");
int bt_addrFormat(struct bt_addr addr, char *buf) __asm__("FUN_0820230c");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
struct a2dp_avdtpCfg *btp_info(struct a2dp_conn *c) __asm__("FUN_082143c8");
void a2dp_connStarted(struct a2dp_conn *c, void *arg) __asm__("FUN_08203634");
void a2dp_audioOpen(struct a2dp_conn *c, struct a2dp_avdtpEv *ev) __asm__("FUN_08205b5c");
int a2dp_audioClose(struct a2dp_conn *c) __asm__("FUN_082075b8");
unsigned short rtp_unpack(struct a2dp_rtp *h, unsigned char *b) __asm__("FUN_0821cb88");
int StarRec_PAL_abs(int v) __asm__("FUN_08048ee0");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
void a2dp_connData(struct a2dp_conn *c, void *arg) __asm__("FUN_08203680");
struct a2dp_buf *a2dp_q0Get(struct a2dp_conn *c, int wait) __asm__("FUN_0820899c");
void a2dp_q1Put(struct a2dp_conn *c, struct a2dp_buf *buf) __asm__("FUN_08208b04");
struct a2dp_buf *a2dp_q3Get(struct a2dp_conn *c, int wait) __asm__("FUN_082073e0");
void a2dp_q2Put(struct a2dp_conn *c, struct a2dp_buf *buf) __asm__("FUN_082072e8");


static inline void a2dp_evConfigured(struct a2dp_conn *c, struct a2dp_avdtpEv *ev)
{
    struct bt_addr addr;
    char *hex;

    btaudio_encodeHex(ev->u.p->data, ev->u.p->len, &hex);
    internStarRec_PAL_free(hex);
    hex = 0;
    if (c == 0)
        return;
    if (ev != 0 && c->cfg == 0) {
        bt_lnkGetAddr(avdt_connAddr((char *)c->link + 8), &addr);
        bt_addrFormat(addr, c->addr);
        c->ev.type = 48;
        c->ev.b1 = 0;
        c->ev.b2 = -1;
        c->ev.arg = c->addr;
        c->cfg = internStarRec_PAL_calloc(1, 8);
        if (c->cfg != 0) {
            c->cfg->data = internStarRec_PAL_calloc(ev->u.p->len, 1);
            if (c->cfg->data != 0) {
                StarRec_PAL_memcpy(c->cfg->data, ev->u.p->data, ev->u.p->len);
                c->cfg->type = ev->u.p->seid;
                c->cfg->len = ev->u.p->len;
            }
        }
        a2dp_connEmit(c);
    } else {
        if (ev->u.p->len != c->cfg->len) {
            internStarRec_PAL_free(c->cfg->data);
            c->cfg->data = 0;
            c->cfg->data = internStarRec_PAL_calloc(ev->u.p->len, 1);
        }
        StarRec_PAL_memcpy(c->cfg->data, ev->u.p->data, ev->u.p->len);
        c->cfg->type = ev->u.p->seid;
        c->cfg->len = ev->u.p->len;
        c->ev.type = 49;
        c->ev.b1 = 0;
        c->ev.b2 = -1;
        c->ev.cfg.seid = ev->u.p->seid;
        c->ev.cfg.len = ev->u.p->len;
        c->ev.cfg.data = c->cfg->data;
        a2dp_connEmit(c);
    }
}

static inline void a2dp_evOpened(struct a2dp_conn *c, struct a2dp_avdtpEv *ev)
{
    struct a2dp_avdtpCfg *info;
    unsigned char *data;

    if (c == 0)
        return;
    if (c->mediaAddr == 0)
        c->mediaAddr = avdt_connAddr((char *)c->link + 8);
    if (c->nsignalMsg > 0) {
        c->nsignalMsg--;
        c->nsent--;
        c->ev.type = 2;
    } else if (c->ncmds > 0) {
        c->ncmds--;
        c->nsent--;
        c->ev.type = 4;
    }
    if (ev->status == 0) {
        info = btp_info(c);
        data = internStarRec_PAL_calloc(ev->u.p->len, 1);
        c->ev.cfg.data = data;
        if (data != 0) {
            StarRec_PAL_memcpy(data, info->data, info->len);
            c->ev.cfg.seid = info->seid;
            c->ev.cfg.len = info->len;
            c->ev.cfg.sink = c->isSink;
            c->ev.b1 = 0;
            c->ev.b2 = -1;
        } else {
            c->ev.b1 = 1;
            c->ev.b2 = 21;
        }
    } else
        c->ev.b1 = 1;
    c->started = 1;
    c->ev.cfg.f10 = c->f184;
    a2dp_connEmit(c);
    if (c->pendingStart == 1) {
        a2dp_connStarted(c, ev);
        c->started = 0;
        c->pendingStart = 0;
    }
}

static inline void a2dp_evGetConfig(struct a2dp_conn *c, struct a2dp_avdtpEv *ev)
{
    if (c == 0)
        return;
    if (c->cfg == 0) {
        c->cfg = internStarRec_PAL_calloc(1, 8);
        if (c->cfg == 0)
            return;
        c->cfg->data = internStarRec_PAL_calloc(ev->u.p->len, 1);
        if (c->cfg->data == 0)
            return;
        StarRec_PAL_memcpy(c->cfg->data, ev->u.p->data, ev->u.p->len);
        c->cfg->type = ev->u.p->seid;
        c->cfg->len = ev->u.p->len;
    } else {
        StarRec_PAL_memcpy(c->cfg->data, ev->u.p->data, ev->u.p->len);
        c->cfg->type = ev->u.p->seid;
        c->cfg->len = ev->u.p->len;
    }
}

static inline void a2dp_evDelay(struct a2dp_conn *c, struct a2dp_avdtpEv *ev)
{
    if (c == 0)
        return;
    if (c->sep[0].f12 != 0) {
        c->sep[0].delay = ev->u.p->h8;
        c->sep[0].f12 = ev->u.p->f12;
        c->sep[0].f10 = ev->u.p->b10;
    }
    if (c->sep[1].f12 != 0) {
        c->sep[1].delay = ev->u.p->h8;
        c->sep[1].f12 = ev->u.p->f12;
        c->sep[1].f10 = ev->u.p->b10;
    }
}

static inline void a2dp_evConnected(struct a2dp_conn *c)
{
    struct a2dp_connBuf *cfg;

    if (c == 0)
        return;
    if (c->nconnect > 0) {
        c->nconnect--;
        c->nsent--;
        c->ev.type = 1;
        c->ev.b1 = 0;
        c->ev.b2 = -1;
        c->ev.open.d0.delay = c->sep[0].delay;
        c->ev.open.d0.f4 = c->sep[0].f12;
        c->ev.open.d0.f8 = c->sep[0].f10;
        c->ev.open.d1.delay = c->sep[1].delay;
        c->ev.open.d1.f4 = c->sep[1].f12;
        c->ev.open.d1.f8 = c->sep[1].f10;
        cfg = c->cfg;
        c->ev.open.data = cfg->data;
        c->ev.open.len = cfg->len;
        c->ev.open.seid = cfg->type;
        c->ev.open.f24 = c->f184;
        a2dp_connEmit(c);
    }
}

static inline void a2dp_evDisconnected(struct a2dp_conn *c)
{
    struct a2dp_connBuf *cfg;

    if (c == 0)
        return;
    if (c->ndisconnect > 0) {
        c->ndisconnect--;
        c->nsent--;
        c->ev.type = 11;
        cfg = c->cfg;
        c->ev.b1 = 0;
        c->ev.b2 = -1;
        c->ev.close.seid = cfg->type;
        c->ev.close.data = cfg->data;
        c->ev.close.len = cfg->len;
        c->ev.close.d0.delay = c->sep[0].delay;
        c->ev.close.d0.f4 = c->sep[0].f12;
        c->ev.close.d0.f8 = c->sep[0].f10;
        c->ev.close.d1.delay = c->sep[1].delay;
        c->ev.close.d1.f4 = c->sep[1].f12;
        c->ev.close.d1.f8 = c->sep[1].f10;
        c->ev.close.data = cfg->data;
        c->ev.close.len = cfg->len;
        a2dp_connEmit(c);
    }
}

static inline void a2dp_evReleased(struct a2dp_conn *c)
{
    int sent = 0;

    if (c == 0)
        return;
    a2dp_audioClose(c);
    if (c->nsent > 0) {
        while (c->nrelease > 0) {
            c->nrelease--;
            c->nsent--;
            c->ev.type = 10;
            c->ev.b1 = 0;
            c->ev.b2 = -1;
            sent = 1;
            a2dp_connEmit(c);
        }
        while (c->f314 > 0) {
            c->f314--;
            c->nsent--;
            c->ev.type = 10;
            c->ev.b1 = 0;
            c->ev.b2 = -1;
            sent = 1;
            a2dp_connEmit(c);
        }
        while (c->ndisconnect > 0) {
            c->ndisconnect--;
            c->nsent--;
            c->ev.type = 11;
            c->ev.b1 = 1;
            c->ev.b2 = -2;
            a2dp_connEmit(c);
        }
        while (c->nreject > 0) {
            c->nreject--;
            c->nsent--;
            c->ev.type = 9;
            c->ev.b1 = 1;
            c->ev.b2 = -2;
            a2dp_connEmit(c);
        }
        while (c->nconnect > 0) {
            c->nconnect--;
            c->nsent--;
            c->ev.type = 1;
            c->ev.b1 = 1;
            c->ev.b2 = -2;
            a2dp_connEmit(c);
        }
        while (c->ncmds > 0) {
            c->ncmds--;
            c->nsent--;
            c->ev.type = 4;
            c->ev.b1 = 1;
            c->ev.b2 = -2;
            a2dp_connEmit(c);
        }
        while (c->nmediaMsg > 0) {
            c->nmediaMsg--;
            c->nsent--;
            c->ev.type = 12;
            c->ev.b1 = 1;
            c->ev.b2 = -2;
            a2dp_connEmit(c);
        }
        while (c->nmediaCmd > 0) {
            c->nmediaCmd--;
            c->nsent--;
            c->ev.type = 13;
            c->ev.b1 = 1;
            c->ev.b2 = -2;
            a2dp_connEmit(c);
        }
        while (c->nsignalMsg > 0) {
            c->nsignalMsg--;
            c->nsent--;
            c->ev.type = 2;
            c->ev.b1 = 1;
            c->ev.b2 = -2;
            a2dp_connEmit(c);
        }
        while (c->nstart > 0) {
            c->nstart--;
            c->nsent--;
            c->ev.type = 3;
            c->ev.b1 = 1;
            c->ev.b2 = -2;
            a2dp_connEmit(c);
        }
        while (c->nstartRsp > 0) {
            c->nstartRsp--;
            c->nsent--;
            c->ev.type = 6;
            c->ev.b1 = 1;
            c->ev.b2 = -2;
            a2dp_connEmit(c);
        }
        while (c->nsuspend > 0) {
            c->nsuspend--;
            c->nsent--;
            c->ev.type = 8;
            c->ev.b1 = 1;
            c->ev.b2 = -2;
            a2dp_connEmit(c);
        }
        if (sent == 0) {
            c->ev.type = 54;
            c->ev.b1 = sent;
            c->ev.b2 = -2;
            c->ev.arg = c->addr;
            a2dp_connEmit(c);
        }
    } else {
        c->ev.type = 54;
        c->ev.b1 = sent;
        c->ev.b2 = -1;
        c->ev.arg = c->addr;
        a2dp_connEmit(c);
    }
    if (c->cfg != 0) {
        if (c->cfg->data != 0) {
            internStarRec_PAL_free(c->cfg->data);
            c->cfg->data = 0;
        }
        internStarRec_PAL_free(c->cfg);
        c->cfg = 0;
    }
    c->started = 0;
    c->pendingStart = 0;
}

static inline void a2dp_evAborted(struct a2dp_conn *c, struct a2dp_avdtpEv *ev)
{
    if (c == 0)
        return;
    if (c->encoder != 0 && ev->status == 0)
        a2dp_audioClose(c);
    if (c->nreject > 0) {
        c->nreject--;
        c->nsent--;
        c->ev.type = 9;
    } else
        c->ev.type = 51;
    c->ev.b1 = 0;
    c->ev.b2 = -1;
    a2dp_connEmit(c);
}

static inline void a2dp_evSuspended(struct a2dp_conn *c, struct a2dp_avdtpEv *ev)
{
    if (c == 0)
        return;
    if (ev->status == 0)
        a2dp_audioClose(c);
    if (c->nsuspend > 0) {
        c->nsuspend--;
        c->nsent--;
        c->ev.type = 8;
    } else
        c->ev.type = 52;
    c->ev.b1 = 0;
    c->ev.b2 = -1;
    a2dp_connEmit(c);
}

static inline void a2dp_evSecurity(struct a2dp_conn *c, struct a2dp_avdtpEv *ev)
{
    if (c == 0)
        return;
    c->ev.type = 53;
    c->ev.b1 = 0;
    c->ev.b2 = -1;
    c->ev.sec.data = ev->u.p->data;
    c->ev.sec.len = ev->u.p->len;
    a2dp_connEmit(c);
}

static inline void a2dp_evMediaCmd(struct a2dp_conn *c, struct a2dp_avdtpEv *ev)
{
    if (c == 0)
        return;
    if (c->nmediaMsg > 0) {
        c->nmediaMsg--;
        c->nsent--;
        c->ev.type = 12;
    } else if (c->nmediaCmd > 0) {
        c->nmediaCmd--;
        c->nsent--;
        c->ev.type = 13;
    }
    if (ev->status == 0) {
        c->ev.b1 = 0;
        c->ev.b2 = -1;
    } else {
        c->ev.b1 = 1;
        c->ev.b2 = -2;
    }
    a2dp_connEmit(c);
}

static inline void a2dp_evClosed(struct a2dp_conn *c, struct a2dp_avdtpEv *ev)
{
    if (c == 0)
        return;
    if (ev->status == 0)
        a2dp_audioClose(c);
    if (c->f314 > 0) {
        c->f314--;
        c->nsent--;
        c->ev.type = 10;
    } else
        c->ev.type = 54;
    c->ev.b1 = 0;
    c->ev.b2 = -1;
    a2dp_connEmit(c);
    c->started = 0;
    c->pendingStart = 0;
}

void a2dp_dbg_stack(void *ring, int kind, unsigned int n);
void a2dp_dbg_ev(int type, int status);

static inline void a2dp_evMediaData(struct a2dp_conn *c, struct a2dp_avdtpEv *ev)
{
    char buf[256];
    struct a2dp_rtp rtp;
    unsigned short hdr;
    struct a2dp_buf *b;
    struct a2dp_avdtpCfg *info;
    unsigned char *d;
    int pre;
    int n;

    if (c == 0)
        return;
    if (c->encoder == 0)
        return;
    if (ev->status != 0)
        return;
    a2dp_dbg_stack(c->encoder->ring, 0, ev->len);
    hdr = rtp_unpack(&rtp, ev->u.data);
    if (c->encoder->seqValid == 0) {
        c->encoder->seq = rtp.seq;
        c->encoder->seqValid = 1;
    }
    if (c->encoder->seq != rtp.seq) {
        a2dp_dbg_stack(c->encoder->ring, 5, 0);
        if (StarRec_PAL_abs(c->encoder->seq - rtp.seq) <= 9999) {
            StarRec_PAL_sprintf(buf, msg_packetsDropped, rtp.seq - c->encoder->seq);
            a2dp_connData(c, buf);
        }
        c->encoder->seq = rtp.seq + 1;
    } else
        c->encoder->seq++;
    info = btp_info(c);
    if (info != 0 && info->seid == 2)
        pre = 2;
    else {
        pre = 0;
        hdr++;
    }
    n = ev->len - hdr;
    if (n < 0 || n + pre > c->encoder->f14) {
        a2dp_dbg_stack(c->encoder->ring, 2, 0);
        return;
    }
    b = a2dp_q0Get(c, 0);
    if (b == 0) {
        a2dp_dbg_stack(c->encoder->ring, 2, 0);
        return;
    }
    d = b->data;
    if (pre != 0) {
        d[0] = (rtp.m << 7) | (n >> 8);
        d[1] = n;
    }
    StarRec_PAL_memcpy(d + pre, ev->u.data + hdr, n);
    b->len = n + pre;
    a2dp_q1Put(c, b);
}

static inline void a2dp_evMediaDone(struct a2dp_conn *c, struct a2dp_avdtpEv *ev)
{
    if (c == 0)
        return;
    if (ev == 0)
        return;
    a2dp_q2Put(c, a2dp_q3Get(c, 1));
}

int a2dp_codecParams(struct a2dp_avdtpCfg *info, int *channels, int *rate) __asm__("FUN_08204fd8");

static int stream_rate;

int a2dp_streamRate(void)
{
    return stream_rate;
}

static void a2dp_agreeFormat(struct a2dp_conn *c, struct a2dp_avdtpEv *ev)
{
    int channels;
    int rate;

    switch (ev->type) {
    case 1:
        if (a2dp_codecParams(ev->u.p, &channels, &rate) != 0)
            stream_rate = rate;
        break;
    case 2:
    case 10:
        if (ev->status == 0 && a2dp_codecParams(btp_info(c), &channels, &rate) != 0)
            stream_rate = rate;
        break;
    case 6:
    case 7:
    case 8:
    case 16:
        stream_rate = 0;
        break;
    }
}

void a2dp_avdtpEvent(struct a2dp_conn *c, struct a2dp_avdtpEv *ev) __asm__("FUN_08208ce0");

void a2dp_avdtpEvent(struct a2dp_conn *conn, struct a2dp_avdtpEv *ev)
{
    struct a2dp_conn *c;

    if (conn == 0)
        return;
    c = conn;
    if (ev->type < 17)
        a2dp_dbg_ev(ev->type, ev->status);
    a2dp_agreeFormat(c, ev);
    switch (ev->type) {
    case 1:
        a2dp_evConfigured(c, ev);
        break;
    case 2:
        a2dp_evOpened(c, ev);
        break;
    case 3:
        a2dp_evGetConfig(c, ev);
        break;
    case 5:
        a2dp_evConnected(c);
        break;
    case 4:
        a2dp_evDelay(c, ev);
        break;
    case 6:
        a2dp_evDisconnected(c);
        break;
    case 7:
        a2dp_evReleased(c);
        break;
    case 9:
        a2dp_connStarted(c, ev);
        break;
    case 10:
        a2dp_audioOpen(c, ev);
        break;
    case 11:
        a2dp_evSuspended(c, ev);
        break;
    case 8:
        a2dp_evAborted(c, ev);
        break;
    case 12:
        a2dp_evSecurity(c, ev);
        break;
    case 13:
        a2dp_evMediaCmd(c, ev);
        break;
    case 14:
    case 15:
        break;
    case 16:
        a2dp_evClosed(c, ev);
        break;
    case 17:
        a2dp_evMediaData(c, ev);
        break;
    case 18:
    case 19:
        a2dp_evMediaDone(c, ev);
        break;
    }
}
