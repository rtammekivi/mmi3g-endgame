/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct dproto_item {
    char name[68];
    int val;
};

struct dproto_entry {
    char name[0x104];
    struct dproto_item items[5];
};

struct dproto_row {
    char name[0x101];
    char item[0x43];
    int val;
};

struct dproto_sub {
    char pad[40];
    int (*cb)(void *ctx);
    int pending;
    int notify;
    int done;
    int idx;
};

struct dproto {
    struct dproto *self;
    int state;
    int f8;
    int f12;
    int f16;
    int reset;
    int count;
    struct dproto_row *rows;
    int max;
    int arg;
    char ctx[0x167c - 40];
    struct dproto_sub sub;
    struct dproto_entry entries[4];
    int valid[4];
    int cur;
};

struct dproto_ev {
    int type;
    void *data;
    int len;
    int arg;
    int f10;
};

char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
void dproto_Dispatch(struct dproto *h, struct dproto_ev *ev) __asm__("FUN_080ae6c6");
int dproto_Call16a0(struct dproto *h, struct dproto_ev *ev) __asm__("FUN_080ae6e2");

int dproto_Poll(struct dproto *h) __asm__("FUN_080ae818");

int dproto_Poll(struct dproto *h)
{
    struct dproto_ev ev;
    struct dproto_ev ev2;
    struct dproto_entry *e;
    struct dproto_row *row;
    int i;

    if (!h)
        return 3;
    if (h != h->self)
        return 2;
    if (h->sub.cb && h->sub.cb(h->ctx))
        return 2;
    if (h->reset == 1) {
        h->sub.done = h->reset;
        h->reset = 0;
    }
    if (h->sub.done == 1)
        return 0;
    for (i = 0; i < 4; i++) {
        if (h->valid[i] == 1) {
            h->cur = i;
            break;
        }
    }
    if (i == 4) {
        if (h->sub.pending == 1) {
            ev2.type = 5;
            h->sub.pending = 0;
            h->cur = 0;
            ev2.data = h->entries;
            ev2.len = 4;
            if (dproto_Call16a0(h, &ev2))
                return 2;
        } else if (h->sub.notify == 1) {
            h->sub.notify = 0;
            h->sub.done = 1;
            ev.type = 4;
            dproto_Dispatch(h, &ev);
        }
        return 0;
    }
    while (h->sub.idx <= 4) {
        row = &h->rows[h->count];
        e = &h->entries[h->cur];
        if (e->items[h->sub.idx].name[0] != 0) {
            if (h->max <= h->count) {
                h->sub.done = 1;
                h->count = 0;
                h->rows = 0;
                h->max = 0;
                ev.type = 3;
                dproto_Dispatch(h, &ev);
                break;
            }
        } else {
            h->sub.idx = 5;
            break;
        }
        StarRec_PAL_strcpy(row->name, e->name);
        StarRec_PAL_strcpy(row->item, e->items[h->sub.idx].name);
        row->val = e->items[h->sub.idx].val;
        ev.arg = h->arg;
        ev.type = 2;
        ev.len = h->count;
        dproto_Dispatch(h, &ev);
        h->count++;
        h->sub.idx++;
    }
    if (h->sub.idx == 5) {
        h->valid[h->cur] = 0;
        h->sub.idx = 0;
    }
    return 0;
}
