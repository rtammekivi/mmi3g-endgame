#include "mmeint.h"

struct ievent {
    const char *name;
    unsigned short version;
    unsigned short type;
    unsigned char priority;
    int (*raise)(void *hdl, void *ev, int *result);
    void *reserved;
};

int prune(void *hdl);

int ievents_syncedinterval_limitdbsize(void *hdl, void *ev, int *result)
{
    *result = 0;
    if (prune(hdl) == -1)
        *result = 1;
    return 0;
}

const struct ievent mme_ievents_syncedinterval_limitdbsize = {"syncedinterval", 0x100, 4, 0x32, ievents_syncedinterval_limitdbsize, NULL};
