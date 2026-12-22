#include <string.h>
#include "info.h"

static const char info[256] =
	"NAME=dev-mlb\0"
	"DATE=2008/04/18_05-37-06_UTC\0"
	"HOST=OEKAP66P\0"
	"USER=TLink\0"
	"PLABEL=PL_qnx_dev-mlb_08165A\0"
	"QNX_VERSION=632\0"
	"QNX_LABEL=RL_qnx_os_632_PSP3_08154A\0"
	"GCC_VERSION=3.4.4\0"
	"CPU=sh";

const char *infoGet(const char *key)
{
	const char *p;
	unsigned len;

	if (key != NULL) {
		len = strlen(key);
		for (p = info; p < info + sizeof(info) && *p != 0; p += strlen(p) + 1) {
			if (strncmp(p, key, len) == 0 && p[len] == '=')
				return p + len + 1;
		}
	}
	return "?";
}
