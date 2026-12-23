#include <stdlib.h>
#include "ser8250hb.h"

static inline unsigned char tto_getchar(TTYDEV *dev, TTYBUF *bup)
{
	unsigned char c;

	c = *bup->tail;
	if (c == '\n' && (dev->c_oflag & (OPOST | ONLCR)) == (OPOST | ONLCR) && (dev->flags & NL_INSERT) == 0) {
		atomic_set(&dev->flags, NL_INSERT);
		c = '\r';
	} else {
		atomic_clr(&dev->flags, NL_INSERT);
		if (++bup->tail >= bup->buff + bup->size)
			bup->tail = bup->buff;
		bup->cnt--;
	}
	return c;
}

int tto(TTYDEV *ttydev, int action, int arg)
{
	TTYBUF *bup = &ttydev->obuf;
	DEV8250 *dev = (DEV8250 *)ttydev;
	volatile uint8_t **port = dev->port;
	uint8_t lsr, msr;
	unsigned c;
	int i;
	uint32_t data;

	switch (action) {
	case TTO_STTY:
		ser_stty(dev);
		return 0;
	case TTO_CTRL:
		if (arg & _SERCTL_BRK_CHG)
			set_port(port[REG_LC], 0x40, arg & _SERCTL_BRK ? 0x40 : 0);
		if (arg & _SERCTL_DTR_CHG)
			set_port(port[REG_MC], 1, arg & _SERCTL_DTR ? 1 : 0);
		if (arg & _SERCTL_RTS_CHG)
			set_port(port[REG_MC], 2, arg & _SERCTL_RTS ? 2 : 0);
		return 0;
	case TTO_LINESTATUS:
		msr = in8(PORT(REG_MS));
		out8(PORT(REG_MS), msr);
		return ((msr << 8) | in8(PORT(REG_MC))) & 0xf003;
	case TTO_DATA:
		break;
	default:
		return 0;
	}
	if (dev->tty.flags & OHW_PAGED)
		return 0;
	dev_lock(&dev->tty);
	if (bup->cnt > 0) {
		lsr = in8(PORT(REG_LS));
		out8(PORT(REG_LS), lsr);
		if ((lsr & 0x20) || (dev->tx_fifo && (arg & 0x80))) {
			if (arg & 0x100) {
				data = 0;
				for (i = 0; i < 4; i++)
					data |= tto_getchar(&dev->tty, bup) << (i * 8);
				dev->tty.un.s.tx_tmr = 3;
				out32(PORT(REG_FIFO32), data);
			} else {
				c = tto_getchar(&dev->tty, bup);
				dev->tty.un.s.tx_tmr = 3;
				out8(PORT(REG_TX), c);
			}
		}
	}
	dev_unlock(&dev->tty);
	return tto_checkclients(&dev->tty);
}

int drain_check(TTYDEV *ttydev, uintptr_t *cnt)
{
	DEV8250 *dev = (DEV8250 *)ttydev;
	volatile uint8_t **port;

	if (dev == NULL)
		exit(1);
	port = dev->port;
	if (dev->tty.obuf.cnt == 0 && (in8(PORT(REG_LS)) & 0x40))
		return 1;
	if (cnt)
		*cnt = 240u / dev->tty.baud + 1;
	return 0;
}
