#include "ser8250hb.h"

int ser_ls(DEV8250 *dev, uint8_t lsr)
{
	unsigned key;
	int ret;

	if (dev == NULL)
		return 0;
	if ((lsr & 0x1e) == 0)
		return 0;
	dev->tty.oband_data |= (lsr >> 1) & 0xf;
	atomic_set(&dev->tty.flags, OBAND_DATA);
	key = in16(dev->port[REG_RX]) & 0xff;
	if (lsr & 0x10)
		key |= TTI_BREAK;
	else if (lsr & 0x02)
		key |= TTI_OVERRUN;
	else if (lsr & 0x08)
		key |= TTI_FRAME;
	else if (lsr & 0x04)
		key |= TTI_PARITY;
	if ((ret = tti(&dev->tty, key)))
		return ret;
	return 0;
}

#define DLAB_READ(n, expr) do { \
	InterruptLock(&ttyctrl.lock); \
	set_port((uintptr_t)port[REG_LC], 0x80, 0x80); \
	n = expr; \
	set_port((uintptr_t)port[REG_LC], 0x80, 0); \
	InterruptUnlock(&ttyctrl.lock); \
} while (0)

const struct sigevent *ser_intr(void *area, int id)
{
	struct intr_list *list = area;
	const struct sigevent *event = NULL;
	DEV8250 *dev;
	volatile uint8_t **port;
	int status;
	uint8_t lsr, msr, ms, i;
	uint16_t iir;
	unsigned n, data, space;

	if (list == NULL)
		return event;
	for (dev = list->device; dev != NULL; dev = dev->next) {
		port = (volatile uint8_t **)dev->port;
		status = 0;
		lsr = in8((uintptr_t)port[REG_LS]);
		out8((uintptr_t)port[REG_LS], lsr);
		if (lsr & 0x1e)
			status |= ser_ls(dev, lsr);
		iir = in16((uintptr_t)port[REG_II]);
		out16((uintptr_t)port[REG_II], iir);
		if (iir & 0x11) {
			if (dev->fifo_counter == 0) {
				lsr = in8((uintptr_t)port[REG_LS]);
				out8((uintptr_t)port[REG_LS], lsr);
				status |= ser_ls(dev, lsr);
				while (lsr & 1) {
					status |= tti(&dev->tty, in8((uintptr_t)port[REG_RX]));
					lsr = in8((uintptr_t)port[REG_LS]);
					out8((uintptr_t)port[REG_LS], lsr);
					status |= ser_ls(dev, lsr);
				}
			} else {
				DLAB_READ(n, in16((uintptr_t)port[REG_LS]) & 0x3ff);
				do {
					if (dev->access32 && n > 3) {
						*(volatile uint16_t *)port[REG_FIFO32_COUNT] = n >> 2;
						while (n > 3) {
							data = *(volatile uint32_t *)port[REG_FIFO32];
							status |= tti(&dev->tty, (uint8_t)data);
							data >>= 8;
							status |= tti(&dev->tty, (uint8_t)data);
							data >>= 8;
							status |= tti(&dev->tty, (uint8_t)data);
							status |= tti(&dev->tty, data >> 8);
							n -= 4;
						}
					}
					while (n) {
						status |= tti(&dev->tty, in8((uintptr_t)port[REG_RX]));
						n--;
					}
					lsr = in8((uintptr_t)port[REG_LS]);
					out8((uintptr_t)port[REG_LS], lsr);
					status |= ser_ls(dev, lsr);
					DLAB_READ(n, in16((uintptr_t)port[REG_LS]) & 0x3ff);
				} while (n);
			}
		}
		if (iir & 0x28) {
			if (dev->fifo_counter == 0) {
				i = 0;
				do {
					dev->tty.un.s.tx_tmr = 0;
					status |= tto(&dev->tty, TTO_DATA, 0x80);
					i++;
				} while (i < dev->tx_fifo && dev->tty.obuf.cnt > 0);
			} else {
				DLAB_READ(space, dev->tx_fifo_size - (in16((uintptr_t)port[REG_MC]) & 0x3ff));
				do {
					dev->tty.un.s.tx_tmr = 0;
					if (dev->access32 && space > 3 && dev->tty.obuf.cnt > 3) {
						status |= tto(&dev->tty, TTO_DATA, 0x180);
						space -= 4;
					} else {
						status |= tto(&dev->tty, TTO_DATA, 0x80);
						space--;
					}
				} while (space && dev->tty.obuf.cnt > 0);
			}
		}
		msr = in8((uintptr_t)port[REG_MS]);
		out8((uintptr_t)port[REG_MS], msr & 0xf);
		ms = in8((uintptr_t)port[REG_MS]);
		if ((msr & 0xf) && ((msr & 8) || (ms & 8))) {
			status |= tti(&dev->tty, ms & 0x80 ? TTI_CARRIER : TTI_HANGUP);
			dev->tty.oband_data |= 0x20;
			atomic_set(&dev->tty.flags, OBAND_DATA);
			atomic_set(&dev->tty.flags, EVENT_NOTIFY_OBAND);
			status |= 1;
		}
		if (status && (dev->tty.flags & EVENT_QUEUED) == 0) {
			event = &ttyctrl.event;
			dev_lock(&dev->tty);
			ttyctrl.event_queue[ttyctrl.num_events++] = &dev->tty;
			atomic_set(&dev->tty.flags, EVENT_QUEUED);
			dev_unlock(&dev->tty);
		}
	}
	return event;
}
