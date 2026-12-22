#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/neutrino.h>
#include <sys/slog.h>
#include <sys/syspage.h>
#include <sys/trace.h>
#include "trace.h"
#include "thread.h"
#include "options.h"
#include "hal.h"
#include "device.h"
#include "handler.h"

#define TIMER_NOW()		((unsigned)(ClockCycles() >> CLOCKCYCLES_INCR_BIT))
#define TIMER_RATE()	(SYSPAGE_ENTRY(qtime)->cycles_per_sec >> CLOCKCYCLES_INCR_BIT)

#define TAG_COUNT		0x0000ffff
#define TAG_FLAGS		0xffff0000
#define TAG_LAST		0x00010000
#define TAG_NEXT		0x00020000
#define TAG_FIRST		0x00040000
#define TAG_ERROR		0x00080000

#define TX_TIMEOUT		10000

typedef struct {
	DEVICE					*dev;
	THREAD					*thread;
	EVENT					*event;
} HANDLER;

static HANDLER *handlers;

static void rxThread(THREAD *t, void *arg)
{
	HANDLER *h = arg;
	DEVICE *dev;
	EVENT *event;
	int active, chid, coid, ret;
	struct _pulse pulse;
	MESSAGE *msg;
	unsigned tag, start, size;

	if (t != NULL && h != NULL) {
		dev = h->dev;
		active = 0;
		TRACE_LOG(_SLOG_INFO, "dev-mlb: [rx mod %u] Thread started", dev->mod);
		chid = threadCreateChannel(0);
		coid = threadConnectToChannel(chid);
		event = threadCreateEvent(coid, options.priority);
		if (event == NULL) {
			TRACE_LOG(_SLOG_ERROR, "dev-mlb: [rx mod %u] Can't create rx interrupt event", dev->mod);
		} else {
			threadCreateTerminationEvent(t, coid, 30);
			threadSetState(t, THREAD_STATE_RUNNING);
			halSetEvent(dev->mod, &event->ev, dev);
			for (;;) {
				start = TIMER_NOW();
				halEnableInterrupt(dev->mod);
				ret = threadWaitForEvents(t, chid, &pulse, 0);
				if (ret == 0) {
					TraceEvent(_NTO_TRACE_INSERTUSRSTREVENT, 20, "Read message start");
					dev->trigger_count++;
					for (;;) {
						msg = queueGetWriteData(dev->queue);
						if (msg != NULL) {
							tag = halGetTag(dev->mod);
							if (tag & TAG_ERROR) {
								switch ((tag >> 16) & 7) {
								case 0:
									TRACE_LOG(_SLOG_INFO, "dev-mlb: [rx mod %u] Message discarded", dev->mod);
									break;
								case 1:
									TRACE_LOG(_SLOG_ERROR, "dev-mlb: [rx mod %u] Protocol error (tag: 0x%08X)", dev->mod, tag);
									dev->error_count++;
									break;
								default:
									TRACE_LOG(_SLOG_ERROR, "dev-mlb: [rx mod %u] Unknown error (tag: 0x%08X)", dev->mod, tag);
									dev->error_count++;
									break;
								}
								active = 0;
							} else if ((tag & TAG_FLAGS) == 0 || (tag & TAG_COUNT) == 0) {
								TRACE_LOG(_SLOG_ERROR, "dev-mlb: [rx mod %u] Invalid tag received (tag: 0x%08X)", dev->mod, tag);
								dev->error_count++;
								active = 0;
							} else {
								if (active == 1) {
									if (tag & TAG_FIRST) {
										TRACE_LOG(_SLOG_ERROR, "dev-mlb: [rx mod %u] Start without end (tag: 0x%08X)", dev->mod, tag);
										dev->error_count++;
										active = 0;
									}
								} else {
									if (tag & TAG_FIRST) {
										msg->len = 0;
										active = 1;
									} else {
										TRACE_LOG(_SLOG_ERROR, "dev-mlb: [rx mod %u] Incomplete buffer read (tag: 0x%08X)", dev->mod, tag);
										dev->error_count++;
									}
								}
								if (active == 1) {
									size = msg->len + (tag & TAG_COUNT) * 4;
									if (queueGetWriteSize(dev->queue) - sizeof(MESSAGE) < size) {
										if (size < dev->max_size) {
											size = dev->max_size;
										} else {
											size += 100;
											TRACE_LOG(_SLOG_WARNING,
												"dev-mlb: [rx mod %u] Queue element enlarged to unexpected size (max: %u bytes)",
												dev->mod, dev->max_size);
										}
										msg = queueGetWriteDataExt(dev->queue, size + sizeof(MESSAGE));
										TRACE_LOG(_SLOG_INFO, "dev-mlb: [rx mod %u] Queue element enlarged to %u bytes", dev->mod, size);
									}
									if (msg != NULL) {
										TraceEvent(_NTO_TRACE_INSERTUSRSTREVENT, 20, "Read data");
										halReadData(dev->mod, tag & TAG_COUNT, (unsigned *)(msg->data + msg->len));
										TraceEvent(_NTO_TRACE_INSERTUSRSTREVENT, 20, "Read data end");
										msg->len += (tag & TAG_COUNT) * 4;
										if (tag & TAG_LAST) {
											active = 0;
											if (dev->trace == 1)
												TRACE_LOG(_SLOG_DEBUG2, "dev-mlb: [rx mod %u] Msg received: %s", dev->mod,
													traceGetDataString(msg->data, msg->len, dev->trace_buf, sizeof(dev->trace_buf)));
											dev->msg_count++;
											dev->max_len = msg->len >= dev->max_len ? msg->len : dev->max_len;
											queueWriteDone(dev->queue);
											deviceNotify(dev);
											TraceEvent(_NTO_TRACE_INSERTUSRSTREVENT, 21, "Read message end");
										}
									} else {
										TRACE_LOG(_SLOG_ERROR, "dev-mlb: [rx mod: %u] Not enough queue memory", dev->mod);
										dev->error_count++;
										active = 0;
									}
								}
							}
							break;
						}
						if ((unsigned)((unsigned long long)(TIMER_NOW() - start) / (TIMER_RATE() / 1000)) >= 5000) {
							TRACE_LOG(_SLOG_ERROR, "dev-mlb: [rx mod %u] Unfinished message over %u ms", dev->mod, 5000);
							active = 0;
							break;
						}
						threadSleepUs(500);
					}
				} else {
					if (ret != EINTR)
						TRACE_LOG(_SLOG_ERROR, "dev-mlb: [rx mod %u] Error waiting for pulse", dev->mod);
					break;
				}
			}
			threadSetState(t, THREAD_STATE_TERMINATING);
			halDisableInterrupt(dev->mod);
			halClearEvent(dev->mod);
			threadDisconnectFromChannel(coid);
			threadDestroyChannel(chid);
			threadDestroyEvent(event);
			TRACE_LOG(_SLOG_INFO, "dev-mlb: [rx mod %u] Thread terminated", dev->mod);
		}
	} else {
		TRACE_LOG(_SLOG_ERROR, "dev-mlb: Invalid arguments to start receiver thread");
	}
}

static void txThread(THREAD *t, void *arg)
{
	HANDLER *h = arg;
	DEVICE *dev;
	int reader, int_chid, int_coid, chid, coid, ret;
	EVENT *int_event;
	struct _pulse pulse;
	MESSAGE *msg;
	unsigned char *data;
	unsigned tag, len, words;

	if (t != NULL && h != NULL) {
		dev = h->dev;
		TRACE_LOG(_SLOG_INFO, "dev-mlb: [tx mod %u] Thread started", dev->mod);
		int_chid = threadCreateChannel(0);
		int_coid = threadConnectToChannel(int_chid);
		int_event = threadCreateEvent(int_coid, options.priority);
		if (int_event == NULL) {
			TRACE_LOG(_SLOG_ERROR, "dev-mlb: [tx mod %u] Can't create interrupt event", dev->mod);
		} else {
			chid = threadCreateChannel(0);
			coid = threadConnectToChannel(chid);
			h->event = threadCreateEvent(coid, options.priority);
			if (h->event == NULL) {
				TRACE_LOG(_SLOG_ERROR, "dev-mlb: [tx mod %u] Can't create tx event", dev->mod);
			} else {
				reader = queueCreateReader(dev->queue);
				if (reader == -1) {
					TRACE_LOG(_SLOG_ERROR, "dev-mlb: [tx mod %u] Can't create read handle", dev->mod);
				} else {
					threadCreateTerminationEvent(t, int_coid, 30);
					threadCreateTerminationEvent(t, coid, 30);
					threadSetState(t, THREAD_STATE_RUNNING);
					threadSendEvent(t, h->event, 0);
					halSetEvent(dev->mod, &int_event->ev, dev);
					dev->time = TIMER_NOW();
					for (;;) {
						ret = threadWaitForEvents(t, chid, &pulse, 0);
						if (ret == 0) {
							msg = queueGetReadData(dev->queue, reader);
							if (msg != NULL) {
								TraceEvent(_NTO_TRACE_INSERTUSRSTREVENT, 10, "Write message start");
								dev->trigger_count++;
								tag = 0;
								len = msg->len;
								data = msg->data;
								threadWaitUs(dev->time, msg->delay);
								while (len != 0) {
									tag &= TAG_FLAGS;
									if (dev->buffer_size < len) {
										if (tag == 0)
											tag = TAG_FIRST;
										else
											tag = TAG_NEXT;
										tag |= (dev->buffer_size + 3) / 4;
										TraceEvent(_NTO_TRACE_INSERTUSRSTREVENT, 10, "Write data");
										halWriteData(dev->mod, (dev->buffer_size + 3) / 4, (unsigned *)data);
										TraceEvent(_NTO_TRACE_INSERTUSRSTREVENT, 10, "Write data end");
										data += dev->buffer_size;
										len -= dev->buffer_size;
									} else {
										if (tag == 0)
											tag = TAG_FIRST | TAG_NEXT | TAG_LAST;
										else
											tag = TAG_NEXT | TAG_LAST;
										words = (len + 3) / 4;
										tag |= words;
										TraceEvent(_NTO_TRACE_INSERTUSRSTREVENT, 10, "Write data");
										halWriteData(dev->mod, words, (unsigned *)data);
										TraceEvent(_NTO_TRACE_INSERTUSRSTREVENT, 10, "Write data end");
										len = 0;
									}
									halEnableInterrupt(dev->mod);
									halSetTag(dev->mod, tag);
									if (dev->trace == 1)
										TRACE_LOG(_SLOG_DEBUG2, "dev-mlb: [tx mod %u] Tag 0x%08X written", dev->mod, tag);
									ret = threadWaitForEvents(t, int_chid, &pulse, TX_TIMEOUT);
									if (ret == ETIMEDOUT) {
										TRACE_LOG(_SLOG_ERROR, "dev-mlb: [tx mod %u] Waiting for interrupt timed out (%u ms, tag: 0x%08X, len: %u, rLen: %u)",
											dev->mod, TX_TIMEOUT, tag, msg->len, len);
										halDumpRegisters(dev->mod);
										halDisableInterrupt(dev->mod);
										dev->error_count++;
										break;
									}
									if (ret == EINTR)
										break;
								}
								dev->time = TIMER_NOW();
								if (dev->trace == 1)
									TRACE_LOG(_SLOG_DEBUG2, "dev-mlb: [tx mod %u] Msg transmitted: %s", dev->mod,
										traceGetDataString(msg->data, msg->len, dev->trace_buf, sizeof(dev->trace_buf)));
								dev->msg_count++;
								dev->max_len = msg->len >= dev->max_len ? msg->len : dev->max_len;
								deviceReply(msg->wait, msg->rcvid, msg->len);
								queueReadDone(dev->queue, reader);
								TraceEvent(_NTO_TRACE_INSERTUSRSTREVENT, 11, "Write message end");
							}
						} else {
							if (ret != EINTR)
								TRACE_LOG(_SLOG_ERROR, "dev-mlb: [tx mod %u] Error waiting for pulse", dev->mod);
							break;
						}
					}
					threadSetState(t, THREAD_STATE_TERMINATING);
					queueDestroyReader(dev->queue, reader);
					halClearEvent(dev->mod);
					threadDisconnectFromChannel(int_coid);
					threadDestroyChannel(int_chid);
					threadDestroyEvent(int_event);
					threadDisconnectFromChannel(coid);
					threadDestroyChannel(chid);
					threadDestroyEvent(h->event);
					h->event = NULL;
					TRACE_LOG(_SLOG_INFO, "dev-mlb: [tx mod %u] Thread terminated", dev->mod);
				}
			}
		}
	} else {
		TRACE_LOG(_SLOG_ERROR, "dev-mlb: Invalid arguments to start transmitter thread");
	}
}

int handlerInit(void)
{
	unsigned i;
	int ret = -1;

	if (options.flags & 1) {
		for (i = 0; i < halGetModuleCount(); i++)
			halDisableInterrupt(i);
	}
	if (halAttachInterrupt() != 0) {
		TRACE_LOG(_SLOG_ERROR, "dev-mlb: Can't attach interrupts");
	} else {
		handlers = calloc(halGetModuleCount(), sizeof(*handlers));
		if (handlers == NULL) {
			TRACE_LOG(_SLOG_ERROR, "dev-mlb: Can't allocate thread parameters");
		} else {
			for (i = 0; i < halGetModuleCount(); i++) {
				handlers[i].dev = NULL;
				handlers[i].thread = NULL;
				handlers[i].event = NULL;
			}
			ret = 0;
		}
	}
	return ret;
}

int handlerStart(DEVICE *dev)
{
	HANDLER *h;
	int ret = -1;

	if (dev != NULL) {
		h = &handlers[dev->mod];
		if (h->thread == NULL) {
			h->dev = dev;
			h->thread = threadInit();
			if (h->thread != NULL) {
				if (threadStart(h->thread, (dev->type & 0x0f) ? rxThread : txThread, options.priority, h) != -1)
					ret = 0;
			}
		} else
			ret = 0;
	}
	return ret;
}

void handlerReset(void)
{
	unsigned i;

	for (i = 0; i < halGetModuleCount(); i++) {
		if (handlers[i].thread != NULL) {
			threadDestroy(handlers[i].thread, 1000);
			handlers[i].thread = NULL;
		}
	}
	halReset();
	for (i = 0; i < halGetModuleCount(); i++) {
		if (handlers[i].dev != NULL)
			handlerStart(handlers[i].dev);
	}
}

void handlerDestroy(void)
{
	unsigned i;

	if (handlers != NULL) {
		for (i = 0; i < halGetModuleCount(); i++) {
			if (handlers[i].thread != NULL)
				threadDestroy(handlers[i].thread, 1000);
		}
		free(handlers);
	}
	halDetachInterrupt();
}

void handlerTrigger(unsigned mod)
{
	threadSendEvent(handlers[mod].thread, handlers[mod].event, 0);
}
