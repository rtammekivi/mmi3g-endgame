#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "ipodfs.h"

__SRCVERSION("acp.c $Rev$");

#define MODULE				"IPOD(AUTH)"

#define ACP_INIT			0x01
#define ACP_POLL			0x02

#define ACP_PAGE			128

static int acp_rd(struct ipod_acp *acp, unsigned char reg, void *buf, int len, int tries)
{
	int						i, n;

	for (i = 0; i < tries; i++) {
		if ((acp->flags & ACP_POLL) && !acp->ready(acp)) {
			delay(50);
			errno = ETIMEDOUT;
			continue;
		}
		if ((n = acp->read(acp, reg, buf, len)) != -1) {
			if (n == len) {
				if (acp->driver->verbose > 4) {
					printf("RECV:ACP(n=%-3d<---- REG%2x: data=", n, reg);
					ipod_dump(buf, n);
					printf(")\n");
				}
				return 0;
			}
		} else if (errno != ETIMEDOUT && errno != EIO)
			break;
	}
	if (acp->driver->verbose > 4)
		printf("RECV:ACP(REG%02x: failed %d tries) error=%d\n", reg, tries, errno);
	return errno;
}

static int acp_get(struct ipod_acp *acp, unsigned char reg, void *buf, int len)
{
	return acp_rd(acp, reg, buf, len, 10);
}

static int acp_put(struct ipod_acp *acp, unsigned char reg, const void *buf, int len)
{
	int						i, n;

	for (i = 0; i < 10; i++) {
		if ((acp->flags & ACP_POLL) && !acp->ready(acp)) {
			delay(50);
			errno = ETIMEDOUT;
			continue;
		}
		if ((n = acp->write(acp, reg, buf, len)) != -1) {
			if (n == len) {
				if (acp->driver->verbose > 4) {
					printf("SEND:ACP(n=%-3d----> REG%2x: data=", n, reg);
					ipod_dump(buf, n);
					printf(")\n");
				}
				return 0;
			}
		} else if (errno != ETIMEDOUT && errno != EIO)
			break;
	}
	if (acp->driver->verbose > 4)
		printf("SEND:ACP(REG%02x: failed %d tries) error=%d\n", reg, 10, errno);
	return errno;
}

int acp_init(struct ipod_acp *acp, const char *opts)
{
	unsigned char			buf[12];
	unsigned				off;
	int						reg, page, err;
	uint32_t				devno;

	if (acp->flags & ACP_INIT)
		return 0;
	if ((err = acp->open(acp)) != 0)
		return err;
	if ((err = acp_get(acp, 0x00, buf, 4)) != 0)
		return err;
	acp->device = buf[0];
	acp->firmware = buf[1];
	acp->protocol = buf[2] << 8 | buf[3];
	switch (acp->device) {
	case 1:
	case 2:
		acp->flags |= ACP_POLL;
		break;
	case 3:
		acp->flags &= ~ACP_POLL;
		break;
	default:
		return ENOTSUP;
	}
	switch (acp->protocol >> 8) {
	case 1:
		reg = 0x06;
		break;
	case 2:
		if ((err = acp_get(acp, 0x30, buf, 2)) != 0)
			return err;
		acp->certlen = *(unsigned short *)buf >> 8 | (*(unsigned short *)buf & 0xff) << 8;
		if (acp->certlen - 1 > 0x7ff)
			return 0xf0;
		for (page = 0x31, off = 0; page < 0x40 && off < acp->certlen; page++, off += ACP_PAGE) {
			if ((err = acp_get(acp, page, &acp->cert[off], acp->certlen - off > ACP_PAGE ? ACP_PAGE : acp->certlen - off)) != 0)
				return err;
		}
		reg = 0x04;
		break;
	default:
		return ENOTSUP;
	}
	if ((err = acp_get(acp, reg, buf, 4)) != 0)
		return err;
	devno = *(uint32_t *)buf;
	acp->devno = devno >> 24 | (devno >> 8) & 0xff00 | (devno & 0xff00) << 8 | devno << 24;
	acp->flags |= ACP_INIT;
	return 0;
}

int acp_devno(struct ipod_acp *acp, void *arg, unsigned *options, unsigned *devno)
{
	if (acp == NULL || !(acp->flags & ACP_INIT))
		return ENOTSUP;
	*options |= 0x02;
	*devno = acp->devno;
	return 0;
}

int acp_cert(struct ipod_dev *dev, struct ipod_pkt *pkt, const unsigned char *data, int len)
{
	struct ipod_acp			*acp = dev->driver->acp;
	unsigned				size, off, n;
	int						err;

	if (acp == NULL || !(acp->flags & ACP_INIT))
		return ENOTSUP;
	pkt->data[1] = acp->protocol;
	switch (pkt->data[0] = acp->protocol >> 8) {
	case 1:
		return ipod_send_general(dev, 0x15, pkt, 2);
	case 2:
		pkt->data[3] = (acp->certlen - 1) / 500;
		size = (acp->certlen + pkt->data[3]) / (pkt->data[3] + 1);
		for (pkt->data[2] = 0; pkt->data[2] <= pkt->data[3]; pkt->data[2]++) {
			off = pkt->data[2] * size;
			n = acp->certlen - off < size ? acp->certlen - off : size;
			memcpy(&pkt->data[4], &acp->cert[off], n);
			if ((err = ipod_send_general(dev, 0x15, pkt, n + 4)) != 0)
				return err;
		}
		break;
	default:
		return ENOTSUP;
	}
	return 0;
}

int acp_cert_ack(struct ipod_dev *dev, struct ipod_pkt *pkt, int status, const unsigned char *data, int len)
{
	int						err;

	switch (data[0]) {
	case 0x00:
		if (status == -1)
			dev->flags |= IPOD_AUTHOK;
		return 0;
	case 0x01:
		err = 1;
		break;
	case 0x02:
		err = 2;
		break;
	case 0x03:
		err = 3;
		break;
	case 0x04:
		err = 4;
		break;
	case 0x05:
		err = 5;
		break;
	case 0x06:
		err = 6;
		break;
	case 0x07:
		err = 7;
		break;
	case 0x08:
		err = 8;
		break;
	case 0x09:
		err = 9;
		break;
	case 0x0a:
		err = 10;
		break;
	case 0x0b:
		err = 11;
		break;
	}
	fs_log(MODULE, 5, "Authentication info error %x", data[0]);
	return 0;
}

int acp_signature(struct ipod_dev *dev)
{
	struct ipod_acp			*acp = dev->driver->acp;
	struct ipod_pkt			pkt;
	unsigned char			buf[4];
	int						st, len, sig, ready, err;
	unsigned				n;

	ready = -1;
	if ((acp->flags & ACP_POLL) && (ready = acp->ready(acp)) == 0) {
		if (acp->driver->verbose > 4)
			printf("POLL:ACP(CPREADY=0)\n");
		return EBUSY;
	}
	switch (acp->protocol >> 8) {
	case 1:
		st = 0x11, len = 0x12, sig = 0x13;
		break;
	case 2:
		st = 0x10, len = 0x11, sig = 0x12;
		break;
	default:
		return EINVAL;
	}
	if ((err = acp_rd(acp, st, buf, 1, 1)) != 0) {
		if (ready == -1 && (err == EIO || err == ETIMEDOUT))
			err = EBUSY;
		return err;
	}
	if (buf[0] & 0x80) {
		fs_log(MODULE, 5, "Authentication verification error %x", buf[0]);
		return EINVAL;
	}
	if ((err = acp_get(acp, len, buf, 2)) != 0)
		return err;
	n = *(unsigned short *)buf >> 8 | (*(unsigned short *)buf & 0xff) << 8;
	if (n > 0x400)
		return 0xf0;
	if ((err = acp_get(acp, sig, pkt.data, n)) != 0)
		return err;
	if ((err = ipod_send_general(dev, 0x18, &pkt, n)) != 0)
		return err;
	return 0;
}

int acp_challenge(struct ipod_dev *dev, struct ipod_pkt *pkt, const unsigned char *data, unsigned len)
{
	struct ipod_acp			*acp = dev->driver->acp;
	unsigned char			buf[2 + 0x80];
	int						ctrl, err;

	len--;
	if (acp == NULL || len == 0 || len > 0x80)
		return ENOTSUP;
	*(unsigned short *)buf = len >> 8 & 0xff | len << 8;
	memcpy(&buf[2], data, len);
	if ((err = acp_put(acp, 0x20, buf, len + 2)) != 0)
		return err;
	switch (acp->protocol >> 8) {
	case 1:
		ctrl = 0x11;
		break;
	case 2:
		ctrl = 0x10;
		break;
	default:
		return EINVAL;
	}
	buf[0] = 1;
	if ((err = acp_put(acp, ctrl, buf, 1)) != 0)
		return err;
	if ((err = acp_signature(dev)) == EBUSY) {
		dev->flags |= IPOD_AUTHPEND;
		err = 0;
	}
	return err;
}

int acp_status(struct ipod_dev *dev, struct ipod_pkt *pkt, const unsigned char *data, int len)
{
	if (len != 0) {
		if (data[0] == 0) {
			dev->flags |= IPOD_AUTHOK;
			return 0;
		}
		fs_log(MODULE, 5, "Authentication signature failed %x", data[0]);
		dev->flags &= ~IPOD_AUTHOK;
	}
	return ENOTSUP;
}

void acp_xml(struct iofs_driver *driver, struct ipod_info *info)
{
	struct ipod_acp			*acp = driver->acp;

	if (acp != NULL) {
		xmlbuf_add(info->xml, "authcoproc", NULL);
		xmlbuf_add(info->xml, "type", *acp->type);
		if (acp->device != 0)
			xmlbuf_addf(info->xml, "device", "%u", acp->device);
		if (acp->firmware != 0)
			xmlbuf_addf(info->xml, "firmware", "%u", acp->firmware);
		if (acp->protocol != 0)
			xmlbuf_addf(info->xml, "protocol", "%u.%02u", acp->protocol >> 8, acp->protocol & 0xff);
		if (acp->devno != 0)
			xmlbuf_addf(info->xml, "devno", "0x%x", acp->devno);
		if (acp->certlen != 0) {
			xmlbuf_add(info->xml, "x509", NULL);
			xmlbuf_addf(info->xml, "size", "%u", acp->certlen);
			xmlbuf_add(info->xml, NULL, NULL);
		}
		if (acp->info != NULL)
			acp->info(acp, info);
		xmlbuf_add(info->xml, NULL, NULL);
	}
}
