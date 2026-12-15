#include <stdio.h>
#include <string.h>

const char _QNX_info[256] =
    "NAME=pci-sh7785\0"
    "DATE=2007/07/13_14-34-49_UTC\0"
    "HOST=OEKAN22I\0"
    "USER=BAchauer\0"
    "PLABEL=PL_qnx_pci-sh7785_07285A\0"
    "QNX_VERSION=632\0"
    "QNX_LABEL=RL_qnx_os_632a_PSP3_07283A\0"
    "GCC_VERSION=3.4.4\0"
    "CPU=sh";

const char *hb_get_info(const char *key)
{
    size_t len;
    const char *p;
    const char *end;

    if (key == NULL)
        return NULL;
    len = strlen(key);
    p = _QNX_info;
    end = p + sizeof(_QNX_info);
    while (p < end && *p) {
        if (!strncmp(p, key, len) && p[len] == '=')
            return p + len + 1;
        p += strlen(p) + 1;
    }
    return NULL;
}

char *hb_version(char *buf, size_t size)
{
    const char *label = hb_get_info("PLABEL");
    const char *date = hb_get_info("DATE");
    const char *user = hb_get_info("USER");
    const char *host = hb_get_info("HOST");

    if (label != NULL)
        snprintf(buf, size, "%s, built %s", label, date != NULL ? date : "?");
    else
        snprintf(buf, size, "[DATE=%s USER=%s HOST=%s]", date != NULL ? date : "(null)",
                 user != NULL ? user : "(null)", host != NULL ? host : "(null)");
    return buf;
}
