/* cflags: -gcc=2.95 -O1 -fno-delayed-branch */
#include "mme_client.h"

int mme_set_api_timeout(mme_hdl_t *hdl, unsigned ms)
{
    hdl->event.sigev_notify = 5;
    hdl->timeout = (uint64_t)ms * 1000000;
    hdl->remaining = 1;
    return 0;
}

int mme_get_api_timeout_remaining(mme_hdl_t *hdl, int *remaining)
{
    if (hdl->timeout == 0) {
        errno = 22;
        return -1;
    }
    *remaining = hdl->remaining;
    return 0;
}

void mme_timeout_arm(mme_hdl_t *hdl)
{
    if (hdl->timeout != 0)
        TimerTimeout(0, 80, &hdl->event, &hdl->timeout, 0);
}

void mme_timeout_check(mme_hdl_t *hdl)
{
    hdl->remaining = 1;
    if (errno == 401) {
        errno = 4;
        hdl->remaining = 0;
    }
}
