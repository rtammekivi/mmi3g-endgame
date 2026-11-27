#include <devctl.h>
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <net/if_types.h>
#include <sys/slog.h>
#include <drvr/nicsupport.h>
#include "trace.h"
#include "device.h"

#define DCMD_MLB_QUEUE_SIZE		__DIOT(_DCMD_MISC, 5, int)
#define DCMD_MLB_FILTER			__DIOT(_DCMD_MISC, 6, char[200])
#define DCMD_MLB_DELAY			__DIOT(_DCMD_MISC, 8, int)

extern io_net_registrant_t mlb_registrant __asm__("d_0000d0c8") __attribute__((visibility("hidden")));
extern char *mlb_opts[] __asm__("d_0000d118") __attribute__((visibility("hidden")));
void mlb_rx_thread(THREAD *t, void *arg) __attribute__((visibility("hidden")));
void mlb_tx_thread(THREAD *t, void *arg) __attribute__((visibility("hidden")));

#define DEVCTL(fd, dcmd, data, size) ({ devctl((fd), (dcmd), (data), (size), NULL); })
#define RODATA_STR __attribute__((section(".rodata.str1.4,\"aMS\",@progbits,1!")))

static __attribute__((used)) int mlb_init(void *dll_hdl, dispatch_t *dpp, io_net_self_t *ion, char *options)
{
	DEVICE *dev;
	nic_config_t *cfg;
	char *opts, *value, *freeptr;
	unsigned broadcast;
	int qsize;
	uint16_t lan;
	int err, c;
	static const char rx_mod[] RODATA_STR = "/dev/mlb/mod2";
	static const char tx_mod[] RODATA_STR = "/dev/mlb/mod3";
	static const char description[] RODATA_STR = "MLB network driver";

	TRACE_DEFAULT = traceInit(20001, 1200, 0);
	if (TRACE_DEFAULT == NULL) {
		perror("devn-mlb: Can't create trace instance\n");
		errno = ENOMEM;
		return -1;
	}
	dev = calloc(sizeof(*dev), 1);
	if (dev == NULL) {
		errno = ENOMEM;
		return -1;
	}
	dev->dll_hdl = dll_hdl;
	dev->ion = ion;
	dev->reg_hdl = -1;
	dev->filter[0] = 0;
	dev->broadcast = 0xffff;
	dev->rx_thread = NULL;
	dev->rx_fd = -1;
	memcpy(dev->rx_mod, rx_mod, sizeof(rx_mod));
	dev->rx_npkt = NULL;
	dev->tx_thread = NULL;
	dev->tx_fd = -1;
	memcpy(dev->tx_mod, tx_mod, sizeof(tx_mod));
	dev->tx_iov = NULL;
	dev->tx_niov = 0;
	dev->delay = 0;
	dev->tx_head = NULL;
	dev->tx_tail = NULL;
	dev->tx_hdr[2] = 5;
	dev->tx_hdr[3] = 12;
	dev->tx_hdr[4] = 1;
	dev->tx_hdr[7] = 0;
	dev->tx_hdr[12] = 0;
	dev->tx_hdr[13] = 0;
	dev->tx_mutex = mutexCreate();
	if (dev->tx_mutex == NULL) {
		TRACE_LOG(_SLOG_ERROR, "devn-mlb: Can't create tx mutex");
		free(dev);
		errno = ENOMEM;
		return -1;
	}
	cfg = &dev->cfg;
	dev->stats.revision = NIC_STATS_REVISION;
	dev->stats.media = 6;
	dev->stats.valid_stats = NIC_STAT_TX_FAILED_ALLOCS | NIC_STAT_RX_FAILED_ALLOCS;
	dev->stats.un.estats.valid_stats = NIC_ETHER_STAT_INTERNAL_TX_ERRORS | NIC_ETHER_STAT_INTERNAL_RX_ERRORS;
	cfg->flags = NIC_FLAG_MULTICAST;
	cfg->mtu = 1022;
	cfg->mru = 1022;
	memset(cfg->permanent_address, 0, sizeof(cfg->permanent_address));
	memset(cfg->current_address, 0, sizeof(cfg->current_address));
	cfg->verbose = 3;
	cfg->media_rate = -1;
	cfg->device_revision = 1;
	cfg->serial_number = 1;
	cfg->media = 6;
	cfg->duplex = 0;
	cfg->num_mem_windows = 0;
	cfg->num_io_windows = 0;
	cfg->num_irqs = 0;
	cfg->num_dma_channels = 0;
	cfg->connector = NIC_CONNECTOR_FIBER;
	cfg->revision = NIC_CONFIG_REVISION;
	cfg->mac_length = 6;
	cfg->lan = -1;
	memcpy(cfg->device_description, description, sizeof(description));
	strcpy((char *)cfg->uptype, "en");
	cfg->iftype = IFT_ETHER;
	cfg->priority = 21;
	err = 0;
	if (options != NULL) {
		opts = freeptr = strdup(options);
		if (opts == NULL)
			err = ENOMEM;
		else {
			while (*opts != 0) {
				c = getsubopt(&opts, mlb_opts, &value);
				if (c == -1) {
					if (nic_parse_options(&dev->cfg, value) != 0) {
						err = EINVAL;
						break;
					}
					continue;
				}
				switch (c) {
				case 0:
					strcpy(dev->rx_mod, value);
					break;
				case 1:
					strcpy(dev->tx_mod, value);
					break;
				case 2:
					strcpy(dev->filter, value);
					break;
				case 3:
					dev->delay = atoi(value);
					break;
				case 4:
					sscanf(value, "%x", &broadcast);
					dev->broadcast = broadcast;
					break;
				}
			}
			free(freeptr);
		}
		errno = err;
	}
	if (err != 0) {
		free(dev);
		err = -1;
		return err;
	}
	traceSetLevel(TRACE_DEFAULT, dev->cfg.verbose);
	TRACE_LOG(_SLOG_INFO, "devn-mlb: Label: %s", getInfo("PLABEL"));
	TRACE_LOG(_SLOG_INFO, "devn-mlb: QNX  : %s", getInfo("QNX_LABEL"));
	TRACE_LOG(_SLOG_INFO, "devn-mlb: Built: %s", getInfo("DATE"));
	TRACE_LOG(_SLOG_INFO, "devn-mlb: Options:");
	TRACE_LOG(_SLOG_INFO, "devn-mlb:   Verbose level:  %u", dev->cfg.verbose);
	TRACE_LOG(_SLOG_INFO, "devn-mlb:   Filter library: '%s'", dev->filter);
	TRACE_LOG(_SLOG_INFO, "devn-mlb:   Broadcast addr: 0x%04X", dev->broadcast);
	TRACE_LOG(_SLOG_INFO, "devn-mlb:   Rx module id:   '%s'", dev->rx_mod);
	TRACE_LOG(_SLOG_INFO, "devn-mlb:   Tx module id:   '%s'", dev->tx_mod);
	do {
		qsize = 1100;
		dev->rx_fd = open(dev->rx_mod, O_RDONLY | O_NONBLOCK);
		if (dev->rx_fd < 0) {
			TRACE_LOG(_SLOG_ERROR, "devn-mlb: Can't open MLB rx module '%s'", dev->rx_mod);
			break;
		}
		if (DEVCTL(dev->rx_fd, DCMD_MLB_QUEUE_SIZE, &qsize, sizeof(qsize)) != 0) {
			TRACE_LOG(_SLOG_ERROR, "devn-mlb: Unable to set queue size %u ('%s')", qsize, dev->rx_mod);
			break;
		}
		if (dev->filter[0] != 0) {
			if (DEVCTL(dev->rx_fd, DCMD_MLB_FILTER, dev->filter, strlen(dev->filter) + 1) != 0) {
				TRACE_LOG(_SLOG_ERROR, "devn-mlb: Unable to load filter '%s' ('%s')", dev->filter, dev->rx_mod);
				break;
			}
		}
		dev->tx_fd = open(dev->tx_mod, O_WRONLY | O_NONBLOCK);
		if (dev->tx_fd < 0) {
			TRACE_LOG(_SLOG_ERROR, "devn-mlb: Can't open MLB tx module '%s'", dev->tx_mod);
			break;
		}
		if (DEVCTL(dev->tx_fd, DCMD_MLB_QUEUE_SIZE, &qsize, sizeof(qsize)) != 0) {
			TRACE_LOG(_SLOG_ERROR, "devn-mlb: Unable to set queue size %u ('%s')", qsize, dev->tx_mod);
			break;
		}
		if (DEVCTL(dev->tx_fd, DCMD_MLB_DELAY, &dev->delay, sizeof(dev->delay)) != 0) {
			TRACE_LOG(_SLOG_ERROR, "devn-mlb: Unable to set transmission delay %u ('%s')", dev->delay, dev->tx_mod);
			break;
		}
		if (dev->filter[0] != 0) {
			if (DEVCTL(dev->tx_fd, DCMD_MLB_FILTER, dev->filter, strlen(dev->filter) + 1) != 0) {
				TRACE_LOG(_SLOG_ERROR, "devn-mlb: Unable to load filter '%s' ('%s')", dev->filter, dev->tx_mod);
				break;
			}
		}
		mlb_registrant.func_hdl = dev;
		mlb_registrant.top_type = (char *)dev->cfg.uptype;
		if (dev->cfg.lan != -1) {
			mlb_registrant.flags |= _REG_ENDPOINT_ARG;
			lan = dev->cfg.lan;
		}
		if (dev->ion->reg(dev->dll_hdl, &mlb_registrant, &dev->reg_hdl, &dev->cell, &lan) < 0) {
			TRACE_LOG(_SLOG_ERROR, "devn-mlb: Can't register with io-net");
			break;
		}
		dev->cfg.lan = lan;
		if (mlb_dl_advert(dev->reg_hdl, mlb_registrant.func_hdl) == -1) {
			TRACE_LOG(_SLOG_ERROR, "devn-mlb: Can't advertise to io-net");
			break;
		}
		dev->rx_thread = threadInit();
		if (dev->rx_thread == NULL) {
			TRACE_LOG(_SLOG_ERROR, "devn-mlb: Can't start receiver thread");
			break;
		}
		threadStart(dev->rx_thread, mlb_rx_thread, dev->cfg.priority, dev);
		dev->tx_thread = threadInit();
		if (dev->tx_thread == NULL) {
			TRACE_LOG(_SLOG_ERROR, "devn-mlb: Can't start transmitter thread");
			break;
		}
		threadStart(dev->tx_thread, mlb_tx_thread, dev->cfg.priority, dev);
		return 0;
	} while (0);
	TRACE_LOG(_SLOG_ERROR, "devn-mlb: Can't register device");
	mlb_shutdown2(dev->reg_hdl, dev);
	errno = EACCES;
	err = -1;
	return err;
}
