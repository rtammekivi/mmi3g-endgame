












#ifndef _DRVR_SUPPORT_H_INCLUDED
#define _DRVR_SUPPORT_H_INCLUDED

#include <stdio.h>
#ifndef _DRVR_COMMON_H_INCLUDED
#include <drvr/common.h>
#endif
#ifndef _HW_NICINFO_H_INCLUDED
#include <hw/nicinfo.h>
#endif
#ifndef __IO_NET_H_INCLUDED
#include <sys/io-net.h>
#endif


int nic_parse_options(nic_config_t *cfg, char *options);
int nic_strtomac(const char *s, unsigned char *mac);
int nic_get_syspage_mac(char *mac);
int nic_slogf(int opcode, int severity, const char *fmt, ...);
void nic_dump_config(nic_config_t *cfg);
int nic_ether_mcast_valid(struct _io_net_msg_mcast *mcast);


_Uint32t nic_calc_crc_le(const _Uint8t *buf, int len);
_Uint32t nic_calc_crc_be(const _Uint8t *buf, int len);


int nic_ne2000(int iobase);



void	*mmap_typed_device_memory (void *addr, size_t len, int prot, int flags, _Uint64t physical,
									char *name, int oflag, int tflag);
_Uintptrt	mmap_typed_device_io (size_t len, _Uint64t io, char *name, int oflag, int tflag);

#endif
