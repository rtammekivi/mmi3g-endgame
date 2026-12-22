#include "logfile.h"
#include "mc_log.h"

unsigned int log_find_end(logfile_t *log) __asm__("FUN_08049a60");

unsigned int log_find_end(logfile_t *log)
{
    unsigned int low = 0;
    unsigned int low_no = 0;
    unsigned int total = log->size / log->block_size;
    unsigned int high = log->size - log->block_size;
    unsigned int mid;
    unsigned int diff;
    unsigned int first;
    unsigned int last;

    do {
        mid = ((low + high) / 2) & ~0x1ff;
        diff = (mid - low) / log->block_size;
        first = log_get_block_no(log, low);
        last = log_get_block_no(log, mid);
        if (log->flags & 0x1000000)
            return -1;
        MC_DEBUG(2, 0x20000, "                             diff %d\n", diff);
        if (last - first == diff || last + total + log->block_size - first == diff) {
            diff = (high - mid) / log->block_size;
            first = last;
            low_no = last;
            last = log_get_block_no(log, high);
            if (log->flags & 0x1000000)
                return -1;
            MC_DEBUG(2, 0x20000, "                             diff %d\n", diff);
            if (last - first == diff || last + total + log->block_size - first == diff) {
                log->block_no = ++last;
                return low;
            }
            low = mid;
        } else {
            high = mid;
        }
    } while (log->block_size != high - low);
    MC_DEBUG(2, 0x20000, "                             diff %d\n", diff);
    log->block_no = low_no;
    if (low_no == 0 && log->block_size == high)
        return 0;
    if (log->block_no == 0 && high != 0)
        log->block_no = low_no;
    log->block_no++;
    return high;
}
