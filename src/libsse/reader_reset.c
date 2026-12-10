#include "sse.h"

void mstream_init(MStream *s);

typedef struct {
    char pad0[48];
    MStream rd;
    char pad1[0xf0 - 48 - sizeof(MStream)];
    int ff0;
} Reader;

void reader_reset(Reader *r)
{
    if (r != 0) {
        mstream_init(&r->rd);
        r->ff0 = 0x30e;
    }
}
