#include <stdio.h>
#include <string.h>
#include "ser8250hb.h"

const char _QNX_info[256] =
	"NAME=devc-ser8250hb\0"
	"DATE=2008/11/03_09-14-05_UTC\0"
	"HOST=OEKAN238\0"
	"USER=JFelleisen\0"
	"PLABEL=PL_qnx_devc-ser8250hb_FMod07411A_08451A\0"
	"QNX_VERSION=632\0"
	"QNX_LABEL=RL_qnx_os_632_PSP3_08443A\0"
	"GCC_VERSION=3.4.4\0"
	"CPU=sh";

const char *qnx_info_get(const char *key)
{
	const char *p;
	unsigned len;

	if (key == NULL)
		return NULL;
	len = strlen(key);
	for (p = _QNX_info; p < _QNX_info + sizeof(_QNX_info) && *p; p += strlen(p) + 1)
		if (strncmp(p, key, len) == 0 && p[len] == '=')
			return p + len + 1;
	return NULL;
}

char *build_info(char *buf, size_t size)
{
	const char *plabel = qnx_info_get("PLABEL");
	const char *date = qnx_info_get("DATE");
	const char *user = qnx_info_get("USER");
	const char *host = qnx_info_get("HOST");

	if (plabel != NULL)
		snprintf(buf, size, "%s, built %s", plabel, date ? date : "?");
	else
		snprintf(buf, size, "[DATE=%s USER=%s HOST=%s]", date ? date : "(null)", user ? user : "(null)",
			host ? host : "(null)");
	return buf;
}

int info_none(void)
{
	return 0;
}
