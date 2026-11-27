/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btvnd.h"
#include "dlist.h"

struct btvnd_timer {
    struct dl dl;
    unsigned int arg;
    void (*cb)(struct btvnd_timer *t);
};

struct btvnd_evt {
    unsigned char code;
    unsigned char *data;
};

struct btvnd_cmd2 {
    int status;
    int f4;
    struct btvnd_evt *evt;
};

extern unsigned short btvnd_baud3 __asm__("d_083d3738");
extern struct btvnd_timer btvnd_timer __asm__("d_083d3610");

unsigned short le16_get(const unsigned char *p) __asm__("FUN_081ea06c");
int getSpeedOption(void);
int btvnd_setBaud3(unsigned short baud) __asm__("FUN_082131e0");
void bt_timerStart(struct btvnd_timer *t, unsigned int ms, int lock) __asm__("FUN_081e99e8");
void bt_coreOpDone(unsigned short op) __asm__("FUN_081ea7a8");
void btvnd_cmdDone3(unsigned char ev, struct btvnd_cmd2 *c) __asm__("FUN_082132c8");
void btvnd_baudTimer3(struct btvnd_timer *t) __asm__("FUN_082133b8");

void btvnd_cmdDone3(unsigned char ev, struct btvnd_cmd2 *c)
{
    int status = c->status;
    struct btvnd_evt *e;
    unsigned char *data;

    if (ev == 1 && le16_get(c->evt->data + 1) == 0x0c03) {
        if (c->status == 0) {
            btvnd_baud3 = getSpeedOption();
            btvnd_setBaud3(btvnd_baud3);
        } else {
            btvnd_state = 3;
            btvnd_cb(1, 1);
        }
        return;
    }
    e = c->evt;
    data = e->data;
    if (ev == 1 && e->code == 14 && le16_get(data + 1) == 0xfc18) {
        if (status == 0) {
            btvnd_timer.arg = btvnd_baud3;
            btvnd_timer.cb = btvnd_baudTimer3;
            bt_timerStart(&btvnd_timer, 100, 1);
        } else if (btvnd_state == 3)
            btvnd_cb(1, status);
        else
            btvnd_cb(2, status);
    }
}

void btvnd_baudTimer3(struct btvnd_timer *t)
{
    bt_coreOpDone(t->arg);
    if (btvnd_state == 3)
        btvnd_cb(1, 0);
    else
        btvnd_cb(2, 0);
}
