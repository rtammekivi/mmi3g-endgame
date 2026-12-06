#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/neutrino.h>
#include <sys/slog.h>
#include <sys/syspage.h>
#include <sys/uio.h>
#include "trace.h"
#include "device.h"

__asm__(".hidden mlb_tx_thread");

void mlb_tx_thread(THREAD *t, void *arg)
{
	DEVICE *dev = arg;
	struct _pulse pulse;
	unsigned char eth[14];
	char str[60];
	npkt_t *npkt = NULL;
	int chid, coid, ret;
	net_buf_t *nb;
	net_iov_t *iov;
	int i;
	unsigned left, n, type, start;
	uint64_t ticks, rate;

	if (TRACE_DEFAULT->level >= _SLOG_INFO) {
		if (!TRACE_DEFAULT->channel) {
			if (slogf(_SLOG_SETCODE(TRACE_DEFAULT->major, TRACE_DEFAULT->minor), _SLOG_INFO, "devn-mlb: Tx thread started") == -1)
				perror("trace: could not write slog event");
		} else {
			__asm__ __volatile__ ("" : "=r" (chid));
			printf("%u - %08u: ", TRACE_DEFAULT->minor, traceGetTime(TRACE_DEFAULT));
			printf("devn-mlb: Tx thread started");
			printf("\n");
		}
	}
	chid = threadCreateChannel(0);
	coid = threadConnectToChannel(chid);
	dev->tx_event = threadCreateEvent(coid, dev->cfg.priority);
	threadCreateEvent(coid, dev->cfg.priority);
	threadCreateTerminationEvent(t, coid, 30);
	threadSetState(t, THREAD_STATE_RUNNING);
	threadSendEvent(t, dev->tx_event, 0);
	for (;;) {
		ret = threadWaitForEvents(t, chid, &pulse, 0);
		if (ret == 0) {
			if ((pulse.code == dev->tx_event->ev.sigev_code || npkt == NULL) && npkt == NULL) {
				mutexLock(dev->tx_mutex);
				npkt = dev->tx_head;
				if (npkt != NULL) {
					dev->tx_head = npkt->next;
					npkt->next = NULL;
					if (dev->tx_tail == npkt)
						dev->tx_tail = NULL;
				}
				mutexUnlock(dev->tx_mutex);
				if (npkt != NULL) {
					if (npkt->tot_iov == 0) {
						TRACE_LOG(_SLOG_WARNING, "devn-mlb: No valid tx IOV structure");
						dev->stats.un.estats.internal_tx_errors++;
					} else if (npkt->framelen - 14 > 1008) {
						TRACE_LOG(_SLOG_WARNING, "devn-mlb: Tx packet too long (length: %u, max: 1008)", npkt->framelen - 14);
						dev->stats.un.estats.internal_tx_errors++;
					} else if ((dev->cfg.flags & NIC_FLAG_LINK_DOWN) == 0) {
						if (npkt->tot_iov + 2U > dev->tx_niov) {
							TRACE_LOG(_SLOG_DEBUG2, "devn-mlb: Allocate new tx IOV array");
							if (dev->tx_iov != NULL)
								free(dev->tx_iov);
							dev->tx_niov = npkt->tot_iov + 2;
							dev->tx_iov = malloc(dev->tx_niov * sizeof(iov_t));
						}
						if (dev->tx_iov == NULL) {
							TRACE_LOG(_SLOG_ERROR, "devn-mlb: Can't allocate tx IOV array");
							dev->stats.tx_failed_allocs++;
							goto dereg;
						} else {
							unsigned len, niov;

							memset(eth, 0, sizeof(eth));
							len = npkt->framelen - 14;
							SETIOV(&dev->tx_iov[0], dev->tx_hdr, sizeof(dev->tx_hdr));
							niov = 1;
							left = 14;
							for (nb = TAILQ_FIRST(&npkt->buffers); nb != NULL; nb = TAILQ_NEXT(nb, ptrs)) {
								for (i = 0, iov = nb->net_iov; i < nb->niov; i++, iov++) {
									if (left != 0) {
										n = iov->iov_len;
										if (n > left)
											n = left;
										memcpy(&eth[14 - left], iov->iov_base, n);
										left -= n;
										if (iov->iov_len > n) {
											SETIOV(&dev->tx_iov[niov], (char *)iov->iov_base + n, iov->iov_len - n);
											niov++;
										}
									} else {
										SETIOV(&dev->tx_iov[niov], iov->iov_base, iov->iov_len);
										niov++;
									}
								}
							}
							if (left == 0) {
								start = ClockCycles() >> CLOCKCYCLES_INCR_BIT;
								if (eth[3] == 1)
									type = 0xb0;
								else
									type = 0xa0;
								if (eth[4] == 0xff && eth[5] == 0xff) {
									eth[4] = dev->broadcast >> 8;
									eth[5] = dev->broadcast;
								}
								dev->tx_hdr[0] = (len + 14) >> 8;
								dev->tx_hdr[1] = len + 14;
								dev->tx_hdr[5] = eth[4];
								dev->tx_hdr[6] = eth[5];
								dev->tx_hdr[8] = (len + 6) >> 8;
								dev->tx_hdr[9] = len + 6;
								dev->tx_hdr[10] = eth[12];
								dev->tx_hdr[11] = eth[13];
								dev->tx_hdr[14] = (len >> 8) | type;
								dev->tx_hdr[15] = len;
								for (;;) {
									if (writev(dev->tx_fd, dev->tx_iov, niov) == -1) {
										if (errno == ENOMEM) {
											threadSleepUs(300);
											TRACE_LOG(_SLOG_ERROR, "devn-mlb: Retry");
											ticks = (unsigned)(ClockCycles() >> CLOCKCYCLES_INCR_BIT) - start;
											rate = SYSPAGE_ENTRY(qtime)->cycles_per_sec >> CLOCKCYCLES_INCR_BIT;
											if ((unsigned)(ticks / (rate / 1000)) >= 500) {
												TRACE_LOG(_SLOG_ERROR, "devn-mlb: 'writev' error (transmission retry over %d ms)", 500);
												dev->stats.un.estats.internal_tx_errors++;
												npkt->flags |= _NPKT_NOT_TXED;
												break;
											}
										} else {
											TRACE_LOG(_SLOG_ERROR, "devn-mlb: 'writev' error (%s)", strerror(errno));
											dev->stats.un.estats.internal_tx_errors++;
											npkt->flags |= _NPKT_NOT_TXED;
											goto dereg;
										}
									} else {
										TRACE_LOG(_SLOG_DEBUG1, "devn-mlb: PM sent (len: %u, to: %02X%02X, frame: %u)", len + 16,
											dev->tx_hdr[5], dev->tx_hdr[6], dev->tx_hdr[13]);
										if (traceGetLevel(TRACE_DEFAULT) > _SLOG_DEBUG1)
											TRACE_LOG(_SLOG_DEBUG2, "   Header: %s)",
												traceGetDataString(dev->tx_hdr, 16, str, sizeof(str)));
										dev->stats.txed_ok++;
										dev->stats.octets_txed_ok += len + 14;
										break;
									}
								}
							} else {
								TRACE_LOG(_SLOG_ERROR, "devn-mlb: Tx ethernet header incomplete");
								npkt->flags |= _NPKT_NOT_TXED;
							}
						}
					}
					if (dev->ion->tx_done(dev->reg_hdl, npkt) == -1)
						TRACE_LOG(_SLOG_ERROR, "devn-mlb: Can't release tx io-net packet ('%s')", strerror(errno));
					npkt = NULL;
					if (0) {
				dereg:
						mlb_deregister(dev);
						break;
					}
				}
			}
		} else {
			if (ret != EINTR)
				TRACE_LOG(_SLOG_ERROR, "devn-mlb: Error in waiting for tx pulse");
			break;
		}
	}
	out:
	threadSetState(t, THREAD_STATE_TERMINATING);
	threadDisconnectFromChannel(coid);
	threadDestroyChannel(chid);
	threadDestroyEvent(dev->tx_event);
	TRACE_LOG(_SLOG_INFO, "devn-mlb: Tx thread terminated");
}
