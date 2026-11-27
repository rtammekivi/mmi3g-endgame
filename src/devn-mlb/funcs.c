#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <net/if.h>
#include <net/if_dl.h>
#include <sys/dcmd_io-net.h>
#include <sys/slog.h>
#include "trace.h"
#include "device.h"

static __attribute__((used)) int mlb_rx_down(npkt_t *npkt, void *hdl)
{
	DEVICE *dev = hdl;
	net_buf_t *nb;
	uint16_t *type;

	if (npkt->flags & _NPKT_MSG) {
		nb = TAILQ_FIRST(&npkt->buffers);
		if (nb != NULL) {
			type = nb->net_iov->iov_base;
			if (type != NULL) {
				switch (*type) {
				case _IO_NET_JOIN_MCAST:
				case _IO_NET_REMOVE_MCAST:
					break;
				default:
					TRACE_LOG(_SLOG_ERROR, "devn-mlb: Message type not supported");
					break;
				}
			}
		}
		if (dev->ion->tx_done(dev->reg_hdl, npkt) == -1)
			TRACE_LOG(_SLOG_ERROR, "devn-mlb: Can't release tx io-net packet ('%s')", strerror(errno));
	} else {
		mutexLock(dev->tx_mutex);
		if (dev->tx_tail != NULL)
			dev->tx_tail->next = npkt;
		else
			dev->tx_head = npkt;
		while (npkt->next != NULL)
			npkt = npkt->next;
		dev->tx_tail = npkt;
		mutexUnlock(dev->tx_mutex);
		threadSendEvent(dev->tx_thread, dev->tx_event, 0);
	}
	return 0;
}

static __attribute__((used)) int mlb_tx_done(npkt_t *npkt, void *done_hdl, void *hdl)
{
	DEVICE *dev = hdl;

	TRACE_LOG(_SLOG_DEBUG1, "devn-mlb: Packet completely received by io-net");
	if (dev->ion->free(npkt) == -1)
		TRACE_LOG(_SLOG_ERROR, "devn-mlb: Can't release rx io-net packet ('%s')", strerror(errno));
	return 0;
}

static __attribute__((used)) int mlb_devctl(void *hdl, int dcmd, void *data, size_t size,
	union _io_net_dcmd_ret_cred *ret)
{
	DEVICE *dev = hdl;
	int status = 0;

	TRACE_LOG(_SLOG_DEBUG1, "devn-mlb: Device control request");
	switch ((unsigned)dcmd) {
	case DCMD_IO_NET_GET_STATS:
		memcpy(data, &dev->stats, sizeof(dev->stats));
		break;
	case DCMD_IO_NET_GET_CONFIG:
		memcpy(data, &dev->cfg, sizeof(dev->cfg));
		break;
	case DCMD_IO_NET_PROMISCUOUS:
		status = ENOTSUP;
		break;
	case DCMD_IO_NET_TX_FLUSH:
		break;
	case DCMD_IO_NET_CHANGE_MCAST:
		status = ENOTSUP;
		break;
	default:
		status = ENOTSUP;
		break;
	}
	return status;
}

static __attribute__((used)) int mlb_shutdown1(int reg_hdl, void *hdl)
{
	DEVICE *dev = hdl;

	threadDestroy(dev->rx_thread, 1000);
	TRACE_LOG(_SLOG_INFO, "devn-mlb: Shutdown1");
	return 0;
}

__asm__(".hidden mlb_shutdown2");

int mlb_shutdown2(int reg_hdl, void *hdl)
{
	DEVICE *dev = hdl;

	threadDestroy(dev->tx_thread, 1000);
	if (dev->tx_iov != NULL)
		free(dev->tx_iov);
	if (dev->rx_npkt != NULL && dev->ion->free(dev->rx_npkt) == -1)
		TRACE_LOG(_SLOG_ERROR, "devn-mlb: Can't free rx io-net packet ('%s')", strerror(errno));
	if (dev->rx_fd > 0)
		close(dev->rx_fd);
	if (dev->tx_fd > 0)
		close(dev->tx_fd);
	free(dev);
	TRACE_LOG(_SLOG_INFO, "devn-mlb: Shutdown2");
	return 0;
}

__asm__(".hidden mlb_dl_advert");

int mlb_dl_advert(int reg_hdl, void *hdl)
{
	DEVICE *dev = hdl;
	npkt_t *npkt;
	net_buf_t *nb;
	void *data;
	net_iov_t *iov;
	io_net_msg_dl_advert_t *ap;

	TRACE_LOG(_SLOG_DEBUG1, "devn-mlb: Advertise");
	npkt = dev->ion->alloc_up_npkt(sizeof(*nb) + sizeof(*iov), &data);
	if (npkt == NULL)
		return -1;
	ap = dev->ion->alloc(sizeof(*ap), 0);
	if (ap == NULL) {
		if (dev->ion->free(npkt) == -1)
			TRACE_LOG(_SLOG_ERROR, "devn-mlb: Can't free advertise io-net packet ('%s')", strerror(errno));
		return -1;
	}
	nb = data;
	TAILQ_INSERT_HEAD(&npkt->buffers, nb, ptrs);
	iov = (net_iov_t *)(nb + 1);
	nb->niov = 1;
	nb->net_iov = iov;
	iov->iov_base = ap;
	iov->iov_len = sizeof(*ap);
	memset(ap, 0, sizeof(*ap));
	ap->type = _IO_NET_MSG_DL_ADVERT;
	ap->iflags = IFF_SIMPLEX | IFF_BROADCAST | IFF_RUNNING;
	if (dev->cfg.flags & NIC_FLAG_MULTICAST)
		ap->iflags |= IFF_MULTICAST;
	ap->mtu_min = 14;
	ap->mtu_max = 1022;
	ap->mtu_preferred = 1022;
	strcpy(ap->up_type, dev->cfg.uptype);
	itoa(dev->cfg.lan, &ap->up_type[2], 10);
	strcpy(ap->dl.sdl_data, ap->up_type);
	ap->dl.sdl_len = sizeof(ap->dl);
	ap->dl.sdl_family = AF_LINK;
	ap->dl.sdl_index = dev->cfg.lan;
	ap->dl.sdl_type = dev->cfg.iftype;
	ap->dl.sdl_nlen = strlen(ap->dl.sdl_data);
	ap->dl.sdl_alen = 6;
	memcpy(LLADDR(&ap->dl), dev->cfg.current_address, 6);
	npkt->org_data = ap;
	npkt->flags |= _NPKT_MSG;
	npkt->iface = 0;
	npkt->framelen = sizeof(*ap);
	npkt->tot_iov = 1;
	npkt = dev->ion->tx_up_start(reg_hdl, npkt, 0, 0, dev->cell, dev->cfg.lan, 0, NULL);
	if (npkt == NULL)
		return 0;
	TRACE_LOG(_SLOG_ERROR, "devn-mlb: Can't give advertise packet to io-net ('%s')", strerror(errno));
	if (dev->ion->free(ap) == -1)
		TRACE_LOG(_SLOG_ERROR, "devn-mlb: Can't free advertise buffer ('%s')", strerror(errno));
	if (dev->ion->free(npkt) == -1)
		TRACE_LOG(_SLOG_ERROR, "devn-mlb: Can't free advertise io-net packet ('%s')", strerror(errno));
	return -1;
}
