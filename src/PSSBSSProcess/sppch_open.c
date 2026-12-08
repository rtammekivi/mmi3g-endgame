/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sppch.h"

extern struct sppch_chan sppch_ch[2] __asm__("d_083d592c");

struct sppch_rfev {
    unsigned char type;
    unsigned char f1;
    char pad2[2];
    void *f4;
    void *f8;
    unsigned char fc;
    char padd[19];
};

int sppch_alloc(unsigned char *out) __asm__("FUN_081e8450");
int sppch_rfOpen(void *p, void *dev, void *param, void **h) __asm__("FUN_081f0514");
void sppch_rfEvent(struct sppch_rfev *ev) __asm__("FUN_081e8d88");

int sppch_open(unsigned char *idx, void *dev, void *param) __asm__("FUN_081e9144");

int sppch_open(unsigned char *idx, void *dev, void *param)
{
    int ret;
    struct sppch_rfev ev;

    if (idx == 0)
        return 18;
    if (dev == 0)
        return 18;
    ret = 1;
    if (sppch.f0 != 0) {
        unsigned char z = 0;
        ret = sppch_alloc(idx);
        if (ret == 0) {
            sppch.ch[*idx].f8 = 1;
            sppch.ch[*idx].f10 = ret;
            ret = sppch_rfOpen(sppch_ch[*idx].f1a8, dev, param, &sppch_ch[*idx].f1a4);
            if (ret == 0) {
                ev.type = 7;
                ret = 2;
                ev.f1 = z;
                ev.f4 = sppch_ch[*idx].f1a8;
                ev.f8 = sppch.ch[*idx].f1a4;
                __asm__ volatile ("" : : "r" (ret));
                sppch_rfEvent(&ev);
            } else if (ret == 2)
                sppch.ch[*idx].state = 1;
            else {
                sppch.ch[*idx].state = z;
                z = 1;
                sppch.ch[*idx].inuse = 0;
            }
        }
    }
    return ret;
}
