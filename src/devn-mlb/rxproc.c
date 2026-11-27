#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <sys/uio.h>
#include <sys/slog.h>
#include "trace.h"
#include "device.h"

extern io_net_registrant_t mlb_registrant __asm__("d_0000d0c8") __attribute__((visibility("hidden")));

__asm__(".hidden mlb_rx_process");

int mlb_rx_process(DEVICE *dev)
{
	int ret, n;
	net_buf_t *nb;
	net_iov_t *niov;
	unsigned char *buf;
	unsigned addr, type, len, t, flen;
	iov_t iov[2];
	char str[60];
	void *data;

	ret = 0;
	if (dev->rx_npkt == NULL) {
		dev->rx_npkt = dev->ion->alloc_up_npkt(sizeof(*nb) + sizeof(*niov) + 1026, &data);
		if (dev->rx_npkt == NULL) {
			TRACE_LOG(_SLOG_INFO, "devn-mlb: Can't allocate rx packet to give to io-net");
			dev->stats.rx_failed_allocs++;
			return 0;
		}
		nb = data;
		niov = (net_iov_t *)(nb + 1);
		buf = (unsigned char *)(niov + 1);
		TAILQ_INSERT_HEAD(&dev->rx_npkt->buffers, nb, ptrs);
		nb->niov = 1;
		nb->net_iov = niov;
		niov->iov_base = buf;
		niov->iov_len = 1026;
		niov->iov_phys = dev->ion->mphys(buf);
		dev->rx_npkt->tot_iov = 1;
		dev->rx_npkt->flags = _NPKT_UP;
		dev->rx_npkt->org_data = buf;
		dev->rx_npkt->next = NULL;
		dev->rx_npkt->ref_cnt = 1;
		dev->rx_npkt->tot_iov = 1;
		dev->rx_npkt->req_complete = 0;
	} else {
		nb = TAILQ_FIRST(&dev->rx_npkt->buffers);
		niov = nb->net_iov;
		buf = niov->iov_base;
	}

	iov[0].iov_base = dev->rx_hdr;
	iov[0].iov_len = sizeof(dev->rx_hdr);
	iov[1].iov_base = buf + 14;
	iov[1].iov_len = 1012;
	n = readv(dev->rx_fd, iov, 2);
	if (n < 0) {
		if (errno == EAGAIN)
			TRACE_LOG(_SLOG_WARNING, "devn-mlb: Nothing to read");
		else {
			TRACE_LOG(_SLOG_ERROR, "devn-mlb: 'readv' error (%s)", strerror(errno));
			dev->stats.un.estats.internal_rx_errors++;
			ret = -1;
		}
	} else if (n < sizeof(dev->rx_hdr)) {
		TRACE_LOG(_SLOG_WARNING, "devn-mlb: Rx PM too small");
		dev->stats.un.estats.internal_rx_errors++;
	} else {
		addr = (unsigned short)(dev->rx_hdr[5] << 8 | dev->rx_hdr[6]);
		type = dev->rx_hdr[14] & 0xf0;
		len = (dev->rx_hdr[14] & 0x0f) << 8 | dev->rx_hdr[15];
		if (n - sizeof(dev->rx_hdr) < len) {
			TRACE_LOG(_SLOG_WARNING, "devn-mlb: Wrong data length (read: %u, expected: %u)", n - sizeof(dev->rx_hdr), len);
			dev->stats.un.estats.internal_rx_errors++;
		} else {
			TRACE_LOG(_SLOG_DEBUG1, "devn-mlb: PM read (len: %u, from: %04X)", n, addr);
			if (traceGetLevel(TRACE_DEFAULT) > _SLOG_DEBUG1)
				TRACE_LOG(_SLOG_DEBUG2, "   Header: %s", traceGetDataString(dev->rx_hdr, 16, str, sizeof(str)));
			if (type == 0xa0) {
				t = dev->rx_hdr[4];
				switch (t) {
				case 2:
				case 4:
					memset(buf, 0xff, 6);
					dev->stats.rxed_broadcast++;
					TRACE_LOG(_SLOG_INFO, "devn-mlb: Broadcast rcvd (type: 0x%02X, addr: 0x%04X)", t, addr);
					break;
				default:
					memcpy(buf, dev->cfg.current_address, 6);
					break;
				}
				memcpy(buf + 6, dev->cfg.current_address, 4);
				memcpy(buf + 10, &dev->rx_hdr[5], 2);
				memcpy(buf + 12, &dev->rx_hdr[10], 2);
				flen = len + 14;
				niov->iov_len = flen;
				dev->rx_npkt->framelen = flen;
				if (dev->ion->tx_up_start(dev->reg_hdl, dev->rx_npkt, 0, 0, dev->cell, dev->cfg.lan, 0, NULL) == NULL) {
					TRACE_LOG(_SLOG_DEBUG2, "devn-mlb: Give %d bytes to io-net", flen);
					dev->stats.rxed_ok++;
					dev->stats.octets_rxed_ok += n;
					dev->rx_npkt = NULL;
				} else {
					TRACE_LOG(_SLOG_ERROR, "devn-mlb: Can't give packet to io-net");
					dev->stats.un.estats.internal_rx_errors++;
				}
			} else if (type == 0) {
				if (len > 2) {
					TRACE_LOG(_SLOG_INFO, "devn-mlb: Control frame rcvd (0x%02X%02X, %d)", buf[14], buf[15],
						buf[16]);
					if (dev->cfg.current_address[4] != buf[14] || dev->cfg.current_address[5] != buf[15]) {
						dev->cfg.current_address[4] = buf[14];
						dev->cfg.current_address[5] = buf[15];
						TRACE_LOG(_SLOG_INFO, "devn-mlb: Change MAC address to %02X-%02X-%02X-%02X-%02X-%02X",
							dev->cfg.current_address[0], dev->cfg.current_address[1], dev->cfg.current_address[2],
							dev->cfg.current_address[3], dev->cfg.current_address[4], dev->cfg.current_address[5]);
						if (mlb_dl_advert(dev->reg_hdl, mlb_registrant.func_hdl) == -1) {
							TRACE_LOG(_SLOG_ERROR, "devn-mlb: Can't advertise to io-net");
							dev->stats.un.estats.internal_rx_errors++;
						}
					}
					if (buf[16] == 1) {
						if (dev->cfg.flags & NIC_FLAG_LINK_DOWN) {
							TRACE_LOG(_SLOG_INFO, "devn-mlb: Link up");
							dev->cfg.flags &= ~NIC_FLAG_LINK_DOWN;
						}
					} else {
						if ((dev->cfg.flags & NIC_FLAG_LINK_DOWN) == 0) {
							TRACE_LOG(_SLOG_INFO, "devn-mlb: Link down");
							dev->cfg.flags |= NIC_FLAG_LINK_DOWN;
						}
					}
				}
			} else {
				TRACE_LOG(_SLOG_WARNING, "devn-mlb: Wrong packet type received (type: 0x%01X)", type >> 4);
				dev->stats.un.estats.internal_rx_errors++;
			}
		}
	}
	return ret;
}
