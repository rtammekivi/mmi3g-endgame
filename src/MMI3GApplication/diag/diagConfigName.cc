/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-builtin */
/* asmtree-syms: strlen=0x0804cc08 */
#include "diagConfigFile.h"



int diagReadDigitSuffix(const char *name, const char *prefix, unsigned short base, unsigned short *value)
{
    int invalid = !name || !prefix;
    if (invalid)
        return 0;
    if (strncmp(name, prefix, strlen(prefix)))
        return 0;
    if (strlen(name) != strlen(prefix) + 1)
        return 0;
    char digit = name[strlen(prefix)];
    if (digit < '0' || digit > '9')
        return 0;
    *value = base + digit - '0';
    return 1;
}

