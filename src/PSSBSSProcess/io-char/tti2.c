/* cflags: -gcc=2.95 -O -fno-delayed-branch */
#include "iochar.h"

int tti_flags(TTYDEV *dev, int c) __asm__("FUN_082349c0");
int tti_putc(TTYDEV *dev, int c) __asm__("FUN_08234ae0");

int tti2(TTYDEV *dev, unsigned char *buf, int count, unsigned short err)
{
	unsigned hw = dev->power.pmd.cur_attr->drvprivate.flags;
	int status = 0;
	int i = 0;
	unsigned c;

	if (!(dev->c_cflag & CREAD))
		return 0;
	while (i < count) {
		c = buf[i++];
		if (err) {
			switch (err) {
			case TTI_BREAK:
				atomic_set(&dev->flags, EVENT_NOTIFY_OBAND);
				if (dev->c_iflag & IGNBRK)
					continue;
				if (dev->verbose > 2)
					tti_flags(dev, err);
				if (ttyctrl.flags & 1) {
					DebugKDBreak();
					continue;
				}
				if (dev->c_iflag & BRKINT) {
					atomic_set(&dev->flags, EVENT_SIGBRK);
					status |= 1;
					continue;
				}
				if (dev->c_iflag & PARMRK) {
					status |= tti_putc(dev, 0xff);
					status |= tti_putc(dev, 0);
				}
				c = 0;
				break;
			case TTI_OVERRUN:
				c = 0;
			case TTI_FRAME:
			case TTI_PARITY:
				atomic_set(&dev->flags, EVENT_NOTIFY_OBAND);
				if (dev->c_iflag & INPCK) {
					if (dev->c_iflag & IGNPAR)
						continue;
					status |= tti_flags(dev, err);
					if (dev->c_iflag & PARMRK) {
						status |= tti_putc(dev, 0xff);
						status |= tti_putc(dev, 0);
					} else
						c = 0;
				}
				break;
			}
		}
		if ((dev->c_iflag & (IXON | ICRNL | IGNCR | INLCR | ISTRIP | PARMRK)) || (dev->c_lflag & (ISIG | ICANON))) {
			if ((dev->c_iflag & IXON) && c) {
				if (c == dev->c_cc[VSTOP]) {
					atomic_set(&dev->flags, OSW_PAGED);
					if (dev->verbose > 2)
						atomic_set(&dev->eflags, 32);
					continue;
				}
				if ((c == dev->c_cc[VSTART] || (dev->c_iflag & IXANY)) && (dev->flags & OSW_PAGED)) {
					atomic_clr(&dev->flags, OSW_PAGED);
					if (dev->verbose > 2)
						atomic_set(&dev->eflags, 32);
					if (dev->obuf.cnt && !dev->un.s.tx_tmr && (hw & PM_MODE_HW_TX))
						status |= tto(dev, TTO_DATA, 0);
					continue;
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
					continue;
				if (dev->c_iflag & ICRNL)
					c = '\n';
			} else if (c) {
				if (dev->c_lflag & ISIG) {
					if (dev->c_cc[VINTR] && c == dev->c_cc[VINTR]) {
						status |= tti(dev, TTI_INTR);
						continue;
					}
					if (dev->c_cc[VQUIT] && c == dev->c_cc[VQUIT]) {
						status |= tti(dev, TTI_QUIT);
						continue;
					}
					if (dev->c_cc[VSUSP] && c == dev->c_cc[VSUSP]) {
						status |= tti(dev, TTI_SUSP);
						continue;
					}
				}
				if ((dev->c_lflag & (IEXTEN | ICANON)) == (IEXTEN | ICANON) && dev->c_cc[VLNEXT] && c == dev->c_cc[VLNEXT]) {
					atomic_set(&dev->flags, LITERAL);
					continue;
				}
			}
			if (dev->c_iflag & ISTRIP)
				c &= 0x7f;
			else if (c == 0xff && (dev->c_iflag & (PARMRK | IGNPAR)) == PARMRK)
				status |= tti_putc(dev, c);
		}
		status |= tti_putc(dev, c);
	}
	if (dev->timeout_reset) {
		dev->timeout = dev->timeout_reset;
		atomic_clr(&dev->flags, TIMER_KEEP);
	}
	return status;
}
