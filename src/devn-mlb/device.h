#ifndef DEVICE_H
#define DEVICE_H

#include <sys/io-net.h>
#include <hw/nicinfo.h>
#include "mutex.h"
#include "thread.h"

typedef struct {
	nic_config_t			cfg;
	nic_stats_t				stats;
	io_net_self_t			*ion;
	void					*dll_hdl;
	int						reg_hdl;
	uint16_t				cell;
	char					filter[100];
	uint16_t				broadcast;
	THREAD					*rx_thread;
	int						rx_fd;
	char					rx_mod[50];
	unsigned char			rx_hdr[16];
	npkt_t					*rx_npkt;
	THREAD					*tx_thread;
	int						tx_fd;
	char					tx_mod[50];
	unsigned char			tx_hdr[16];
	iov_t					*tx_iov;
	unsigned				tx_niov;
	unsigned				delay;
	npkt_t					*tx_head;
	npkt_t					*tx_tail;
	pthread_mutex_t			*tx_mutex;
	EVENT					*tx_event;
} DEVICE;

const char *getInfo(const char *key);
int mlb_deregister(DEVICE *dev);
void mlb_rx_thread(THREAD *t, void *arg);
void mlb_tx_thread(THREAD *t, void *arg);
int mlb_shutdown2(int reg_hdl, void *hdl);
int mlb_dl_advert(int reg_hdl, void *hdl);
int mlb_rx_process(DEVICE *dev);

#endif
