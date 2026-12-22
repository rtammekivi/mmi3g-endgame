/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _Znaj=0x0807e760 */
#include "diagConfigFile.h"



int diagReadLongs(unsigned **values, unsigned short *count, FILE *file)
{
    if (!file)
        return 0;
    fread(count, 2, 1, file);
    if (!*count)
        return 0;
    *values = new unsigned[*count];
    return *values ? fread(*values, sizeof(unsigned), *count, file) : 0;
}

int diagReadShorts(unsigned short **values, unsigned short *count, FILE *file)
{
    if (!file)
        return 0;
    fread(count, 2, 1, file);
    if (!*count)
        return 0;
    *values = new unsigned short[*count];
    return *values ? fread(*values, sizeof(unsigned short), *count, file) : 0;
}

int diagReadString(char **text, FILE *file)
{
    unsigned short length;
    if (!file)
        return 0;
    fread(&length, 2, 1, file);
    if (!length)
        return 0;
    *text = new char[length + 1];
    if (!*text)
        return 0;
    (*text)[length] = 0;
    return fread(*text, 1, length, file);
}
