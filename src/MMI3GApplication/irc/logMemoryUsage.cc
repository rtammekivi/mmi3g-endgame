/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: memcpy=0x08049910 */
#include "IrcLogEntry.h"

extern "C" void *memcpy(void *dst, const void *src, unsigned n);

enum { IRC_MEMORY_USAGE = 0x40a };

void logMemoryUsage(unsigned total, unsigned free, int time, int flags) __asm__("FUN_09027cfc");

void logMemoryUsage(unsigned total, unsigned free, int time, int flags)
{
    IrcLogEntry entry;
    entry.id = IRC_MEMORY_USAGE;
    unsigned short totalKilobytes = total >> 10;
    unsigned short freeKilobytes = free >> 10;
    memcpy(&entry.data[0], &totalKilobytes, 2);
    memcpy(&entry.data[2], &freeKilobytes, 2);
    ircWriteEntry(&entry, 4, time, flags);
}
