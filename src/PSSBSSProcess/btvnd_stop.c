/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btvnd.h"

extern unsigned char btvnd_cmd[] __asm__("d_083d3628");
extern unsigned char btvnd_cmdData[] __asm__("d_083d3633");
extern unsigned char btvnd_retry __asm__("d_083d3734");
extern unsigned short btvnd_baud __asm__("d_083d3736");
extern unsigned short btvnd_baud3 __asm__("d_083d3738");
extern struct btvnd_seq btvnd_seq2 __asm__("d_083b745c");

int bt_coreQueue(unsigned short op, unsigned char f, void *m, int now) __asm__("FUN_081ea4c4");
void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
int btvnd_setBaud2(unsigned short baud) __asm__("FUN_08213014");
int btvnd_setBaud3(unsigned short baud) __asm__("FUN_082131e0");
int btvnd_setBaud4(unsigned short baud) __asm__("FUN_082133f4");
int btvnd_seq2Load(struct btvnd_seq *s) __asm__("FUN_08213b1c");
int btvnd_stop(void) __asm__("FUN_082134ac");

int btvnd_stop(void)
{
    struct btvnd_step *v;
    int r;
    int t;
    int *p = &t;

    btvnd_state = 4;
    t = getRadioType();
    switch (*p) {
    case 5:
        btvnd_retry = 0;
        return bt_coreQueue(0xfc05, 0, btvnd_cmd, 1);
    case 1:
    case 13:
        if (getRadioType() == 1)
            btvnd_baud = 57;
        else
            btvnd_baud = 115;
        return btvnd_setBaud2(btvnd_baud);
    case 11:
        btvnd_baud3 = 115;
        return btvnd_setBaud3(115);
    case 9:
        return btvnd_setBaud4(9);
    case 15:
        btvnd_state = 4;
        btvnd_seq2.step = 0;
        btvnd_seq2Load(&btvnd_seq2);
        if (btvnd_seq2.cfg->type != 3)
            return 1;
        if (btvnd_seq2.cfg->nsteps == 0) {
            btvnd_state = 0;
            return 0;
        }
        v = btvnd_seq2.cfg->steps;
        btvnd_seq2.cur = v;
        bt_coreUp++;
        if (v->len != 0)
            bt_memcpy(btvnd_cmdData, v->data, v->len);
        r = bt_coreQueue(btvnd_seq2.cur->op, btvnd_seq2.cur->len, btvnd_cmd, 1);
        if (r == 2)
            btvnd_seq2.step++;
        return r;
    default:
        return 0;
    }
}
