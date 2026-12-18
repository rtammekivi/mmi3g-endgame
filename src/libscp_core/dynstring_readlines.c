#include "scp.h"

void *memset(void *s, int c, unsigned int n);
int dynstring_reset(void *ds);
int dynstring_append(void *ds, const char *format, ...);
int StarRec_IoLineGet(void *io, char *buf, int size);
int sDynString_ReadLines(void *io, void *ds) __asm__("FUN_0000dad4");

const char stringFormat[] __attribute__((aligned(4))) __attribute__((visibility("hidden"))) = "%s";

int sDynString_ReadLines(void *io, void *ds)
{
    int ret = 2;
    char buf[129];

    memset(buf, 0, 129);
    if (io == NULL) {
    } else if (ds == NULL) {
    } else {
        ret = 10;
        if (dynstring_reset(ds) == 0) {
            do {
                ret = StarRec_IoLineGet(io, buf, 129);
                if (ret != 0) {
                    if (ret != 6) {
                        break;
                    }
                }
                if (dynstring_append(ds, stringFormat, buf) != 0) {
                    ret = 10;
                }
            } while (ret == 6);
        }
    }
    return ret;
}
