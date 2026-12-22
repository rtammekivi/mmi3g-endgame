#include <string.h>
#include "info.h"

static const char info[256] =
	"NAME=dev-inic-flasher\0"
	"DATE=2007/03/22_13-02-31_UTC\0"
	"HOST=OEKAP84H\0"
	"USER=TLink\0"
	"PLABEL=PL_qnx_dev-inic-flasher_07124A\0"
	"QNX_VERSION=630\0"
	"QNX_LABEL=RL_qnx_os_630SP2_PSP10_070701B\0"
	"GCC_VERSION=2.95.3\0"
	"CPU=sh";

const char *infoGet(const char *key)
{
	const char *p;
	const char *end;
	unsigned len;

	len = strlen(key);
	p = info;
	end = p + sizeof(info);
	for (; p < end && *p != 0; p += strlen(p) + 1) {
		if (strncmp(p, key, len) == 0 && p[len] == '=')
			return p + len + 1;
	}
	return "?";
}
