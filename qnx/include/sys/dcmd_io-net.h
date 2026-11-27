




#ifndef __DCMD_IO_NET_H_INCLUDED
#define __DCMD_IO_NET_H_INCLUDED

#include <devctl.h>

#include <_pack64.h>

#include <sys/io-net.h>

#define DCMD_IO_NET_MAX_QUEUE      __DIOT(_DCMD_NET, 10, unsigned)







#define DCMD_IO_NET_PROMISCUOUS    __DIOT(_DCMD_NET, 12, int)
#define DCMD_IO_NET_WIFI           __DIOTF(_DCMD_NET, 14, nic_wifi_dcmd_t)
#define DCMD_IO_NET_REDIRECT_BELOW __DIOT(_DCMD_NET, 15, struct _io_net_dcmd_redirect)
#define DCMD_IO_NET_VERSION        __DIOF(_DCMD_NET, 16, unsigned)
#define DCMD_IO_NET_CHANGE_MCAST   __DIOT(_DCMD_NET, 17, struct _io_net_msg_mcast)
#define DCMD_IO_NET_INSTANCE       __DIOF(_DCMD_NET, 18, unsigned)
#define DCMD_IO_NET_TX_FLUSH       __DIOT(_DCMD_NET, 19, int)
#define DCMD_IO_NET_MIIPHY         __DIOTF(_DCMD_NET, 20, nic_miiphy_dcmd_t)
#define DCMD_IO_NET_GET_CONFIG     __DIOF(_DCMD_NET, 21, nic_config_t)
#define DCMD_IO_NET_GET_STATS      __DIOF(_DCMD_NET, 22, nic_stats_t)
#define DCMD_IO_NET_STATIC         __DIOF(_DCMD_NET, 23, unsigned)

#include <_packpop.h>

#endif
