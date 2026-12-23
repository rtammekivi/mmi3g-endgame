/* cflags: -O2 -fno-delayed-branch -fomit-frame-pointer -fno-regmove */
#include <stdio.h>
#include <string.h>
#include "if-test.h"

static const char build_info[256] =
	"NAME=if-test\0"
	"DATE=2007/06/05_09-07-31_UTC\0"
	"HOST=OEKAN238\0"
	"USER=JFelleisen\0"
	"PLABEL=PL_qnx_if-test_07232A\0"
	"QNX_VERSION=632\0"
	"QNX_LABEL=RL_qnx_os_632_PSP2b_06311A\0"
	"GCC_VERSION=3.4.4\0"
	"CPU=sh";

const char *get_build_info(const char *name)
{
	const char *p;
	int len;

	if (!name)
		return NULL;
	len = strlen(name);
	for (p = build_info; p < build_info + sizeof(build_info) && *p; p += strlen(p) + 1) {
		if (strncmp(p, name, len) == 0 && p[len] == '=')
			return p + len + 1;
	}
	return NULL;
}

char *get_version(char *buffer, size_t size)
{
	const char *label = get_build_info("PLABEL");
	const char *date = get_build_info("DATE");
	const char *user = get_build_info("USER");
	const char *host = get_build_info("HOST");

	if (label != NULL)
		snprintf(buffer, size, "%s, built %s", label, date ? date : "?");
	else
		snprintf(buffer, size, "[DATE=%s USER=%s HOST=%s]", date ? date : "(null)", user ? user : "(null)", host ? host : "(null)");
	return buffer;
}
