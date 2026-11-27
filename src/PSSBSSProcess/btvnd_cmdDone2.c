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
    unsigned char raw[1];
};

struct btvnd_cmd2 {
    int status;
    int f4;
    struct btvnd_evt *evt;
};

extern unsigned short btvnd_baud __asm__("d_083d3736");
extern struct btvnd_timer btvnd_timer __asm__("d_083d3610");

unsigned short le16_get(const unsigned char *p) __asm__("FUN_081ea06c");
int getSpeedOption(void);
int btvnd_setBaud2(unsigned short baud) __asm__("FUN_08213014");
void bt_coreOpDone(unsigned short op) __asm__("FUN_081ea7a8");
void bt_timerStart(struct btvnd_timer *t, unsigned int ms, int lock) __asm__("FUN_081e99e8");
void btvnd_cmdDone2(unsigned char ev, struct btvnd_cmd2 *c) __asm__("FUN_082130c0");
void btvnd_baudTimer(struct btvnd_timer *t) __asm__("FUN_082131c8");

void btvnd_cmdDone2(unsigned char ev, struct btvnd_cmd2 *c)
{
    int status = c->status;
    struct btvnd_evt *e;
    unsigned char *data;

    if (ev == 1 && le16_get(c->evt->data + 1) == 0x0c03) {
        if (c->status == 0) {
            btvnd_baud = getSpeedOption();
            btvnd_setBaud2(btvnd_baud);
        } else {
            btvnd_state = 3;
            btvnd_cb(1, 1);
        }
        return;
    }
    e = c->evt;
    data = e->data;
    if (ev == 1) {
        if (e->code == 14 && le16_get(data + 1) == 0xfc09) {
            if (btvnd_state == 3)
                btvnd_cb(1, status);
            else
                btvnd_cb(2, status);
        }
    } else if (ev == 4) {
        if (le16_get(e->raw) == 0xfc09 && c->status == 0) {
            btvnd_timer.arg = btvnd_baud;
            btvnd_timer.cb = btvnd_baudTimer;
            bt_timerStart(&btvnd_timer, 10, 1);
        }
    }
}
