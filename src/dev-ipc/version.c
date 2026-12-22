#include <string.h>

extern const char versionInfo[] __asm__("d_0804f500");
extern const char versionInfoEnd[] __asm__("d_0804f600");

const char *versionGet(const char *key) __asm__("FUN_08044020");
const char *versionGet(const char *key)
{
    const char *p;
    size_t len;

    if (key != NULL) {
        len = strlen(key);
        p = versionInfo;
        while (p < versionInfoEnd && *p != 0) {
            if (strncmp(p, key, len) == 0 && p[len] == '=')
                return p + len + 1;
            p += strlen(p) + 1;
        }
    }
    return "?";
}
