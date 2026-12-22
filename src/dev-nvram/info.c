#include <stdio.h>
#include <string.h>
#include "dev-nvram.h"

static const char _QNX_info[256] = "NAME=dev-nvram\0"
                                   "DATE=2007/06/01_15-44-08_UTC\0"
                                   "HOST=OEKAN238\0"
                                   "USER=JFelleisen\0"
                                   "PLABEL=PL_qnx_dev-nvram_07225A\0"
                                   "QNX_VERSION=632\0"
                                   "QNX_LABEL=RL_qnx_os_632_PSP2b_06311A\0"
                                   "GCC_VERSION=3.4.4\0"
                                   "CPU=sh";

const char *get_info(const char *key)
{
    const char *p;
    size_t len;

    if (key == NULL)
        return NULL;
    len = strlen(key);
    for (p = _QNX_info; p < _QNX_info + sizeof(_QNX_info) && *p; p += strlen(p) + 1) {
        if (strncmp(p, key, len) == 0 && p[len] == '=')
            return p + len + 1;
    }
    return NULL;
}

char *version_string(char *buf, size_t size)
{
    const char *plabel = get_info("PLABEL");
    const char *date = get_info("DATE");
    const char *user = get_info("USER");
    const char *host = get_info("HOST");

    if (plabel != NULL)
        snprintf(buf, size, "%s, built %s", plabel, date ? date : "?");
    else
        snprintf(buf, size, "[DATE=%s USER=%s HOST=%s]", date ? date : "(null)", user ? user : "(null)",
                 host ? host : "(null)");
    return buf;
}
