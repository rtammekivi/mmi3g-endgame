/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "a2dpdev.h"

struct a2dp_wmsg {
    int type;
    void *resp;
    void *str;
    union {
        int *ptr;
    } seid;
    int sepType;
    const char *name;
};

struct a2dp_wev {
    signed char type;
    signed char status;
    signed char reason;
    char pad3;
    void *resp;
    const char *str;
    char pad12[44 - 12];
};

struct a2dp_sconn {
    void *busy;
    struct a2dp_conn *conn;
    int type;
    int seid;
    char addr[20];
    void *slot;
    void *resp;
};

typedef void (*a2dp_slotFn)(struct a2dp_wev *ev, void *ctx);

extern const char str_empty[] __asm__("d_08385d6a+6");

struct a2dp_sconn *a2dp_findByAddr(const char *key, void *list) __asm__("FUN_081d86c0");
int btaudio_decodeHex(const char *str, void **out, int *outLen) __asm__("FUN_082053e4");
int a2dp_connConnect(struct a2dp_conn *c, const char *addr, const char *name) __asm__("FUN_08203000");
int a2dp_connAbort(struct a2dp_conn *c) __asm__("FUN_08202f48");
int a2dp_connDiscover(struct a2dp_conn *c) __asm__("FUN_08202fa4");
int a2dp_connSendMsg(struct a2dp_conn *c, void *p, int b) __asm__("FUN_082030b0");
int a2dp_connMediaMsg(struct a2dp_conn *c, void *p, int b) __asm__("FUN_08203138");
int a2dp_connMediaAbort(struct a2dp_conn *c) __asm__("FUN_082031c4");
int a2dp_connMediaDiscover(struct a2dp_conn *c) __asm__("FUN_08203220");
int a2dp_connStart(struct a2dp_conn *c) __asm__("FUN_08203280");
int a2dp_connStartAccept(struct a2dp_conn *c, const char *name) __asm__("FUN_082032e0");
int a2dp_connStartReject(struct a2dp_conn *c) __asm__("FUN_08203358");
int a2dp_connSuspend(struct a2dp_conn *c) __asm__("FUN_082033bc");
int a2dp_connDisconnect(struct a2dp_conn *c) __asm__("FUN_08203414");
int a2dp_connRelease(struct a2dp_conn *c) __asm__("FUN_0820346c");
int a2dp_connReject(struct a2dp_conn *c) __asm__("FUN_08203520");

void a2dp_dbg_conn(const char *tag, int a, int b, int c);
int a2dp_streamWrite(struct bt_ioh *h, struct a2dp_wmsg *msg, int flags) __asm__("FUN_081d87b4");

static __inline__ int a2dp_writeAbortAddr(struct a2dp_ref *ref, struct a2dp_wmsg *msg)
{
    int ret = 1;
    struct a2dp_wev ev;
    struct a2dp_slot *streams = 0;
    void *items = 0;
    struct a2dp_sconn *dev;
    struct a2dp_slot *s;
    int r;

    if (ref->type == 1) {
        streams = a2dp_sinkStreams;
        items = a2dp_sinkItems;
    } else if (ref->type == 0) {
        streams = a2dp_srcStreams;
        items = a2dp_srcItems;
    } else
        ret = -1;
    if (ret == 1) {
        dev = a2dp_findByAddr(msg->str, items);
        if (dev == 0) {
            ev.resp = msg->resp;
            ev.status = 1;
            ev.reason = 20;
            ev.type = 7;
            ((a2dp_slotFn)streams[ref->idx].fn)(&ev, streams[ref->idx].ctx);
            ret = 0;
        } else {
            s = &streams[ref->idx];
            dev->resp = msg->resp;
            s->active = dev;
            dev->slot = s;
            r = a2dp_connAbort(dev->conn);
            if (r != 0) {
                ev.type = 7;
                ev.status = 1;
                ev.resp = msg->resp;
                switch (r) {
                case 12:
                    ev.reason = 20;
                    break;
                case 14:
                    ev.reason = 22;
                    break;
                default:
                    ev.reason = -2;
                    break;
                }
                ((a2dp_slotFn)streams[ref->idx].fn)(&ev, streams[ref->idx].ctx);
                ret = 0;
            }
        }
    }
    return ret;
}

static __inline__ int a2dp_writeDiscoverAddr(struct a2dp_ref *ref, struct a2dp_wmsg *msg)
{
    int ret = 1;
    struct a2dp_wev ev;
    struct a2dp_slot *streams = 0;
    void *items = 0;
    struct a2dp_sconn *dev;
    struct a2dp_slot *s;
    int r;

    if (ref->type == 1) {
        streams = a2dp_sinkStreams;
        items = a2dp_sinkItems;
    } else if (ref->type == 0) {
        streams = a2dp_srcStreams;
        items = a2dp_srcItems;
    } else
        ret = -1;
    if (ret == 1) {
        dev = a2dp_findByAddr(msg->str, items);
        if (dev == 0) {
            ev.resp = msg->resp;
            ev.status = 1;
            ev.reason = 20;
            ev.type = 8;
            ((a2dp_slotFn)streams[ref->idx].fn)(&ev, streams[ref->idx].ctx);
            ret = 0;
        } else {
            s = &streams[ref->idx];
            dev->resp = msg->resp;
            s->active = dev;
            dev->slot = s;
            r = a2dp_connDiscover(dev->conn);
            if (r != 0) {
                ev.type = 8;
                ev.status = 1;
                ev.resp = msg->resp;
                switch (r) {
                case 12:
                    ev.reason = 20;
                    break;
                case 14:
                    ev.reason = 22;
                    break;
                default:
                    ev.reason = -2;
                    break;
                }
                ((a2dp_slotFn)streams[ref->idx].fn)(&ev, streams[ref->idx].ctx);
                ret = -1;
            }
        }
    }
    return ret;
}

static __inline__ int a2dp_writeAbort(struct a2dp_wmsg *msg, struct a2dp_ref *ref)
{
    int ret = 1;
    struct a2dp_wev ev;
    struct a2dp_slot *streams = 0;
    struct a2dp_sconn *dev;
    int r;

    if (ref->type == 1)
        streams = a2dp_sinkStreams;
    else if (ref->type == 0)
        streams = a2dp_srcStreams;
    else
        ret = -1;
    if (ret == 1) {
        dev = streams[ref->idx].active;
        if (dev == 0)
            ret = -1;
        else {
            dev->resp = msg->resp;
            r = a2dp_connAbort(dev->conn);
            if (r != 0) {
                ev.type = 9;
                ev.status = 1;
                ev.resp = msg->resp;
                switch (r) {
                case 12:
                    ev.reason = 20;
                    break;
                case 14:
                    ev.reason = 22;
                    break;
                default:
                    ev.reason = -2;
                    break;
                }
                ((a2dp_slotFn)streams[ref->idx].fn)(&ev, streams[ref->idx].ctx);
                ret = 0;
            }
        }
    }
    return ret;
}

static __inline__ int a2dp_writeDiscover(struct a2dp_wmsg *msg, struct a2dp_ref *ref)
{
    int ret = 1;
    struct a2dp_wev ev;
    struct a2dp_slot *streams = 0;
    struct a2dp_sconn *dev;
    int r;

    if (ref->type == 1)
        streams = a2dp_sinkStreams;
    else if (ref->type == 0)
        streams = a2dp_srcStreams;
    else
        ret = -1;
    if (ret == 1) {
        dev = streams[ref->idx].active;
        if (dev == 0)
            ret = -1;
        else {
            dev->resp = msg->resp;
            r = a2dp_connDiscover(dev->conn);
            if (r != 0) {
                ev.type = 10;
                ev.status = 1;
                ev.resp = msg->resp;
                switch (r) {
                case 12:
                    ev.reason = 20;
                    break;
                case 14:
                    ev.reason = 22;
                    break;
                default:
                    ev.reason = -2;
                    break;
                }
                ((a2dp_slotFn)streams[ref->idx].fn)(&ev, streams[ref->idx].ctx);
                ret = 0;
            }
        }
    }
    return ret;
}

static __inline__ int a2dp_writeConnect(struct a2dp_wmsg *msg, struct a2dp_ref *ref)
{
    int ret = 1;
    struct a2dp_wev ev;
    int r = 0;
    struct a2dp_sconn *dev = 0;
    int found = 0;
    int typeOk = 0;
    int seidOk = 0;
    struct a2dp_slot *streams = 0;
    void *items = 0;
    struct a2dp_slot *s;

    if (ref->type == 1) {
        streams = a2dp_sinkStreams;
        items = a2dp_sinkItems;
    } else if (ref->type == 0) {
        streams = a2dp_srcStreams;
        items = a2dp_srcItems;
    } else
        ret = -1;
    if (ret == 1) {
        if (StarRec_LL_getFirst(items, &dev) == 0) {
            do {
                if (dev->type == msg->sepType) {
                    typeOk = 1;
                    if (dev->seid == *msg->seid.ptr) {
                        seidOk = 1;
                        if (dev->busy == 0) {
                            found = 1;
                            break;
                        }
                    }
                }
            } while (StarRec_LL_getNext(items, &dev) == 0);
        }
        if (found != 1)
            dev = 0;
        if (dev == 0) {
            ev.resp = msg->resp;
            ev.status = 1;
            ev.type = 4;
            ev.str = str_empty;
            if (typeOk == 0)
                ev.reason = 27;
            else if (seidOk == 0)
                ev.reason = 28;
            else
                ev.reason = 21;
            ((a2dp_slotFn)streams[ref->idx].fn)(&ev, streams[ref->idx].ctx);
            ret = 0;
        } else {
            s = &streams[ref->idx];
            dev->resp = msg->resp;
            s->active = dev;
            dev->slot = s;
            {
                unsigned int n = StarRec_PAL_strlen(msg->str);
                if (n >= sizeof(dev->addr))
                    n = sizeof(dev->addr) - 1;
                StarRec_PAL_memcpy(dev->addr, msg->str, n);
                dev->addr[n] = 0;
            }
            r = a2dp_connConnect(dev->conn, msg->str, msg->name);
            if (r != 0) {
                dev->addr[0] = 0;
                ev.type = 4;
                ev.status = 1;
                ev.resp = msg->resp;
                switch (r) {
                case 12:
                    ev.reason = 20;
                    break;
                case 14:
                    ev.reason = 22;
                    break;
                case 9:
                    ev.reason = 3;
                    break;
                default:
                    ev.reason = -2;
                    break;
                }
                ((a2dp_slotFn)streams[ref->idx].fn)(&ev, streams[ref->idx].ctx);
                ret = 0;
            }
        }
    }
    return ret;
}

static __inline__ int a2dp_writeSendMsg(struct a2dp_wmsg *msg, struct a2dp_ref *ref)
{
    int ret = 1;
    struct a2dp_wev ev;
    int r = 0;
    void *data = 0;
    int len = 0;
    struct a2dp_slot *streams = 0;
    struct a2dp_sconn *dev;

    if (ref->type == 1)
        streams = a2dp_sinkStreams;
    else if (ref->type == 0)
        streams = a2dp_srcStreams;
    else
        ret = -1;
    if (ret == 1) {
        dev = streams[ref->idx].active;
        if (dev == 0)
            ret = -1;
        else {
            dev->resp = msg->resp;
            btaudio_decodeHex(msg->str, &data, &len);
            r = a2dp_connSendMsg(dev->conn, data, len);
            if (r != 0) {
                ev.type = 5;
                ev.status = 1;
                ev.resp = msg->resp;
                switch (r) {
                case 14:
                    ev.reason = 22;
                    break;
                case 1:
                    ev.reason = 41;
                    break;
                default:
                    ev.reason = -2;
                    break;
                }
                ((a2dp_slotFn)streams[ref->idx].fn)(&ev, streams[ref->idx].ctx);
                ret = 0;
            }
        }
    }
    return ret;
}

static __inline__ int a2dp_writeMediaClose(struct a2dp_wmsg *msg, struct a2dp_ref *ref)
{
    int ret = 1;
    struct a2dp_wev ev;
    struct a2dp_slot *streams = 0;
    struct a2dp_sconn *dev;
    int r;

    if (ref->type == 1)
        streams = a2dp_sinkStreams;
    else if (ref->type == 0)
        streams = a2dp_srcStreams;
    else
        ret = -1;
    if (ret == 1) {
        dev = streams[ref->idx].active;
        if (dev == 0)
            ret = -1;
        else {
            dev->resp = msg->resp;
            r = a2dp_connStart(dev->conn);
            if (r != 0) {
                ev.type = 6;
                ev.status = 1;
                ev.resp = msg->resp;
                switch (r) {
                case 14:
                    ev.reason = 22;
                    break;
                case 1:
                    ev.reason = 41;
                    break;
                default:
                    ev.reason = -2;
                    break;
                }
                ((a2dp_slotFn)streams[ref->idx].fn)(&ev, streams[ref->idx].ctx);
                ret = 0;
            }
        }
    }
    return ret;
}

static __inline__ int a2dp_writeMediaOpen(struct a2dp_wmsg *msg, struct a2dp_ref *ref)
{
    int ret = 1;
    struct a2dp_wev ev;
    struct a2dp_slot *streams = 0;
    struct a2dp_sconn *dev;
    int r;

    if (ref->type == 1)
        streams = a2dp_sinkStreams;
    else if (ref->type == 0)
        streams = a2dp_srcStreams;
    else
        ret = -1;
    if (ret == 1) {
        dev = streams[ref->idx].active;
        if (dev == 0)
            ret = -1;
        else {
            dev->resp = msg->resp;
            r = a2dp_connStartAccept(dev->conn, msg->str);
            if (r != 0) {
                ev.type = 11;
                ev.status = 1;
                ev.resp = msg->resp;
                switch (r) {
                case 9:
                    ev.reason = 3;
                    break;
                case 14:
                    ev.reason = 22;
                    break;
                case 1:
                    ev.reason = 41;
                    break;
                default:
                    ev.reason = -2;
                    break;
                }
                ((a2dp_slotFn)streams[ref->idx].fn)(&ev, streams[ref->idx].ctx);
                ret = 0;
            }
        }
    }
    return ret;
}

static __inline__ int a2dp_writeMediaOpenDiscover(struct a2dp_wmsg *msg, struct a2dp_ref *ref)
{
    int ret = 1;
    struct a2dp_wev ev;
    struct a2dp_slot *streams = 0;
    struct a2dp_sconn *dev;
    int r;

    if (ref->type == 1)
        streams = a2dp_sinkStreams;
    else if (ref->type == 0)
        streams = a2dp_srcStreams;
    else
        ret = -1;
    if (ret == 1) {
        dev = streams[ref->idx].active;
        if (dev == 0)
            ret = -1;
        else {
            dev->resp = msg->resp;
            r = a2dp_connStartReject(dev->conn);
            if (r != 0) {
                ev.type = 12;
                ev.status = 1;
                ev.resp = msg->resp;
                switch (r) {
                case 9:
                    ev.reason = 3;
                    break;
                case 14:
                    ev.reason = 22;
                    break;
                case 1:
                    ev.reason = 41;
                    break;
                default:
                    ev.reason = -2;
                    break;
                }
                ((a2dp_slotFn)streams[ref->idx].fn)(&ev, streams[ref->idx].ctx);
                ret = -1;
            }
        }
    }
    return ret;
}

static __inline__ int a2dp_writeMediaDisconnect(struct a2dp_wmsg *msg, struct a2dp_ref *ref)
{
    int ret = 1;
    struct a2dp_wev ev;
    struct a2dp_slot *streams = 0;
    struct a2dp_sconn *dev;
    int r;

    if (ref->type == 1)
        streams = a2dp_sinkStreams;
    else if (ref->type == 0)
        streams = a2dp_srcStreams;
    else
        ret = -1;
    if (ret == 1) {
        dev = streams[ref->idx].active;
        if (dev == 0)
            ret = -1;
        else {
            dev->resp = msg->resp;
            r = a2dp_connSuspend(dev->conn);
            if (r != 0) {
                ev.type = 13;
                ev.status = 1;
                ev.resp = msg->resp;
                switch (r) {
                case 14:
                    ev.reason = 22;
                    break;
                case 1:
                    ev.reason = 41;
                    break;
                default:
                    ev.reason = -2;
                    break;
                }
                ((a2dp_slotFn)streams[ref->idx].fn)(&ev, streams[ref->idx].ctx);
                ret = 0;
            }
        }
    }
    return ret;
}

static __inline__ int a2dp_writeReject(struct a2dp_wmsg *msg, struct a2dp_ref *ref)
{
    int ret = 1;
    struct a2dp_wev ev;
    struct a2dp_slot *streams = 0;
    struct a2dp_sconn *dev;
    int r;

    if (ref->type == 1)
        streams = a2dp_sinkStreams;
    else if (ref->type == 0)
        streams = a2dp_srcStreams;
    else
        ret = -1;
    if (ret == 1) {
        dev = streams[ref->idx].active;
        if (dev == 0)
            ret = -1;
        else {
            dev->resp = msg->resp;
            r = a2dp_connReject(dev->conn);
            if (r != 0) {
                ev.type = 14;
                ev.status = 1;
                ev.resp = msg->resp;
                switch (r) {
                case 14:
                    ev.reason = 22;
                    break;
                case 1:
                    ev.reason = 41;
                    break;
                default:
                    ev.reason = -2;
                    break;
                }
                ((a2dp_slotFn)streams[ref->idx].fn)(&ev, streams[ref->idx].ctx);
                ret = 0;
            }
        }
    }
    return ret;
}

static __inline__ int a2dp_writeRelease(struct a2dp_wmsg *msg, struct a2dp_ref *ref)
{
    int ret = 1;
    struct a2dp_wev ev;
    struct a2dp_slot *streams = 0;
    struct a2dp_sconn *dev;
    int r;

    if (ref->type == 1)
        streams = a2dp_sinkStreams;
    else if (ref->type == 0)
        streams = a2dp_srcStreams;
    else
        ret = -1;
    if (ret == 1) {
        dev = streams[ref->idx].active;
        if (dev == 0)
            ret = -1;
        else {
            dev->resp = msg->resp;
            r = a2dp_connRelease(dev->conn);
            if (r != 0) {
                ev.type = 15;
                ev.status = 1;
                ev.resp = msg->resp;
                switch (r) {
                case 14:
                    ev.reason = 22;
                    break;
                case 1:
                    ev.reason = 41;
                    break;
                case 12:
                    ev.reason = 41;
                    break;
                default:
                    ev.reason = -2;
                    break;
                }
                ((a2dp_slotFn)streams[ref->idx].fn)(&ev, streams[ref->idx].ctx);
                ret = 0;
            }
        }
    }
    return ret;
}

static __inline__ int a2dp_writeMediaMsg(struct a2dp_wmsg *msg, struct a2dp_ref *ref)
{
    int ret = 1;
    struct a2dp_wev ev;
    struct a2dp_slot *streams = 0;
    void *data = 0;
    int len = 0;
    struct a2dp_sconn *dev;
    int r;

    if (ref->type == 1)
        streams = a2dp_sinkStreams;
    else if (ref->type == 0)
        streams = a2dp_srcStreams;
    else
        ret = -1;
    if (ret == 1) {
        dev = streams[ref->idx].active;
        if (dev == 0)
            ret = -1;
        else {
            dev->resp = msg->resp;
            btaudio_decodeHex(msg->str, &data, &len);
            r = a2dp_connMediaMsg(dev->conn, data, len);
            if (r != 0) {
                ev.type = 5;
                ev.status = 1;
                ev.resp = msg->resp;
                switch (r) {
                case 14:
                    ev.reason = 22;
                    break;
                case 1:
                    ev.reason = 41;
                    break;
                default:
                    ev.reason = -2;
                    break;
                }
                ((a2dp_slotFn)streams[ref->idx].fn)(&ev, streams[ref->idx].ctx);
                ret = 0;
            }
        }
    }
    return ret;
}

static __inline__ int a2dp_writeMediaAbort(struct a2dp_wmsg *msg, struct a2dp_ref *ref)
{
    int ret = 1;
    struct a2dp_wev ev;
    struct a2dp_slot *streams = 0;
    struct a2dp_sconn *dev;
    int r;

    if (ref->type == 1)
        streams = a2dp_sinkStreams;
    else if (ref->type == 0)
        streams = a2dp_srcStreams;
    else
        ret = -1;
    if (ret == 1) {
        dev = streams[ref->idx].active;
        if (dev == 0)
            ret = -1;
        else {
            dev->resp = msg->resp;
            r = a2dp_connMediaAbort(dev->conn);
            if (r != 0) {
                ev.type = 5;
                ev.status = 1;
                ev.resp = msg->resp;
                switch (r) {
                case 14:
                    ev.reason = 22;
                    break;
                case 1:
                    ev.reason = 41;
                    break;
                default:
                    ev.reason = -2;
                    break;
                }
                ((a2dp_slotFn)streams[ref->idx].fn)(&ev, streams[ref->idx].ctx);
                ret = 0;
            }
        }
    }
    return ret;
}

static __inline__ int a2dp_writeMediaDiscover(struct a2dp_wmsg *msg, struct a2dp_ref *ref)
{
    int ret = 1;
    struct a2dp_wev ev;
    struct a2dp_slot *streams = 0;
    struct a2dp_sconn *dev;
    int r;

    if (ref->type == 1)
        streams = a2dp_sinkStreams;
    else if (ref->type == 0)
        streams = a2dp_srcStreams;
    else
        ret = -1;
    if (ret == 1) {
        dev = streams[ref->idx].active;
        if (dev == 0)
            ret = -1;
        else {
            dev->resp = msg->resp;
            r = a2dp_connMediaDiscover(dev->conn);
            if (r != 0) {
                ev.type = 5;
                ev.status = 1;
                ev.resp = msg->resp;
                switch (r) {
                case 14:
                    ev.reason = 22;
                    break;
                case 1:
                    ev.reason = 41;
                    break;
                default:
                    ev.reason = -2;
                    break;
                }
                ((a2dp_slotFn)streams[ref->idx].fn)(&ev, streams[ref->idx].ctx);
                ret = 0;
            }
        }
    }
    return ret;
}

static __inline__ int a2dp_writeDisconnect(struct a2dp_wmsg *msg, struct a2dp_ref *ref)
{
    int ret = 1;
    struct a2dp_wev ev;
    struct a2dp_slot *streams = 0;
    struct a2dp_sconn *dev;
    int r;

    if (ref->type == 1)
        streams = a2dp_sinkStreams;
    else if (ref->type == 0)
        streams = a2dp_srcStreams;
    else
        ret = -1;
    if (ret == 1) {
        dev = streams[ref->idx].active;
        if (dev == 0)
            ret = -1;
        else {
            dev->resp = msg->resp;
            r = a2dp_connDisconnect(dev->conn);
            if (r != 0) {
                ev.type = 5;
                ev.status = 1;
                ev.resp = msg->resp;
                switch (r) {
                case 14:
                    ev.reason = 22;
                    break;
                case 12:
                    ev.reason = 41;
                    break;
                default:
                    ev.reason = -2;
                    break;
                }
                ((a2dp_slotFn)streams[ref->idx].fn)(&ev, streams[ref->idx].ctx);
                ret = 0;
            }
        }
    }
    return ret;
}

int a2dp_streamWrite(struct bt_ioh *h, struct a2dp_wmsg *msg, int flags)
{
    struct a2dp_ref *ref;
    int ret = -1;
    int type;
    int idx;

    if (h == 0)
        return -1;
    if (msg == 0)
        return -1;
    if (a2dp_srcActive == 0 && a2dp_sinkActive == 0)
        return -1;
    ref = h->handler;
    type = msg->type;
    idx = ref->idx;
    switch (type) {
    case 0:
        ret = a2dp_writeAbortAddr(ref, msg);
        break;
    case 1:
        ret = a2dp_writeDiscoverAddr(ref, msg);
        break;
    case 2:
        ret = a2dp_writeAbort(msg, ref);
        break;
    case 3:
        ret = a2dp_writeDiscover(msg, ref);
        break;
    case 4:
        ret = a2dp_writeConnect(msg, ref);
        break;
    case 5:
        ret = a2dp_writeSendMsg(msg, ref);
        break;
    case 6:
        ret = a2dp_writeMediaClose(msg, ref);
        break;
    case 7:
        ret = a2dp_writeMediaOpen(msg, ref);
        break;
    case 8:
        ret = a2dp_writeMediaOpenDiscover(msg, ref);
        break;
    case 9:
        ret = a2dp_writeMediaDisconnect(msg, ref);
        break;
    case 10:
        ret = a2dp_writeReject(msg, ref);
        break;
    case 11:
        ret = a2dp_writeRelease(msg, ref);
        break;
    case 12:
        ret = a2dp_writeMediaMsg(msg, ref);
        break;
    case 13:
        ret = a2dp_writeMediaAbort(msg, ref);
        break;
    case 14:
        ret = a2dp_writeMediaDiscover(msg, ref);
        break;
    case 15:
        ret = a2dp_writeDisconnect(msg, ref);
        break;
    default:
        ret = -1;
        break;
    }
    a2dp_dbg_conn("swrite", type, idx, ret);
    return ret;
}
