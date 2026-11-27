/* cflags: -gcc=2.95 -O -fno-delayed-branch */
#include "iochar.h"

int tti_flags(TTYDEV *dev, int c) __asm__("FUN_082349c0");
int tti_putc(TTYDEV *dev, unsigned char c) __asm__("FUN_08234ae0");

int tti(TTYDEV *dev, unsigned c)
{
	unsigned hw = dev->power.pmd.cur_attr->drvprivate.flags;
	int status = 0;
	unsigned key;

	if (!(dev->c_cflag & CREAD))
		return 0;
	if ((key = c & 0xff00) != 0) {
		switch (key) {
		case TTI_BREAK:
			atomic_set(&dev->flags, EVENT_NOTIFY_OBAND);
			if (dev->c_iflag & IGNBRK)
				return 0;
			if (dev->verbose > 2)
				tti_flags(dev, key);
			if (ttyctrl.flags & 1) {
				DebugKDBreak();
				return 0;
			}
			if (dev->c_iflag & BRKINT) {
				atomic_set(&dev->flags, EVENT_SIGBRK);
				return 1;
			}
			if (dev->c_iflag & PARMRK) {
				status |= tti_putc(dev, 0xff);
				status |= tti_putc(dev, 0);
			}
			c = 0;
			break;
		case TTI_INTR:
			if (dev->verbose > 2)
				tti_flags(dev, key);
			atomic_set(&dev->flags, EVENT_SIGBRK);
			return 1;
		case TTI_QUIT:
			atomic_set(&dev->flags, EVENT_SIGQUIT);
			return 1;
		case TTI_SUSP:
			atomic_set(&dev->flags, EVENT_SIGSUSP);
			return 1;
		case TTI_OVERRUN:
			c = 0;
		case TTI_FRAME:
		case TTI_PARITY:
			atomic_set(&dev->flags, EVENT_NOTIFY_OBAND);
			if (dev->c_iflag & INPCK) {
				if (dev->c_iflag & IGNPAR)
					return 0;
				status |= tti_flags(dev, key);
				if (dev->c_iflag & PARMRK) {
					status |= tti_putc(dev, 0xff);
					status |= tti_putc(dev, 0);
				} else
					c = 0;
			}
			break;
		case TTI_CARRIER:
			if (dev->c_cflag & CLOCAL)
				return 0;
			atomic_set(&dev->flags, EVENT_CARRIER);
			return 1;
		case TTI_HANGUP:
			if ((dev->flags & ISAPTY) && (dev->flags & NOTTY)) {
				if (dev->extra->c_cflag & CLOCAL)
					return 0;
				if (*(unsigned *)&dev->attr.rcount)
					atomic_set(&dev->extra->xflags, 2);
			} else {
				if (dev->c_cflag & CLOCAL)
					return 0;
				if (*(unsigned *)&dev->attr.rcount)
					atomic_set(&dev->xflags, 2);
			}
			atomic_set(&dev->flags, EVENT_SIGHUP);
			return 1;
		case TTI_OHW_STOP:
			atomic_set(&dev->flags, OHW_PAGED);
			if (dev->verbose > 2)
				atomic_set(&dev->eflags, 32);
			return 1;
		case TTI_OHW_CONT:
			atomic_clr(&dev->flags, OHW_PAGED);
			if (dev->verbose > 2)
				atomic_set(&dev->eflags, 32);
			if (dev->obuf.cnt && !dev->un.s.tx_tmr && (hw & PM_MODE_HW_TX))
				return tto(dev, TTO_DATA, 0);
			return 0;
		}
	}
	if ((dev->c_iflag & (IXON | ICRNL | IGNCR | INLCR | ISTRIP | PARMRK)) || (dev->c_lflag & (ISIG | ICANON))) {
		if ((dev->c_iflag & IXON) && c) {
			if (c == dev->c_cc[VSTOP]) {
				atomic_set(&dev->flags, OSW_PAGED);
				if (dev->verbose > 2)
					atomic_set(&dev->eflags, 32);
				return 1;
			}
			if ((c == dev->c_cc[VSTART] || (dev->c_iflag & IXANY)) && (dev->flags & OSW_PAGED)) {
				atomic_clr(&dev->flags, OSW_PAGED);
				if (dev->verbose > 2)
					atomic_set(&dev->eflags, 32);
				if (dev->obuf.cnt && !dev->un.s.tx_tmr && (hw & PM_MODE_HW_TX))
					return tto(dev, TTO_DATA, 0) | status;
				return status;
			}
		}
		if ((dev->flags & LITERAL) && (dev->c_lflag & ICANON)) {
			atomic_clr(&dev->flags, LITERAL);
			status |= tti_putc(dev, dev->c_cc[VLNEXT]);
		} else if (c == '\n') {
			if (dev->c_iflag & INLCR)
				c = '\r';
		} else if (c == '\r') {
			if (dev->c_iflag & IGNCR)
				return status;
			if (dev->c_iflag & ICRNL)
				c = '\n';
		} else if (c) {
			if (dev->c_lflag & ISIG) {
				if (dev->c_cc[VINTR] && c == dev->c_cc[VINTR])
					return tti(dev, TTI_INTR) | status;
				if (dev->c_cc[VQUIT] && c == dev->c_cc[VQUIT])
					return tti(dev, TTI_QUIT) | status;
				if (dev->c_cc[VSUSP] && c == dev->c_cc[VSUSP])
					return tti(dev, TTI_SUSP) | status;
			}
			if ((dev->c_lflag & (IEXTEN | ICANON)) == (IEXTEN | ICANON) && dev->c_cc[VLNEXT] && c == dev->c_cc[VLNEXT]) {
				atomic_set(&dev->flags, LITERAL);
				return status;
			}
		}
		if (dev->c_iflag & ISTRIP)
			c &= 0x7f;
		else if ((unsigned char)c == 0xff && (dev->c_iflag & (PARMRK | IGNPAR)) == PARMRK)
			status |= tti_putc(dev, c);
	}
	if (dev->timeout_reset) {
		dev->timeout = dev->timeout_reset;
		atomic_clr(&dev->flags, TIMER_KEEP);
	}
	return tti_putc(dev, c) | status;
}
