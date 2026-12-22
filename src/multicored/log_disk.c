#include <errno.h>
#include <string.h>
#include <sys/statvfs.h>
#include "logfile.h"
#include "mc_log.h"

unsigned long long log_disk_free(int fd)
{
    struct statvfs64 st;
    unsigned long long free_blocks;

    if (fstatvfs64(fd, &st) < 0) {
        mc_print(0, "unable to get filesystem information:%s\n", strerror(errno));
        return 0;
    }
    if (st.f_frsize >= 512)
        free_blocks = st.f_bfree * (st.f_frsize / 512);
    else
        free_blocks = st.f_bfree * st.f_frsize / 512;
    MC_DEBUG(2, 0x20000, "n_free %llu\n", free_blocks);
    if (free_blocks < 1000000)
        mc_print(0, "Warning, disk freespace %ldk\n", free_blocks);
    return free_blocks;
}
