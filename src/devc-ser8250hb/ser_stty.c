#include <stdlib.h>
#include "ser8250hb.h"

static inline int get_last_br(DEV8250 *dev, uint16_t *mul, uint16_t *div, int baud)
{
	int i;

	for (i = 0; i < 8; i++) {
		if (dev->last_br[i].baud == baud) {
			*mul = dev->last_br[i].div.mul;
			*div = dev->last_br[i].div.div;
			if (++dev->last_br[i].count == 0)
				dev->last_br[i].count = -1;
			return 0;
		}
	}
	return -1;
}

static inline void set_last_br(DEV8250 *dev, uint16_t mul, uint16_t div)
{
	int i = 0;
	struct last_br *p = NULL;
	unsigned min = -1;
	int baud;

	if (dev == NULL) {
		LOG(2, "devc-ser8250hb-set_last_br: NULL pointer argument");
		return;
	}
	baud = dev->tty.baud;
	for (; i < 8; i++) {
		if (dev->last_br[i].baud == 0) {
			p = &dev->last_br[i];
			break;
		}
		if (dev->last_br[i].count <= min) {
			min = dev->last_br[i].count;
			p = &dev->last_br[i];
		}
	}
	if (p != NULL) {
		p->div.mul = mul;
		p->div.div = div;
		p->baud = baud;
		p->count = 1;
	}
}

static inline int get_divisor(DEV8250 *dev, uint16_t *mul, uint16_t *div)
{
	unsigned p1 = 1, q1 = 0, p0 = 0, q0 = 1;
	unsigned num, den, a, p, q, r;

	if (get_last_br(dev, mul, div, dev->tty.baud) == 0)
		return 0;
	num = dev->tty.baud * 16;
	den = dev->clk;
	for (;;) {
		if (den == 0)
			break;
		a = num / den;
		r = num - a * den;
		num = den;
		den = r;
		p = p1 * a + p0;
		q = q1 * a + q0;
		if (q > 0xffff)
			break;
		p0 = p1;
		q0 = q1;
		p1 = p;
		q1 = q;
	}
	*mul = p1;
	*div = q1;
	set_last_br(dev, p1, q1);
	return 0;
}

void set_defaults(TTYINIT *dip)
{
	if (dip == NULL)
		return;
	dip->clk = 1846154;
	dip->div = 16;
}

void ser_stty(DEV8250 *dev)
{
	unsigned lcr = 0;
	volatile uint8_t **port;
	struct divisor d;
	uint16_t mul, div;
	uint8_t c;
	int cflag;
	unsigned fcr;

	if (dev == NULL)
		exit(1);
	port = dev->port;
	if (get_divisor(dev, &d.mul, &d.div) == 0) {
		dev_lock(&dev->tty);
		set_port(port[REG_LC], 0x80, 0x80);
		*(volatile uint16_t *)port[REG_DLL] = d.mul;
		mul = in16(PORT(REG_DLL));
		*(volatile uint16_t *)port[REG_DLH] = d.div;
		div = in16(PORT(REG_DLH));
		set_port(port[REG_LC], 0x80, 0);
		if (d.mul != mul || d.div != div)
			dev->tty.baud = dev->clk / 16 / div * mul;
		dev_unlock(&dev->tty);
	}
	if (dev->clocal && (dev->tty.c_cflag & CLOCAL) == 0)
		tti(&dev->tty, in8(PORT(REG_MS)) & 0x80 ? TTI_CARRIER : TTI_HANGUP);
	dev->clocal = dev->tty.c_cflag & CLOCAL;
	switch (dev->tty.c_cflag & CSIZE) {
	case CS8:
		++lcr;
	case CS7:
		++lcr;
	case CS6:
		++lcr;
	}
	if (dev->tty.c_cflag & CSTOPB)
		lcr |= 4;
	if (dev->tty.c_cflag & PARENB)
		lcr |= 8;
	if ((dev->tty.c_cflag & PARODD) == 0)
		lcr |= 0x10;
	*port[REG_LC] = lcr;
	c = in8(PORT(REG_LC));
	cflag = dev->tty.c_cflag & ~CSIZE;
	dev->tty.c_cflag = cflag;
	switch (c & 3u) {
	case 1:
		dev->tty.c_cflag = cflag | CS6;
		break;
	case 2:
		dev->tty.c_cflag = cflag | CS7;
		break;
	case 3:
		dev->tty.c_cflag = cflag | CS8;
		break;
	}
	if (c & 4)
		dev->tty.c_cflag |= CSTOPB;
	else
		dev->tty.c_cflag &= ~CSTOPB;
	if (c & 8)
		dev->tty.c_cflag |= PARENB;
	else
		dev->tty.c_cflag &= ~PARENB;
	if (c & 0x10)
		dev->tty.c_cflag &= ~PARODD;
	else
		dev->tty.c_cflag |= PARODD;
	if (dev->tty.c_cflag & 2)
		set_port(port[REG_MC], 0x40, 0x40);
	else
		set_port(port[REG_MC], 0x40, 0);
	dev->rx_trigger = dev->tty.fifo & 0xf;
	dev->tx_fifo = dev->tty.fifo >> 4;
	fcr = dev->rx_timeout;
	fcr |= dev->rx_trigger << 8;
	if (dev->fifo_counter)
		fcr |= dev->tx_fifo << 12;
	dev_lock(&dev->tty);
	set_port(port[REG_LC], 0x80, 0x80);
	*(volatile uint16_t *)port[REG_II] = fcr;
	set_port(port[REG_LC], 0x80, 0);
	dev_unlock(&dev->tty);
}
