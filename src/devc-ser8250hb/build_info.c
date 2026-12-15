#include <stdio.h>
#include "ser8250hb.h"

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
