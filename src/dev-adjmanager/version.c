#include <stdio.h>
#include <string.h>
#include "version.h"

extern const char versionInfo[] __asm__("d_0804a0cc");
extern const char versionInfoEnd[] __asm__("d_0804a1cc");

const char *versionGet(const char *key)
{
    const char *p;
    size_t len;

    if (key == NULL)
        return NULL;
    len = strlen(key);
    p = versionInfo;
    while (p < versionInfoEnd && *p != 0) {
        if (strncmp(p, key, len) == 0 && p[len] == '=')
            return p + len + 1;
        p += strlen(p) + 1;
    }
    return NULL;
}

char *versionString(char *buf, size_t size)
{
    const char *label = versionGet("PLABEL");
    const char *date = versionGet("DATE");
    const char *user = versionGet("USER");
    const char *host = versionGet("HOST");

    if (label != NULL)
        snprintf(buf, size, "%s, built %s", label, date != NULL ? date : "?");
    else
        snprintf(buf, size, "[DATE=%s USER=%s HOST=%s]", date != NULL ? date : "(null)",
                 user != NULL ? user : "(null)", host != NULL ? host : "(null)");
    return buf;
}
