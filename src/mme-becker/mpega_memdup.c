#include <stdlib.h>
#include <string.h>

char *mpega_memdup(const void *src, int len)
{
    char *p = malloc(len);

    if (p == NULL)
        return NULL;
    memcpy(p, src, len - 1);
    return p;
}
