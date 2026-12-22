/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
#include "IrcLogEntry.h"

extern "C" {
int open(const char *path, int flags, ...) __asm__("FUN_0804cc5c");
int close(int fd) __asm__("FUN_0804d12c");
int write(int fd, const void *data, unsigned size) __asm__("FUN_0804a72c");
int *__get_errno_ptr(void) __asm__("FUN_0804acc0");
}

#define errno (*__get_errno_ptr())

enum { EINTR = 4 };

unsigned ircTicks() __asm__("FUN_09029a2c");
extern const char ircDevice[] __asm__("d_0997c0e4");

void ircWriteEntry(IrcLogEntry *entry, int length, unsigned time, int flags)
{
    int fd = open(ircDevice, 1, 0);
    if (fd != -1) {
        if (entry) {
            int size = length + 12;
            entry->version = 8;
            entry->length = length + 10;
            entry->reserved = 0;
            if (time) {
                unsigned ticks = flags & 0xffffff;
                entry->time[0] = ticks;
                entry->time[1] = ticks >> 16;
            } else {
                unsigned ticks = ircTicks();
                entry->time[0] = ticks;
                entry->time[1] = ticks >> 16;
            }
            unsigned retries = 0;
            int error;
            int again;
            do {
                error = 0;
                if (write(fd, entry, size) < 0) {
                    retries++;
                    error = errno;
                }
                int last = error;
                again = last == EINTR && retries < 10;
            } while (again);
        }
        close(fd);
    }
}
