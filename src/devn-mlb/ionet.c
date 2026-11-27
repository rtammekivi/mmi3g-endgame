#include <stdio.h>
#include <string.h>
#include <sys/slog.h>
#include "trace.h"
#include "device.h"

extern const char _QNX_info_devn_mlb[256];


__asm__(".hidden getInfo");

const char *getInfo(const char *key)
{
	int len;
	const char *p, *end;

	len = strlen(key);
	p = _QNX_info_devn_mlb;
	end = p + sizeof(_QNX_info_devn_mlb);
	while (p < end && *p) {
		if (strncmp(p, key, len) == 0 && p[len] == '=')
			return p + len + 1;
		p += strlen(p) + 1;
	}
	return "?";
}

__asm__(".hidden mlb_deregister");

int mlb_deregister(DEVICE *dev)
{
	if (dev->ion->dereg(dev->reg_hdl) == 0)
		return 0;
	TRACE_LOG(_SLOG_ERROR, "devn-mlb: Can't unregister from io-net");
	return -1;
}
