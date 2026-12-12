#include <stdlib.h>
#include "flexgps.h"
#include "flexgps_resmgr.h"

void flexgps_ocb_free(void *ocb)
{
    DbgLvlOut(DbgFd, DbgLvlInfo, "%s: flexgps_ocb_free received\n", __progname);
    free(ocb);
}
