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

int mstream_open(MStream *s, char *buf, int len, int mode, char *name, int namelen);
int mstream_checkVersion(MStream *s);

int reader_open(Rd *c, char *buf, int len, int mode, char *name, int namelen)
{
    int ret = 0;

    if ((c == 0) | (buf == 0))
        ret = 0x101;
    else if (len == 0)
        ret = 0x304;
    else if (mode != 0)
        ret = 0x304;
    else {
        ret = mstream_open(&c->s, buf, len, mode, name, namelen);
        if (ret == 0) {
            c->f244 = 1;
            ret = mstream_checkVersion(&c->s);
            if (ret == 0)
                c->f240 = ret;
        }
    }
    return ret;
}
