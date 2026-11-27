#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/neutrino.h>
#include "ipodfs.h"

__SRCVERSION("transport.c $Rev$");

static const struct ipod_cmdinfo lingo0_cmds[] = {
	{ 0, 0x00, 0 },
	{ 1, 0x00, 0 },
	{ 0, 0x00, 0 },
	{ 0, 0x04, 0 },
	{ 0, 0x00, 0 },
	{ 0, 0x02, 0 },
	{ 0, 0x02, 0 },
	{ 0, 0x08, 0 },
	{ 0, 0x00, 0 },
	{ 0, 0x0a, 0 },
	{ 0, 0x00, 0 },
	{ 0, 0x0c, 0 },
	{ 0, 0x00, 0 },
	{ 0, 0x0e, 0 },
	{ 0, 0x00, 0 },
	{ 1, 0x10, 0 },
	{ 0, 0x00, 0 },
	{ 0, 0x00, 0 },
	{ 0, 0x00, 0 },
	{ 12, 0x02, 0 },
	{ 0, 0x00, 0 },
	{ -1, 0x00, 0 },
	{ 0, 0x00, 0 },
	{ 0, 0x00, 0 },
	{ -1, 0x00, 0 },
	{ 0, 0x00, 0 },
	{ 0, 0x1b, 0 },
	{ 0, 0x00, 0 },
	{ 1, 0x00, 0 },
	{ -1, 0x1e, 0 },
	{ 0, 0x00, 0 },
	{ 1, 0x00, 0 },
	{ 0, 0x00, 0 },
	{ 0, 0x00, 0 },
	{ 0, 0x00, 0 },
	{ 0, 0x00, 0 },
	{ 0, 0x25, 0 },
	{ 0, 0x00, 0 },
	{ 0, 0x00, 0 },
	{ -1, 0x28, 0 },
	{ -1, 0x00, 0 },
	{ 1, 0x2a, 0 },
	{ 0, 0x00, 0 },
	{ 3, 0x02, 0 },
};

static const struct ipod_cmdinfo lingo3_cmds[] = {
	{ 0, 0x00, 0 },
	{ 0, 0x02, 0 },
	{ 0, 0x00, 0 },
	{ 5, 0x00, 0 },
	{ 0, 0x05, 0 },
	{ 0, 0x00, 0 },
	{ 4, 0x07, 0 },
	{ 0, 0x00, 0 },
	{ 4, 0x00, 0 },
	{ 0, 0x00, 0 },
	{ 0, 0x00, 0 },
	{ 0, 0x00, 0 },
	{ 1, 0x0d, 0 },
	{ 0, 0x00, 0 },
	{ -1, 0x00, 0 },
	{ 0, 0x10, 0 },
	{ 0, 0x00, 0 },
	{ 4, 0x00, 0 },
	{ 7, 0x13, 0 },
	{ 0, 0x00, 0 },
	{ 0, 0x15, 0 },
	{ 0, 0x00, 0 },
	{ 2, 0x17, 0 },
	{ 0, 0x00, 0 },
	{ 12, 0x19, 0 },
	{ 0, 0x00, 0 },
	{ 0, 0x1b, 0 },
	{ 0, 0x00, 0 },
	{ 0, 0x1d, 0 },
	{ 0, 0x00, 0 },
	{ 2, 0x00, 0 },
	{ 12, 0x20, 0 },
};

static const struct ipod_cmdinfo lingo4_cmds[] = {
	{ 0, 0x00, 0 },
	{ 0, 0x00, 0 },
	{ 0, 0x03, 0 },
	{ 0, 0x00, 0 },
	{ 4, 0x01, 0 },
	{ 4, 0x06, 0 },
	{ 0, 0x00, 0 },
	{ 4, 0x08, 0 },
	{ 0, 0x00, 0 },
	{ 0, 0x0a, 0 },
	{ 0, 0x00, 0 },
	{ -1, 0x01, 0 },
	{ 7, 0x0d, 0 },
	{ 0, 0x00, 0 },
	{ 0, 0x0f, 0 },
	{ 0, 0x00, 0 },
	{ 10, 0x11, 0 },
	{ 0, 0x00, 0 },
	{ 0, 0x13, 0 },
	{ 0, 0x00, 0 },
	{ 0, 0x15, 0 },
	{ 0, 0x00, 0 },
	{ 0, 0x01, 5 },
	{ 5, 0x01, 5 },
	{ 1, 0x19, 10 },
	{ 0, 0x00, 0 },
	{ 9, 0x1b, 7 },
	{ 0, 0x00, 0 },
	{ 0, 0x1d, 7 },
	{ 0, 0x00, 0 },
	{ 0, 0x1f, 3 },
	{ 0, 0x00, 0 },
	{ 4, 0x21, 3 },
	{ 0, 0x00, 0 },
	{ 4, 0x23, 3 },
	{ 0, 0x00, 0 },
	{ 4, 0x25, 3 },
	{ 0, 0x00, 0 },
	{ 1, 0x01, 0 },
	{ 0, 0x00, 0 },
	{ 4, 0x01, 5 },
	{ 1, 0x01, 15000 },
	{ 10, 0x2b, 0 },
	{ 0, 0x00, 0 },
	{ 0, 0x2d, 0 },
	{ 0, 0x00, 0 },
	{ -1, 0x01, 0 },
	{ 0, 0x30, 0 },
	{ 0, 0x00, 0 },
	{ -1, 0x01, 0 },
	{ -1, 0x01, 0 },
	{ 0, 0x34, 0 },
	{ 0, 0x00, 0 },
	{ 0, 0x36, 3 },
	{ 0, 0x00, 0 },
	{ 4, 0x01, 5 },
	{ 6, 0x1b, 0 },
	{ 0, 0x3a, 0 },
	{ 0, 0x00, 0 },
	{ 1, 0x01, 0 },
	{ 1, 0x3d, 0 },
	{ 0, 0x00, 0 },
	{ -1, 0x3f, 0 },
	{ 0, 0x00, 0 },
	{ -1, 0x41, 0 },
	{ 0, 0x00, 0 },
	{ -1, 0x43, 0 },
};

static const struct ipod_cmdinfo lingo10_cmds[] = {
	{ 2, 0x00, 0 },
	{ 0, 0x00, 0 },
	{ 0, 0x00, 0 },
	{ -1, 0x01, 0 },
};

static struct ipod_lingo lingoes[] = {
	{ lingo0_cmds, 0x02, sizeof(lingo0_cmds) / sizeof(lingo0_cmds[0]), 1 },
	{ NULL, 0, 0, 0 },
	{ NULL, 0, 0, 0 },
	{ lingo3_cmds, 0x00, sizeof(lingo3_cmds) / sizeof(lingo3_cmds[0]), 1 },
	{ lingo4_cmds, 0x01, sizeof(lingo4_cmds) / sizeof(lingo4_cmds[0]), 2 },
	{ NULL, 0, 0, 0 },
	{ NULL, 0, 0, 0 },
	{ NULL, 0, 0, 0 },
	{ NULL, 0, 0, 0 },
	{ NULL, 0, 0, 0 },
	{ lingo10_cmds, 0x01, sizeof(lingo10_cmds) / sizeof(lingo10_cmds[0]), 1 },
};

struct ipod_rspbuf {
	void					*buf;
	unsigned				size;
};

#define VERBOSE(dev)		((dev)->trans->driver->verbose)

static __inline__ const struct ipod_cmdinfo *ipod_cmdinfo(unsigned cmd)
{
	unsigned char			lingo;

	lingo = cmd >> 16;
	if (lingo <= 10 && (cmd & 0xffff) < lingoes[lingo].ncmds)
		return &lingoes[lingo].cmds[cmd & 0xffff];
	return NULL;
}

void ipod_dump_packet(struct ipod_dev *dev, const unsigned char *buf, int len);
void ipod_general(struct ipod_dev *dev, struct ipod_mount *mnt, unsigned cmd, unsigned char *data, int len);
int ipod_identify(struct ipod_dev *dev);
int ipod_play_get(struct ipod_mount *mnt);
int ipod_mount_event(struct ipod_mount *mnt);

static unsigned char ipod_checksum(const unsigned char *p, int len)
{
	unsigned char			sum;

	sum = 0;
	switch (len & 7) {
	case 0:
		do {
			sum += *p++;
	case 7:
			sum += *p++;
	case 6:
			sum += *p++;
	case 5:
			sum += *p++;
	case 4:
			sum += *p++;
	case 3:
			sum += *p++;
	case 2:
			sum += *p++;
	case 1:
			sum += *p++;
		} while ((len -= 8) > 0);
	}
	return -sum;
}

static int ipod_wake(struct ipod_dev *dev)
{
	return dev->trans->open(dev);
}

static int ipod_send(struct ipod_dev *dev, unsigned cmd, unsigned char *buf, int len)
{
	struct ipod_transport	*trans;
	const struct ipod_cmdinfo	*info;
	const struct ipod_lingo	*lingo;
	unsigned char			*p;
	int						n, r;

	trans = dev->trans;
	if ((info = ipod_cmdinfo(cmd)) == NULL)
		return EINVAL;
	lingo = &lingoes[(cmd >> 16) & 0xff];
	p = buf += 8;
	switch (lingo->width) {
	case 1:
		*--p = cmd;
		break;
	case 2:
		p -= 2;
		UNALIGNED_PUT16(p, IPOD_BE16((unsigned short)cmd));
		break;
	default:
		return -1;
	}
	*--p = cmd >> 16;
	n = info->size == -1 ? len : info->size;
	n += buf - p;
	if (n > 0xfc) {
		p -= 2;
		UNALIGNED_PUT16(p, IPOD_BE16(n));
		*--p = 0;
		n += 3;
	} else {
		*--p = n;
		n += 1;
	}
	p[n] = ipod_checksum(p, n);
	*--p = 0x55;
	n += 2;
	if (dev->flags & IPOD_SLEEP)
		ipod_wake(dev);
	do {
		if (VERBOSE(dev) > 4) {
			printf("SEND:");
			ipod_dump_packet(dev, p, n);
			printf("\n");
		}
		if ((r = trans->write(dev, p, n)) == -1)
			return errno;
		n -= r;
		p += r;
	} while (n != 0);
	return 0;
}

static int ipod_recv(struct ipod_dev *dev, struct ipod_rx *rx, int timeout)
{
	struct ipod_transport	*trans;
	unsigned char			*p, *end;
	unsigned				cmd;
	const struct ipod_lingo	*l;
	unsigned				lingo;
	int						n, size, r;

	trans = dev->trans;
	for (;;) {
		while ((n = rx->wr - rx->rd) > 0 && *rx->rd != 0x55) {
			if (VERBOSE(dev) > 8)
				printf("RECV: skipping %#x, nbytes=%d\n", *rx->rd, n);
			rx->rd++;
		}
		size = 2;
		rx->data = rx->rd + 1;
		if (n > 2) {
			size = *rx->data++;
			if (size == 0) {
				size = 2;

				if (n > 4)
					size = IPOD_BE16(UNALIGNED_RET16(rx->data));
				rx->data += 2;
			}
			if (size <= 1) {
				if (VERBOSE(dev) > 7)
					printf("RECV: Bad size %d\n", size);
				rx->rd++;
				continue;
			}
		}
		if ((r = size - (rx->wr - rx->data) + 1) <= 0) {
			end = rx->data + size + 1;
			p = ++rx->rd;
			if (ipod_checksum(p, end - p) != 0) {
				if (VERBOSE(dev) > 8)
					printf("RECV: Bad checksum\n");
				continue;
			}
			rx->rd = end;
			lingo = *rx->data++;
			if (lingo > 10) {
				if (VERBOSE(dev) > 7)
					printf("RECV: Unknown lingo %d\n", lingo);
				continue;
			}
			l = &lingoes[lingo];
			switch (l->width) {
			case 1:
				cmd = *rx->data++;
				break;
			case 2:
				cmd = IPOD_BE16(UNALIGNED_RET16(rx->data));
				rx->data += 2;
				break;
			default:
				if (VERBOSE(dev) > 7)
					printf("RECV: Unknown lingo %d\n", lingo);
				continue;
			}
			rx->cmd = lingo << 16 | cmd;
			rx->len = end - rx->data - 1;
			if (VERBOSE(dev) > 4) {
				printf("RECV:");
				ipod_dump_packet(dev, p - 1, end - p + 1);
				printf("\n");
			}
			break;
		}
		if (n <= 0) {
			rx->rd = rx->wr = rx->buf;
			r++;
		} else if (rx->rd == rx->buf) {
			if (rx->wr == rx->end) {
				rx->rd = rx->wr;
				rx->cmd = 0;
				if (VERBOSE(dev) > 7)
					printf("RECV: large packet\n");
				break;
			}
		} else {
			memmove(rx->buf, rx->rd, n);
			rx->wr -= rx->rd - rx->buf;
			rx->rd = rx->buf;
		}
		rx->data = NULL;
		if ((size = trans->read(dev, rx->wr, rx->end - rx->wr, n != 0 && timeout == 0 ? 100 : timeout, r)) == -1) {
			rx->rd = rx->wr;
			if (VERBOSE(dev) > 4)
				printf("RECV: EIO, errno=%d\n", errno);
			return EIO;
		}
		if (size == 0) {
			rx->rd = rx->wr;
			if (timeout != 0) {
				if (VERBOSE(dev) > 4)
					printf("RECV: timeout\n");
				return ETIMEDOUT;
			}
			if (VERBOSE(dev) > 5 && timeout == 0)
				printf("RECV: polled\n");
			break;
		}
		rx->wr += size;
	}
	return 0;
}

int ipod_transact(struct ipod_dev *dev, unsigned cmd, void *pkt, int len, unsigned rsp,
  int (*handler)(void *arg, int status, unsigned char *data, int len), void *arg, unsigned timeout)
{
	const struct ipod_cmdinfo	*info;
	const struct ipod_lingo	*lingo;
	unsigned				tmo, start, id;
	int						err, match, i;

	start = 0;
	if ((info = ipod_cmdinfo(cmd)) == NULL)
		goto inval;
	lingo = &lingoes[(cmd >> 16) & 0xff];
	tmo = 0;
	if (rsp != 0) {
		if (!(dev->flags & 4))
			tmo = 100;
		else {
			struct ipod_mount *mnt;

			tmo = 1000;
			if ((mnt = dev->mnt) != NULL)
				tmo = mnt->timeout;
			if (info->timeout != 0) {
				if (info->timeout > 19)
					tmo = info->timeout;
				else
					tmo *= info->timeout;
			}
		}


		tmo = max(tmo, timeout);
	}
	if (cmd != 0 && (err = ipod_send(dev, cmd, pkt, len)) != 0)
		return err;
	if (dev->flags & 8) {
		if (rsp != 0 && (cmd == 0 || rsp != ((((cmd >> 16) & 0xff) << 16) | lingo->ack))) {
inval:
			return EINVAL;
		}
		return 0;
	}
	if (cmd != 0 && rsp != 0)
		dev->flags |= 8;
	if (tmo != 0)
		start = systime_ms();
	do {
		if ((err = ipod_recv(dev, &dev->rx, tmo)) != 0 || (dev->rx.data == NULL && tmo == 0))
			break;
		match = dev->rx.cmd == rsp;
		err = -1;
		if (rsp != 0 && dev->rx.cmd == ((((cmd >> 16) & 0xff) << 16) | lingo->ack)) {
			id = 0;
			for (i = 1; i <= lingo->width; i++)
				id = id << 8 | dev->rx.data[i];
			if (id == (cmd & 0xffff)) {
				err = dev->rx.data[0];
				match = 1;
			} else
				match = 0;
		}
		dev->flags &= ~IPOD_SLEEP;
		if (match && handler != NULL) {
			err = handler(arg, err, dev->rx.data, dev->rx.len);
			if (err == EAGAIN && tmo != 0)
				start = systime_ms();
		} else {
			ipod_general(dev, dev->mnt, dev->rx.cmd, dev->rx.data, dev->rx.len);
			if (err == -1) {
				err = EAGAIN;
				if (tmo != 0 && systime_ms() - start > tmo)
					err = ETIMEDOUT;
			} else
				err = 0;
		}
	} while (err == EAGAIN);
	dev->flags &= ~8;
	return err;
}

int ipod_command(struct ipod_dev *dev, unsigned cmd, void *pkt, int len, unsigned rsp,
  int (*handler)(void *arg, int status, unsigned char *data, int len), void *arg)
{
	return ipod_transact(dev, cmd, pkt, len, rsp, handler, arg, 0);
}

static int ipod_copy_rsp(void *arg, int status, unsigned char *data, int len)
{
	struct ipod_rspbuf		*r = arg;

	switch (status) {
	case -1:
		memcpy(r->buf, data, min(len, r->size));
		return 0;
	case 0:
		return 0;
	case 6:
		return EAGAIN;
	case 7:
		return ENOLIC;
	default:
		return EINVAL;
	}
}

int ipod_request(struct ipod_dev *dev, unsigned cmd, void *pkt, int len, void *rsp, int rsplen)
{
	const struct ipod_cmdinfo	*info;
	struct ipod_rspbuf		r;

	if ((info = ipod_cmdinfo(cmd)) == NULL)
		return EINVAL;
	r.buf = rsp;
	r.size = rsplen;
	return ipod_command(dev, cmd, pkt, len, (((cmd >> 16) & 0xff) << 16) | info->rsp, ipod_copy_rsp, &r);
}

int ipod_request_timeout(struct ipod_dev *dev, unsigned cmd, void *pkt, int len, unsigned timeout)
{
	const struct ipod_cmdinfo	*info;
	struct ipod_rspbuf		r = { NULL, 0 };

	if ((info = ipod_cmdinfo(cmd)) == NULL)
		return EINVAL;
	return ipod_transact(dev, cmd, pkt, len, (((cmd >> 16) & 0xff) << 16) | info->rsp, ipod_copy_rsp, &r, timeout);
}

int ipod_send_general(struct ipod_dev *dev, unsigned cmd, void *pkt, int len)
{
	return ipod_request(dev, cmd, pkt, len, NULL, 0);
}

int ipod_query(struct ipod_dev *dev, unsigned cmd, void *rsp, int rsplen)
{
	struct ipod_pkt			pkt;

	return ipod_request(dev, cmd, &pkt, sizeof(pkt), rsp, rsplen);
}

int ipod_simple(struct ipod_dev *dev, unsigned cmd)
{
	struct ipod_pkt			pkt;

	return ipod_send_general(dev, cmd, &pkt, sizeof(pkt));
}

int ipod_pulse(struct ipod_dev *dev, int priority)
{
	return MsgSendPulse(dev->driver->globals->coid, priority, dev->driver->globals->code, dev->id << 8 | 3);
}

int ipod_mount_identify(struct ipod_mount *mnt)
{
	struct ipod_dev			*dev;
	struct ipod_pkt			pkt;
	int						err;

	dev = mnt->media->dev;
	if ((err = ipod_identify(dev)) == 0 && (dev->lingoes & 0x10)) {
		if (dev->genver > 0x100 && (err = ipod_simple(dev, 5)) != 0)
			return err;
		mnt->pbflags &= ~0x100000;
		pkt.data[0] = 1;
		if ((err = ipod_send_general(dev, 0x40026, &pkt, sizeof(pkt))) == 0)
			mnt->pbflags |= 0x100000;
	}
	return err;
}

int ipod_verify(struct ipod_mount *mnt)
{
	struct ipod_dev			*dev;
	struct ipod_transport	*trans;
	struct ipod_pkt			pkt;
	int						err, retry;

	dev = mnt->media->dev;
	trans = dev->trans;
	if (ipod_simple(dev, 0) != 0) {
		if (VERBOSE(dev) > 5)
			printf("VERIFY: poll Failed\n");
	} else if (VERBOSE(dev) > 5)
		printf("VERIFY: poll OK\n");
	if (mnt->play.state == 1 && (unsigned)(systime_ns() >> 16) - mnt->play.time > 0x2cb4) {
		mnt->pbflags &= ~0x11;
		if (ipod_play_get(mnt) == 1) {
			mnt->pbflags &= ~0x100000;
			pkt.data[0] = 1;
			if (ipod_send_general(dev, 0x40026, &pkt, sizeof(pkt)) == 0)
				mnt->pbflags |= 0x100000;
		}
		ipod_mount_event(mnt);
		dev->flags |= IPOD_CHANGED;
	}
	retry = 2;
	do {
		if ((err = trans->status(dev)) != 0 && err != ENOSYS) {
			if (err == EBADF) {
				if (VERBOSE(dev) > 5)
					printf("VERIFY: destroy\n");
			} else if (VERBOSE(dev) > 5)
				printf("VERIFY: verify failed\n");
			return -1;
		}
		if (mnt->background != NULL) {
			if (VERBOSE(dev) > 5)
				printf("VERIFY: background called\n");
			if ((err = mnt->background(mnt)) == EAGAIN) {
				ipod_pulse(dev, 9);
				return 0;
			}
			if (err == 0)
				return 0;
		}
		if (!(dev->flags & IPOD_CHANGED) && err == ENOSYS)
			err = 0;
		else {
			dev->flags &= ~IPOD_CHANGED;
			if (dev->genver > 0xff) {
				if (dev->lingoes & 0x10) {
					if (((err = ipod_query(dev, 3, &pkt, 16)) != 0 && err != ETIMEDOUT) || pkt.hdr[0] == 0)
						err = ipod_mount_identify(mnt);
				} else
					err = ipod_simple(dev, 9);
			} else
				err = ipod_simple(dev, 0x40012);
		}
		if (err == 0) {
			if (VERBOSE(dev) > 5)
				printf("VERIFY: OK\n");
			return 0;
		}
		if (err != ETIMEDOUT)
			return -1;
		if (VERBOSE(dev) > 5)
			printf("VERIFY: timeout retry=%d\n", retry);
	} while (--retry != 0);
	return -1;
}

int ipod_notify(struct ipod_mount *mnt)
{
	struct ipod_dev			*dev;

	dev = mnt->media->dev;
	return ipod_command(dev, 0, NULL, 0, 0, NULL, NULL);
}
