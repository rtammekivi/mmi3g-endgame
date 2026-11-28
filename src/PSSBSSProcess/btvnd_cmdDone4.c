/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btvnd.h"
#include "dlist.h"

struct btvnd_timer {
    struct dl dl;
    unsigned int arg;
    int (*cb)(void);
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

extern struct btvnd_timer btvnd_timer __asm__("d_083d3610");
extern int btvnd_cfgPending __asm__("d_083b7474");
extern unsigned char btvnd_cmdData[] __asm__("d_083d3633");
extern const unsigned char btvnd_cfgData2[] __asm__("d_083b742c");

unsigned short le16_get(const unsigned char *p) __asm__("FUN_081ea06c");
int getSpeedOption(void);
int btvnd_setBaud4(unsigned short baud) __asm__("FUN_082133f4");
void bt_coreOpDone(unsigned short op) __asm__("FUN_081ea7a8");
void bt_timerStart(struct btvnd_timer *t, unsigned int ms, int lock) __asm__("FUN_081e99e8");
void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
int bt_coreQueue(unsigned short op, unsigned char f, void *m, int now) __asm__("FUN_081ea4c4");
int btvnd_sendCfg(void) __asm__("FUN_08213900");
void btvnd_cmdDone4(unsigned char ev, struct btvnd_cmd2 *c) __asm__("FUN_082135f4");

void btvnd_cmdDone4(unsigned char ev, struct btvnd_cmd2 *c)
{
    int status = c->status;
    struct btvnd_evt *e;
    unsigned char *data;
    unsigned short op;

    if (ev == 1 && le16_get(c->evt->data + 1) == 0x0c03) {
        if (c->status == 0) {
            btvnd_setBaud4(getSpeedOption());
        } else {
            btvnd_state = 3;
            btvnd_cb(1, 1);
        }
        return;
    }
    e = c->evt;
    data = e->data;
    if (ev == 1 && e->code == 14) {
        if (le16_get(data + 1) == 0xfd01) {
            if (status == 0) {
                if (btvnd_state == 3)
                    bt_coreOpDone(getSpeedOption());
                else
                    bt_coreOpDone(9);
            }
            if (btvnd_state == 3) {
                if (status == 0) {
                    btvnd_timer.cb = btvnd_sendCfg;
                    bt_timerStart(&btvnd_timer, 10, 1);
                } else
                    btvnd_cb(1, status);
            } else
                btvnd_cb(2, status);
        } else if ((op = le16_get(data + 1)) == 0xfc0a) {
            if (status == 0) {
                if (btvnd_cfgPending == 1) {
                    btvnd_cfgPending = 0;
                    bt_memcpy(btvnd_cmdData, btvnd_cfgData2, 21);
                    bt_coreQueue(op, 21, btvnd_cmdData - 11, 1);
                } else {
                    btvnd_cfgPending = 1;
                    btvnd_cb(1, 0);
                }
            } else
                btvnd_cb(1, status);
        }
    }
}
