/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btvnd.h"

struct btvnd_evt {
    unsigned char code;
    unsigned char *data;
};

struct btvnd_cmd2 {
    int status;
    int f4;
    struct btvnd_evt *evt;
};

extern unsigned char btvnd_cmd[] __asm__("d_083d3628");
extern unsigned char btvnd_baudDiv[] __asm__("d_083d3633");
extern unsigned char btvnd_retry __asm__("d_083d3734");

unsigned short le16_get(const unsigned char *p) __asm__("FUN_081ea06c");
void le16_put(unsigned char *p, unsigned short v) __asm__("FUN_081ea08a");
int getSpeedOption(int def);
int btvnd_setBaud(unsigned short baud) __asm__("FUN_08212d08") __attribute__((nothrow));
int bt_coreQueue(unsigned short op, unsigned char f, void *m, int now) __asm__("FUN_081ea4c4");
void bt_coreOpDone(unsigned short op) __asm__("FUN_081ea7a8");
void btvnd_cmdDone1(unsigned char ev, struct btvnd_cmd2 *c) __asm__("FUN_08212de4");

void btvnd_cmdDone1(unsigned char ev, struct btvnd_cmd2 *c)
{
    int status = c->status;
    struct btvnd_evt *e;
    unsigned char *data;
    unsigned char kind;

    if (ev == 1 && le16_get(c->evt->data + 1) == 0x0c03) {
        if (c->status == 0) {
            btvnd_op = 0xfc05;
            bt_coreQueue(btvnd_op, 0, btvnd_cmd, 1);
        } else {
            btvnd_state = 3;
            btvnd_cb(1, 1);
        }
        return;
    }
    e = c->evt;
    data = e->data;
    if ((ev ^ 1) == 0 && e->code == 14) {
        switch (le16_get(data + 1)) {
        case 0xfc05:
            kind = btvnd_state == 3 ? 1 : 2;
            if (status != 0) {
                btvnd_cb(kind, status);
            } else if (le16_get(data + 1) == 0x5724) {
                if (btvnd_state == 3) {
                    btvnd_retry = 0;
                    status = btvnd_setBaud(getSpeedOption(115));
                    if (status != 2)
                        btvnd_cb(kind, status);
                } else
                    btvnd_setBaud(115);
            } else if (btvnd_state == 3) {
                btvnd_cmd[11] = ev;
                bt_coreQueue(0xfc26, 1, btvnd_cmd, 1);
            } else
                btvnd_cb(kind, 0);
            break;
        case 0xfc06:
            kind = btvnd_state == 3 ? 1 : 2;
            if (++btvnd_retry < 2) {
                if (status != 0)
                    btvnd_cb(kind, status);
                else
                    bt_coreOpDone(btvnd_state == 3 ? getSpeedOption(115) : 115);
            } else if (status == 0 && btvnd_state == 3) {
                btvnd_cmd[11] = ev;
                bt_coreQueue(0xfc04, 1, btvnd_cmd, 1);
            } else
                btvnd_cb(kind, status);
            break;
        case 0xfc04:
        case 0xfc26:
            btvnd_cmd[11] = 1;
            bt_coreQueue(0xfc02, 1, btvnd_cmd, 1);
            break;
        case 0xfc02:
            le16_put(btvnd_baudDiv, 0x160);
            bt_coreQueue(0x0c26, 2, btvnd_baudDiv - 11, 1);
            break;
        case 0x0c26:
            if (btvnd_state == 3)
                btvnd_cb(1, status);
            else
                btvnd_cb(2, status);
            break;
        }
    }
}
