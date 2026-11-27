#include "pal.h"

int StarRec_PAL_vsnprintf(char *buf, unsigned int size, const char *fmt, va_list ap)
{
    int ret = -1;

    if (buf != NULL && fmt != NULL && size != 0) {
        ret = vsnprintf(buf, size, fmt, ap);
        if (ret > size)
            ret = -1;
    }
    return ret;
}
