/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btpool.h"

int btp_subState(struct btp_sub *s) __asm__("FUN_0821ca70");
int btp_subAccept(void *d, struct btp_sub *s, unsigned char a, unsigned char b) __asm__("FUN_0821c4c0");
int btp_subConnect(void *d, struct btp_sub *s, unsigned char id, void *a, void *b) __asm__("FUN_0821c3e4");
int btp_subSetMode(void *d, unsigned char m) __asm__("FUN_0821c38c");
int btp_subRelease(struct btp_sub *s) __asm__("FUN_0821c658");
unsigned char btp_subSend(struct btp_sub *s, struct btpool_buf *b) __asm__("FUN_0821c96c");
void btp_notify(struct btp_conn *c, struct btp_ev *e) __asm__("FUN_08214b3c");
void bt_timerStart(struct bt_timer *t, unsigned int ms, int lock) __asm__("FUN_081e99e8");

int btp_accept(struct btp_conn *c, unsigned char a, unsigned char b) __asm__("FUN_08214184");
int btp_connect(struct btp_conn *c, void *a, void *b) __asm__("FUN_082141c4");
int btp_setMode(struct btp_conn *c) __asm__("FUN_08214240");
void btp_timeout(struct bt_timer *t) __asm__("FUN_08214288");
int btp_release(struct btp_conn *c, int now) __asm__("FUN_082142c8");
int btp_status(struct btp_conn *c) __asm__("FUN_08214368");
void *btp_info(struct btp_conn *c) __asm__("FUN_082143c8");
void *btp_userData(struct btp_conn *c) __asm__("FUN_08214414");
int btp_send(struct btp_conn *c, struct btpool_buf *b) __asm__("FUN_0821444c");

int btp_accept(struct btp_conn *c, unsigned char a, unsigned char b)
{
    int ret;

    if (c == 0)
        return 18;
    ret = btp_subAccept(c->dev->sub, &c->sub, a, b);
    if (ret == 2)
        c->dev->pending = c;
    return ret;
}

int btp_connect(struct btp_conn *c, void *a, void *b)
{
    int ret;
    int s;

    if (c == 0)
        return 18;
    if (a == 0)
        return 18;
    s = btp_subState(&c->sub);
    ret = 1;
    if (s == 0 && c->peer != 0) {
        ret = btp_subConnect(c->dev->sub, &c->sub, c->peer->id, a, b);
        if (ret == 2)
            c->dev->pending = c;
    }
    return ret;
}

int btp_setMode(struct btp_conn *c)
{
    int ret = 17;

    if (c == 0)
        return 18;
    if (c->dev != 0) {
        ret = btp_subSetMode(c->dev->sub, c->sub.fb);
        if (ret == 2)
            c->flags = 32;
    }
    return ret;
}

void btp_timeout(struct bt_timer *t)
{
    struct btp_conn *c = t->owner;
    struct btp_ev e;

    if (c->dev != 0) {
        e.f14 = 0;
        e.fc = e.f10 = 0;
        c->flags |= 4;
        btp_notify(c, &e);
    }
}

int btp_release(struct btp_conn *c, int now)
{
    unsigned int s;
    int ret;

    if (c == 0)
        return 18;
    if (c->dev == 0)
        return 17;
    if (now == 0)
        c->flags |= 64;
    else
        c->flags &= ~64;
    s = btp_subState(&c->sub);
    if (s - 2 <= 1) {
        c->flags |= 4;
        ret = btp_subRelease(&c->sub);
    } else if (now == 0) {
        ret = 0;
    } else {
        c->timer.owner = c;
        c->timer.cb = btp_timeout;
        bt_timerStart(&c->timer, 1, 1);
        ret = 2;
    }
    return ret;
}

int btp_status(struct btp_conn *c)
{
    if (c == 0)
        return 18;
    switch (btp_subState(&c->sub)) {
    case 0:
        if (c->peer == 0)
            return 0;
        return 1;
    case 1:
    case 2:
    case 4:
    case 5:
        return 2;
    case 3:
        return 3;
    }
    return 0xff;
}

void *btp_info(struct btp_conn *c)
{
    void *ret = 0;

    if (c != 0 && dl_contains(&btpool_bufs.used, &c->link) != 0 && btp_subState(&c->sub) != 0)
        ret = c->f58;
    return ret;
}

void *btp_userData(struct btp_conn *c)
{
    void *ret = 0;

    if (c != 0 && dl_contains(&btpool_bufs.used, &c->link) != 0)
        ret = c->sub.f1c;
    return ret;
}

int btp_send(struct btp_conn *c, struct btpool_buf *b)
{
    if (c == 0)
        return 18;
    if (b == 0)
        return 18;
    if (b->data == 0)
        return 18;
    if (c->sub.state != 3)
        return 17;
    b->fe &= 1;
    b->f10 = 0;
    return btp_subSend(&c->sub, b);
}
