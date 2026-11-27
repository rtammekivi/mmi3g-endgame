/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
#include "btio.h"

void btio_nop1(void) __asm__("FUN_0820e670");
void btio_nop2(void) __asm__("FUN_0820e67e");
void btio_nop3(void) __asm__("FUN_0820e68c");
unsigned short btio_rxCount(struct btio_dev *d) __asm__("FUN_0820e69a");
int btio_rxRead(struct btio_dev *d, int a, short *n) __asm__("FUN_0820e6b4");
int btio_txConsume(struct btio_dev *d, int a, short *n) __asm__("FUN_0820e6dc");
int btio_rxConsume(struct btio_dev *d, int a, short *n) __asm__("FUN_0820e704");
int btio_txReset(struct btio_dev *d) __asm__("FUN_0820e72c");
unsigned short btio_rxFree(struct btio_dev *d) __asm__("FUN_0820e74c");

void btio_nop1(void)
{
}

void btio_nop2(void)
{
}

void btio_nop3(void)
{
}

unsigned short btio_rxCount(struct btio_dev *d)
{
    return d->rx->count;
}

int btio_rxRead(struct btio_dev *d, int a, short *n)
{
    *n = ring_read(d->rx, a, *n);
    return 0;
}

int btio_txConsume(struct btio_dev *d, int a, short *n)
{
    *n = ring_consume(d->tx, a, *n);
    return 0;
}

int btio_rxConsume(struct btio_dev *d, int a, short *n)
{
    *n = ring_consume(d->rx, a, *n);
    return 0;
}

int btio_txReset(struct btio_dev *d)
{
    ring_reset(d->tx);
    return 0;
}

unsigned short btio_rxFree(struct btio_dev *d)
{
    struct btio_ring *r = d->rx;

    return r->end - r->start - r->count;
}
