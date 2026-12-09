/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btlink.h"

int btlink_devctl(struct btlink_dev *dev, struct btlink_ctl *ctl) __asm__("FUN_081d5550");

static inline int btlink_write(struct btlink_chan *c, const void *p, int n)
{
    int r;
    int ret;

    if (c->f4 != 2)
        return -1;
    if (n > 50)
        n = 50;
    r = bt_sendData(c->handle, (void *)p, (unsigned char)n);
    ret = -1;
    if (r == 2)
        ret = n;
    else if (r == 11)
        ret = 0;
    return ret;
}

static inline int btlink_pair(struct btlink_chan *c, const char *s)
{
    register int ret __asm__("r9");
    struct bt_addr a;
    unsigned i;
    struct btlink_entry *e;

    ret = -1;
    if (s == 0)
        return -1;
    a = bt_str2addr(s);
    if (c->f4 == 0) {
        for (i = 0; i < 2; i++)
            if (btlink_chans[i].state && btlink_addrcmp(&a, 6, btlink_chans[i].addr, 6) && btlink_chans[i].f4 != 0)
                goto fail;
        e = btlink_findByAddr(&a);
        if (e) {
            ret = 0;
            if (bt_respond(e->f10, 1) == 2) {
                c->handle = e->f10;
                ret = 1;
                c->f4 = ret;
                memcpy(c->addr, &a, 6);
                e->used = 0;
            }
        } else {
            ret = 0;
            if (bt_connect(&c->handle, &a, 0) == 2) {
                ret = 1;
                c->f4 = ret;
                memcpy(c->addr, &a, 6);
            }
        }
    }
    goto out;
fail:
    return -1;
out:
    return ret;
}

int btlink_devctl(struct btlink_dev *dev, struct btlink_ctl *ctl)
{
    int ret = -1;
    struct btlink_chan *c = dev->chan;
    int r;

    if (c == 0)
        return -1;
    switch (ctl->cmd) {
    case 0:
        ret = btlink_write(c, ctl->ptr, ctl->arg);
        break;
    case 1:
        ret = btlink_pair(c, ctl->ptr);
        break;
    case 2:
        ret = btlink_connect(c, ctl->ptr);
        break;
    case 3:
        btlink_send(c->handle);
        break;
    case 4: {
        struct btlink_msg m4;
        ret = -1;
        r = bt_command4(c->handle);
        if (r == 1)
            break;
        if (r == 0) {
            m4.type = 6;
            btlink_chanEvent(c, &m4);
        }
        ret = 0;
        break;
    }
    case 5: {
        struct btlink_msg m5;
        ret = -1;
        r = bt_command5(c->handle);
        if (r == 1)
            break;
        if (r == 0) {
            m5.type = 8;
            btlink_chanEvent(c, &m5);
        }
        ret = 0;
        break;
    }
    case 6: {
        struct btlink_msg m6;
        struct btlink_msg m9;
        if (c->f4 == 0 || c->f28 == 1) {
            m6.type = 10;
            m6.arg.s = 0;
            m6.flags = 0;
            btlink_chanEvent(c, &m6);
            ret = 0;
        } else {
            if (c->f36 != 0 && (c->f32 & 0x100) == 0) {
                m9.type = 9;
                m9.arg.s = c->f36;
                m9.flags = c->f32 & 31;
                btlink_chanEvent(c, &m9);
            }
            ret = 0;
        }
        break;
    }
    }
    return ret;
}
