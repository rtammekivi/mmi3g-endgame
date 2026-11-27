/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btos.h"

struct bt_link {
    unsigned char pad[40];
    unsigned char b40;
    unsigned char pad41[3];
    void *f44;
};

struct bt_conn {
    int f0;
    void *buf;
    void *f8;
    unsigned char f12;
    unsigned char pad13[3];
    void *data;
};

struct bt_slot {
    void *key;
    struct bt_conn *conn;
};

struct bt_close_event {
    unsigned char type;
    unsigned char status;
    unsigned char pad[6];
    void *link;
};

int bt_isValidUtf8(const char *s) __asm__("FUN_08200f48");
int bt_linkOpen(void *buf, void *h, int a) __asm__("FUN_081e09b8");
struct bt_slot *bt_getSlots(void) __asm__("FUN_081d5ebc");
int bt_notifyHandlers(void *arg) __asm__("FUN_081d5e68");

void bt_onClose(struct bt_close_event *ev) __asm__("FUN_081d5ed0");

static inline void bt_findSlot(void *key, struct bt_conn ***out)
{
    struct bt_slot *s = bt_getSlots();
    int i;

    for (i = 0; i < 7; i++)
        if (s->conn && s->key == key) {
            *out = &s->conn;
            break;
        }
}

static inline void bt_freeConn(struct bt_conn **slot)
{
    struct bt_conn *c = *slot;

    if (c) {
        if (c->buf) {
            internStarRec_PAL_free(c->buf);
            c->buf = 0;
        }
        if (c->data) {
            internStarRec_PAL_free(c->data);
            c->data = 0;
        }
        internStarRec_PAL_free(*slot);
        *slot = 0;
    }
}

void bt_onClose(struct bt_close_event *ev)
{
    struct bt_conn **slot;
    struct bt_conn *c;
    int r;

    bt_findSlot(ev->link, &slot);
    c = *slot;
    if (ev->type != 17)
        return;
    r = bt_isValidUtf8(((struct bt_link *)ev->link)->f44);
    if (ev->status == 0 && r == 1) {
        c->f8 = ((struct bt_link *)ev->link)->f44;
        c->f12 = ((struct bt_link *)ev->link)->b40;
        bt_linkOpen(c->buf, ((struct bt_link *)ev->link)->f44, 0);
    } else {
        c->f8 = 0;
        c->f12 = 0;
    }
    bt_notifyHandlers(c);
    bt_freeConn(slot);
}
