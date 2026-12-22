#include <stdarg.h>
#include <stdlib.h>
#include "trace.h"
#include "strbuf.h"

void strbufPrintf(strbuf_t *sb, const char *fmt, ...)
{
    va_list ap;
    unsigned size;
    unsigned len;
    unsigned avail;
    unsigned n;

    if (sb != NULL) {
        va_start(ap, fmt);
        size = sb->size;
        len = sb->len;
        for (;;) {
            avail = size - len;
            n = vsnprintf(sb->data + len, avail, fmt, ap);
            if (n < avail)
                break;
            do {
                size = size != 0 ? size * 2 : 64;
                avail = size - len;
            } while (n >= avail);
            sb->size = size;
            sb->data = realloc(sb->data, size);
            if (sb->data == NULL)
                TRACE_ERROR("Unable to allocate string buffer");
        }
        sb->len = len + n;
        va_end(ap);
    }
}
