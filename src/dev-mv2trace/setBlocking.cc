/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

extern "C" int fcntl(int fd, int cmd, ...);
int setBlocking(int fd, int block) __asm__("FUN_0804cb30");

int setBlocking(int fd, int block)
{
    if (block)
        return fcntl(fd, 4, fcntl(fd, 3, 0) & ~0x80);
    else
        return fcntl(fd, 4, fcntl(fd, 3, 0) | 0x80);
}
