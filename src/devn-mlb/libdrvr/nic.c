#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <stdarg.h>
#include <sys/slog.h>
#include <sys/slogcodes.h>
#include <hw/sysinfo.h>
#include <net/if_dl.h>
#include <drvr/nicsupport.h>

int nic_strtomac(const char *s, unsigned char *mac)
{
	int i;
	unsigned char v;

	for (i = 0; i < 6; i++) {
		while (isspace(*s))
			s++;
		if (s[0] == 0 || s[1] == 0 || !isxdigit(s[0]) || !isxdigit(s[1]))
			return 1;
		v = ((isalpha(s[0]) ? toupper(s[0]) - 55 : s[0] - '0') << 4) +
		    (isalpha(s[1]) ? toupper(s[1]) - 55 : s[1] - '0');
		mac[i] = v;
		s += 2;
	}
	return 0;
}

char *nic_drvr_opts[] = {
	"ioport", "irq", "smem", "smemsz", "dma", "vid", "did", "pci", "mac", "lan", "mtu", "duplex", "speed",
	"media", "nomulticast", "promiscuous", "connector", "deviceindex", "phy", "memrange", "iorange", "verbose",
	"iftype", "uptype", "mru", "priority", "unit", NULL
};

int nic_parse_options(nic_config_t *cfg, char *option)
{
	char *value;
	int opt;
	unsigned i;

	if (option == NULL)
		return EINVAL;
	if ((opt = getsubopt(&option, nic_drvr_opts, &value)) == -1)
		return EINVAL;
	if (value == NULL) {
		switch (opt) {
		case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10:
		case 11: case 12: case 13: case 16: case 17: case 18: case 19: case 20: case 22: case 23:
		case 24: case 25: case 26:
			nic_slogf(_SLOGC_NETWORK, _SLOG_ERROR, "Option %s requires an argument", option);
			return EINVAL;
		default:
			break;
		}
	}
	switch (opt) {
	case 0:
		cfg->io_window_base[cfg->num_io_windows] = strtoul(value, NULL, 0);
		cfg->num_io_windows++;
		break;
	case 1:
		cfg->irq[cfg->num_irqs] = strtoul(value, NULL, 0);
		cfg->num_irqs++;
		break;
	case 2:
		cfg->mem_window_base[cfg->num_mem_windows] = strtoul(value, NULL, 0);
		cfg->num_mem_windows++;
		break;
	case 3:
		for (i = 0; i < 8 && cfg->mem_window_size[i] != 0; i++)
			;
		cfg->mem_window_size[i] = strtoul(value, NULL, 0);
		break;
	case 4:
		cfg->dma_channel[cfg->num_dma_channels] = strtoul(value, NULL, 0);
		cfg->num_dma_channels++;
		break;
	case 5:
		cfg->vendor_id = strtoul(value, NULL, 0);
		break;
	case 6:
		cfg->device_id = strtoul(value, NULL, 0);
		break;
	case 7:
		cfg->device_index = strtoul(value, NULL, 0);
		break;
	case 8:
		if (nic_strtomac(value, cfg->current_address)) {
			nic_slogf(_SLOGC_NETWORK, _SLOG_ERROR, "%s is an invalid mac address", value);
			return EINVAL;
		}
		break;
	case 9:
	case 26:
		cfg->lan = strtol(value, NULL, 0);
		break;
	case 10:
		cfg->mtu = strtoul(value, NULL, 0);
		break;
	case 11:
		cfg->duplex = strtoul(value, NULL, 0);
		break;
	case 12:
		cfg->media_rate = strtoul(value, NULL, 0) * 1000;
		break;
	case 13:
		cfg->media = strtoul(value, NULL, 0);
		break;
	case 14:
		cfg->flags &= ~NIC_FLAG_MULTICAST;
		break;
	case 15:
		cfg->flags |= NIC_FLAG_PROMISCUOUS;
		break;
	case 16:
		cfg->connector = strtoul(value, NULL, 0);
		break;
	case 17:
		cfg->device_index = strtoul(value, NULL, 0);
		break;
	case 18:
		cfg->phy_addr = strtoul(value, NULL, 0);
		break;
	case 19:
		cfg->mem_window_base[cfg->num_mem_windows] = strtoul(value, &value, 0);
		if (value != NULL && *value == ':')
			cfg->mem_window_size[cfg->num_mem_windows] = strtoul(value + 1, NULL, 0);
		cfg->num_mem_windows++;
		break;
	case 20:
		cfg->io_window_base[cfg->num_io_windows] = strtoul(value, &value, 0);
		if (value != NULL && *value == ':')
			cfg->io_window_size[cfg->num_io_windows] = strtoul(value + 1, NULL, 0);
		cfg->num_io_windows++;
		break;
	case 21:
		if (value != NULL)
			cfg->verbose = strtoul(value, NULL, 0);
		else
			cfg->verbose++;
		break;
	case 24:
		cfg->mru = strtoul(value, NULL, 0);
		break;
	case 25:
		cfg->priority = strtol(value, NULL, 0);
		break;
	case 23:
		strncpy(cfg->uptype, value, 15);
		break;
	case 22:
		cfg->iftype = strtol(value, NULL, 0);
		break;
	default:
		return EINVAL;
	}
	return EOK;
}

int nic_slogf(int opcode, int severity, const char *fmt, ...)
{
	va_list ap;
	char *buf, *p;
	unsigned len;
	int ret;

	if ((p = buf = malloc(1016)) == NULL) {
		errno = ENOMEM;
		return -1;
	}
	va_start(ap, fmt);
	len = vsnprintf(buf, 1016, fmt, ap);
	va_end(ap);
	if (len == -1) {
		free(buf);
		return -1;
	}
	if (len < 1016)
		len++;
	else {
		len = 1016;
		p[len - 1] = 0;
	}
	ret = slogb(opcode, severity | _SLOG_TEXTBIT, buf, len);
	free(buf);
	if (ret == -1) {
		va_start(ap, fmt);
		vfprintf(stderr, fmt, ap);
		va_end(ap);
		fprintf(stderr, "\n");
	}
	return ret;
}

int nic_get_syspage_mac(char *mac)
{
	unsigned item, tag;
	hwi_tag *t;

	item = hwi_find_item(HWI_NULL_OFF, HWI_ITEM_DEVCLASS_NETWORK, NULL);
	if (item == HWI_NULL_OFF)
		return -1;
	tag = hwi_find_tag(item, 0, HWI_TAG_NAME_nicaddr);
	if (tag == HWI_NULL_OFF)
		return -1;
	t = hwi_off2tag(tag);
	memcpy(mac, t->nicaddr.addr, 6);
	return 0;
}

void nic_dump_config(nic_config_t *cfg)
{
	int i;

	nic_slogf(_SLOGC_NETWORK, _SLOG_INFO, "%s", cfg->device_description);
	nic_slogf(_SLOGC_NETWORK, _SLOG_INFO, "Vendor .............. 0x%lx", cfg->vendor_id);
	nic_slogf(_SLOGC_NETWORK, _SLOG_INFO, "Device .............. 0x%lx", cfg->device_id);
	nic_slogf(_SLOGC_NETWORK, _SLOG_INFO, "Revision ............ 0x%lx", cfg->device_revision);
	for (i = 0; i < cfg->num_io_windows; i++)
		nic_slogf(_SLOGC_NETWORK, _SLOG_INFO, "I/O port base ....... 0x%llx", cfg->io_window_base[i]);
	for (i = 0; i < cfg->num_mem_windows; i++)
		nic_slogf(_SLOGC_NETWORK, _SLOG_INFO, "Memory base ......... 0x%llx", cfg->mem_window_base[i]);
	for (i = 0; i < cfg->num_irqs; i++)
		nic_slogf(_SLOGC_NETWORK, _SLOG_INFO, "Interrupt ........... 0x%lx", cfg->irq[i]);
	for (i = 0; i < cfg->num_dma_channels; i++)
		nic_slogf(_SLOGC_NETWORK, _SLOG_INFO, "DMA ................. 0x%lx", cfg->dma_channel[i]);
	nic_slogf(_SLOGC_NETWORK, _SLOG_INFO, "MAC address ......... %02x%02x%02x %02x%02x%02x",
	    cfg->current_address[0], cfg->current_address[1], cfg->current_address[2],
	    cfg->current_address[3], cfg->current_address[4], cfg->current_address[5]);
}

int nic_ether_mcast_valid(struct _io_net_msg_mcast *mcast)
{
	if ((mcast->mc_min.pad[0] & 0xffff) != 0x1214 ||
	    mcast->mc_min.addr_dl.sdl_type != 6 || mcast->mc_max.addr_dl.sdl_type != 6 ||
	    mcast->mc_min.addr_dl.sdl_nlen != 0 || mcast->mc_max.addr_dl.sdl_nlen != 0 ||
	    mcast->mc_min.addr_dl.sdl_alen != 6 || mcast->mc_max.addr_dl.sdl_alen != 6)
		return -1;
	if ((mcast->mc_min.addr_dl.sdl_data[0] & 1) == 0 || (mcast->mc_max.addr_dl.sdl_data[0] & 1) == 0)
		return -1;
	return 0;
}

