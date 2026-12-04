/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btio.h"

struct btio_chBuf {
    struct dl dl;
    void *data;
    unsigned short len;
};

struct btio_chEv {
    unsigned char code;
    char pad1[7];
    unsigned short len;
    char padA[2];
    void *data;
};

typedef int (*btio_chHandler)(struct btio_dev *d, struct btio_chEv *e);

extern btio_chHandler const btio_chTable[][3][2] __asm__("d_08390d74");

void btio_lock(int h) __asm__("FUN_0820e670");
void btio_unlock(int h) __asm__("FUN_0820e67e");
void btio_chIdle(int h) __asm__("FUN_0820e68c");
void btio_chTxDone(int h, void *data, unsigned short n) __asm__("FUN_0820e7a8");
int btio_chRxPut(int h, void *data, unsigned short *n) __asm__("FUN_0820e704");
void btio_chNotify(int h, int ev) __asm__("FUN_0820e800");
void btio_txKick(struct btio_dev *d) __asm__("FUN_08226e20");
int bt_chSendTest(void *c, unsigned char n) __asm__("FUN_081f401c");
int bt_chFlowSet(void *c, void *arg, int later) __asm__("FUN_081f40ac");

void btio_chEvent(unsigned char *ch, struct btio_chEv *e) __asm__("FUN_08226f2c");

static void btio_chHandle(struct btio_dev *d, struct btio_chEv *e)
{
    unsigned short n;

    switch (e->code) {
    case 6:
        btio_chTxDone(d->f0, ((struct btio_chBuf *)e->data)->data, ((struct btio_chBuf *)e->data)->len);
        dl_insertHead(&d->q, e->data);
        btio_txKick(d);
        btio_chNotify(d->f0, 3);
        break;
    case 5:
        n = e->len;
        d->f9e--;
        btio_chRxPut(d->f0, e->data, &n);
        if (n < e->len) {
            d->f90 |= 2;
            bt_chSendTest(&d->ch, d->f90);
        }
        btio_chNotify(d->f0, 4);
        break;
    case 9:
        btio_chIdle(d->f0);
    case 8:
        memcpy(&d->f92, e->data, 8);
        break;
    case 13:
        btio_chIdle(d->f0);
        break;
    case 12:
        d->f8c = ((unsigned char *)e->data)[0];
        d->f8d = ((unsigned char *)e->data)[1];
        break;
    case 14:
        d->f90 |= *(unsigned char *)e->data;
        break;
    case 17:
        e = 0;
        break;
    case 10:
        bt_chFlowSet(&d->ch, &d->f92, 0);
        break;
    }
}

void btio_chEvent(unsigned char *ch, struct btio_chEv *e)
{
    struct btio_dev *d = (struct btio_dev *)(ch - 8);
    unsigned char fl = d->flags & 1;
    unsigned char up = d->up;

    btio_lock(d->f0);
    if (btio_chTable[up][d->excl][fl](d, e) == 0)
        btio_chHandle(d, e);
    btio_unlock(d->f0);
}
