#include "scp.h"

int SSSMonitor_Write(void *a, void *b, void *c, int d, int e, int f, int g);

int sSSSMonitor_GCFText(void *a, const char *text) __asm__("FUN_000191dc");

int sSSSMonitor_GCFText(void *a, const char *text)
{
    int ret = 0;

    if (a == NULL) {
        ret = 12;
    } else if (SSSMonitor_Write("GCF ", (void *)StarRec_PAL_strlen(text), NULL, 0, 0, 0, (int)text) != 0) {
        ret = 12;
    }
    return ret;
}
