#include "mmeint.h"

struct ievent {
    const char *name;
    short pad4;
    unsigned short type;
    unsigned char priority;
    int (*raise)(void *hdl, unsigned *event, int *result);
};

extern struct ievent *ieventstable[];

int ievent_raise(void *hdl, unsigned *event, int *action)
{
    short idx[10];
    short prio[10];
    int result;
    int ret;
    int i;
    int j;
    int n;
    int best;
    short bp;
    struct ievent *e;

    ret = 0;
    *action = 0;
    for (i = 0; i < 10; i++) {
        idx[i] = -1;
        prio[i] = -1;
    }
    n = 0;
    for (i = 0; ieventstable[i]; i++) {
        e = ieventstable[i];
        if (e->type == *event) {
            idx[n] = i;
            prio[n] = e->priority;
            n++;
        }
    }
    if (n) {
        for (i = 0; i < n; i++) {
            best = -1;
            bp = -1;
            for (j = 0; j < n; j++) {
                if (idx[j] != -1 && (prio[j] > bp || best == -1)) {
                    bp = prio[j];
                    best = j;
                }
            }
            if (ieventstable[idx[best]]->raise(hdl, event, &result) == -1) {
                MME_LOG(2, "ievent_raise", 103, 0, "ievent %s returned error.", ieventstable[idx[best]]->name);
                idx[best] = 0;
            } else {
                idx[best] = -1;
                if (result == 2)
                    ret = result;
                else if (result == 1 && ret == 0)
                    ret = result;
            }
        }
        *action = ret;
    }
    return 1;
}
