/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

extern char s_08165538[], s_08165548[];

int ExportChannel_Connect(struct Chan *chan, unsigned int retries, int delay)
{
    int ret = 0;
    unsigned int count = 0;

    if (chan == 0) {
        ret = 1;
    } else if (delay < 0) {
        ret = 2;
    } else if (chan->mgr == 0 || chan->port == 0 || chan->connection != 0) {
        ret = 5;
    } else {
        if (chan->connect == 0) {
            if (ExportConfig_GetString(chan->mgr, chan->port->handle, s_08165538, &chan->connect) != 0) {
                ExportChannel_Send(chan, s_08165548);
                ret = 5;
            }
        }
        if (chan->connect != 0) {
            do {
                chan->connection = sss_open(chan->connect, 0);
                if (chan->connection == 0) {
                    StarRec_PAL_msleep(delay);
                    if (retries != 0)
                        count++;
                }
            } while (chan->connection == 0 && (count < retries || count == 0));
            if (chan->connection == 0 && count == retries)
                ret = 4;
        }
    }
    return ret;
}
