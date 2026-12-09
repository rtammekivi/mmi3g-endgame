#include "sse.h"

typedef struct {
    char pad[48];
    MStream s;
    char pad2[184 - sizeof(MStream)];
    int f232;
    int f236;
    int f240;
    int f244;
} Rd;

int mstream_tell(MStream *s);

int reader_tell(Rd *c)
{
    int ret = -1;

    if (c != 0 && c->f240 == 0)
        ret = mstream_tell(&c->s);
    return ret;
}
