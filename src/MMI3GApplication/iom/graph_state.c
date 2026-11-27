/* asmtree-cflags: -gcc=2.95 -O1 -fno-delayed-branch */
#include "graph.h"

int iom_graph_times(int fd, long long *start, long long *end)
{
    struct {
        long long start;
        long long end;
    } reply;
    int rc;

    if ((rc = iom_devctl_data(fd, DCMD_IOM_TIMES, &reply, sizeof(reply))) == 0) {
        if (start != NULL)
            *start = reply.start;
        if (end != NULL)
            *end = reply.end;
    }
    return rc;
}

int iom_graph_state(int fd, int *state)
{
    return iom_devctl_data(fd, DCMD_IOM_STATE, state, sizeof(*state));
}

int iom_graph_set_flags(int fd, int set, int clear)
{
    struct {
        int set;
        int clear;
    } flags;
    int info;
    int err;

    if (!(set & clear)) {
        flags.set = set;
        flags.clear = clear;
        if ((err = devctl(fd, DCMD_IOM_SET_FLAGS, &flags, sizeof(flags), &info)) == 0)
            return info;
    } else {
        err = EINVAL;
    }
    errno = err;
    return -1;
}
