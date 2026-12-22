#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "lvm.h"
#include "tool.h"

int pathmgr_unlink(const char *path);
int pathmgr_symlink(const char *target, const char *path);

int tool_test_symlink(const char *target, const char *path)
{
    int ret;

    pathmgr_unlink(path);
    printf("Creating symlink from %s to %s\n", target, path);
    ret = pathmgr_symlink(target, path);
    if (ret != 0)
        printf("failed, errno = %d, errstr = %s\n", errno, strerror(errno));
    return ret;
}

int tool_test_stat(const char *path)
{
    struct stat st;
    int retries = 4;

    do {
        if (stat(path, &st) == 0)
            goto ok;
        printf("Stat failed on %s (err %s), %d retries left\n", path, strerror(errno), retries);
        sleep(1);
    } while (retries--);
    return -1;
ok:
    return 0;
}

int tool_test_eject(const char *device, const char *path, const char *file, int cycles)
{
    struct stat st;
    int errors = 0;
    int cycle = 0;
    int ret;

    do {
        printf("wait for insert (cycle %d, errcnt %d)\n", cycle++, errors);
        while (stat(device, &st) == -1)
            sleep(1);
        ret = tool_test_symlink(device, path);
        if (ret == 0) {
            if (tool_test_stat(file) != 0) {
                printf("error!\n");
                errors++;
            } else {
                printf("ok!\n");
            }
        }
        if (cycle > cycles)
            break;
        system("ejectcd");
    } while (1);
    return errors;
}
