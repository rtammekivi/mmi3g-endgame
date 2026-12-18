/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btlink.h"

void btlink_hciEvent(struct btlink_hci_event *ev) __asm__("FUN_081d5074");
void a2dp_dbg_conn(const char *tag, int a, int b, int c);
int sppch_inuse(unsigned char idx);

static inline struct btlink_chan *btlink_findChan(unsigned char handle)
{
    struct btlink_chan *chan;
    int i;

    for (i = 0, chan = btlink_chans; i < 2; i++, chan++)
        if (chan->state == 1 && chan->handle == handle)
            break;
    if (i == 2)
        chan = 0;
    return chan;
}

static inline struct btlink_entry *btlink_findEntry(unsigned char handle)
{
    struct btlink_entry *e;
    int i;

    for (i = 0, e = btlink_entries; i < 2; i++, e++)
        if (e->used == 1 && e->f10 == handle)
            break;
    if (i == 2)
        e = 0;
    return e;
}

static inline struct btlink_entry *btlink_allocEntry(void)
{
    struct btlink_entry *e;
    int i;

    for (i = 0, e = btlink_entries; i < 2; i++, e++)
        if (e->used == 0) {
            e->used = 1;
            break;
        }
    if (i == 2)
        e = 0;
    return e;
}

void btlink_hciEvent(struct btlink_hci_event *ev)
{
    struct btlink_chan *chan;
    struct btlink_entry *e;
    struct btlink_msg msg;

    chan = btlink_findChan(ev->handle);
    if ((ev->type != 27 && ev->type != 28) || !sppch_inuse(ev->handle))
        a2dp_dbg_conn("sppev", ev->type, ev->handle, ev->arg);
    StarRec_PAL_memset(&msg, 0, sizeof msg);
    switch (ev->type) {
    case 1:
        if (chan) {
            int st = ev->status;
            int v;
            if (st == 0) {
                v = ev->u.i;
                msg.type = st;
                chan->f12 = v;
                chan->f4 = 2;
            } else {
                chan->f4 = 0;
                msg.type = 1;
                switch (ev->reason) {
                case 4:
                    msg.arg.i = 4;
                    break;
                case 19:
                    msg.arg.i = 19;
                    break;
                default:
                    msg.arg.i = 0;
                    break;
                }
            }
            btlink_chanEvent(chan, &msg);
        }
        if (ev->status != 0)
            return;
        btlink_dispatch(35, ev->u.ptr + 60);
        break;
    case 2:
        if (chan) {
            int a;

            msg.type = 2;
            a = ev->arg;
            chan->f4 = 0;
            msg.arg.i = a;
            btlink_chanEvent(chan, &msg);
            chan->f28 = 0;
            chan->f32 = 0x100;
            chan->f36 = 0;
        } else {
            e = btlink_findEntry(ev->handle);
            if (e)
                e->used = 0;
        }
        btlink_dispatch(36, ev->u.ptr + 60);
        break;
    case 3:
        e = btlink_allocEntry();
        if (e == 0) {
            bt_respond(ev->handle, 0);
            return;
        }
        memcpy(e->addr, ev->u.ptr + 60, 6);
        e->f10 = ev->handle;
        btlink_dispatch(34, e->addr);
        break;
    case 4:
        if (chan == 0 || ev->status == 1)
            return;
        chan->f28 = ev->status == 1;
        chan->f32 &= ~0x100;
        if (ev->u.mask & 1)
            chan->f32 |= 1;
        if (ev->u.mask & 2)
            chan->f32 |= 2;
        if (ev->u.mask & 4)
            chan->f32 |= 4;
        if (ev->u.mask & 8)
            chan->f32 |= 8;
        if (ev->u.mask & 16)
            chan->f32 |= 16;
        if (chan->f36 != 0) {
            msg.type = 9;
            msg.arg.s = chan->f36;
            msg.flags = chan->f32 & 31;
            btlink_chanEvent(chan, &msg);
        }
        break;
    case 6:
        if (chan == 0)
            break;
        if (ev->status != 1) {
            chan->f28 = 0;
            chan->f36 = ev->u.w.f2;
            if ((chan->f32 & 0x100) == 0) {
                msg.type = 9;
                msg.arg.s = chan->f36;
                msg.flags = chan->f32 & 31;
                btlink_chanEvent(chan, &msg);
            }
        } else {
            msg.type = 10;
            chan->f28 = 1;
            msg.arg.s = 0;
            msg.flags = 0;
            btlink_chanEvent(chan, &msg);
        }
        break;
    case 5:
        if (chan == 0 || ev->status == 1)
            break;
        if (ev->u.mode == 1)
            chan->f32 |= 64;
        if (ev->u.mode == 2)
            chan->f32 |= 128;
        break;
    case 9:
        if (chan) {
            msg.type = ev->status == 0 ? 6 : 7;
            btlink_chanEvent(chan, &msg);
        }
        break;
    case 10:
        if (chan) {
            msg.type = 8;
            btlink_chanEvent(chan, &msg);
        }
        break;
    case 12:
    case 13:
        ev->u.str.name[ev->u.str.len] = 0;
        break;
    case 27:
        btlink_chanData(chan, ev->u.w.f4, ev->u.ptr);
        break;
    case 28:
        if (chan) {
            if (ev->status == 0)
                msg.type = 3;
            else
                msg.type = 4;
            btlink_chanEvent(chan, &msg);
        }
        break;
    }
}
