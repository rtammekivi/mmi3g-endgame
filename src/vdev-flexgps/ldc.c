#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include "flexgps.h"

extern char *FlexGPS_ConfigFile __asm__("d_0808e634");
int FlexGPS_SetConfigBuffer(char *buf, long size) __asm__("FUN_08048980");

int ldc(const char *name)
{
    FILE *f;
    int ret;
    int n;
    long size;
    char *buf = NULL;

    DbgLvlOut(DbgFd, DbgLvlInfo + 1, "ldc: attempting to open %s\n", name);
    f = fopen(FlexGPS_ConfigFile, "rb");
    if (f == NULL) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "ldc: could not open %sn\n", name);
        ret = -1;
    } else {
        ret = fseek(f, 0, SEEK_END);
        if (ret != 0) {
            DbgLvlOut(DbgFd, DbgLvlInfo + 3, "ldc: could not seek to end of %s\n", name);
        } else {
            size = ftell(f);
            if (size == -1) {
                DbgLvlOut(DbgFd, DbgLvlInfo + 3, "ldc: could not get file size.\n", name);
                ret = -1;
            } else {
                DbgLvlOut(DbgFd, DbgLvlInfo + 1, "ldc: will load %d bytes from file %s.\n", size, name);
            }
            fseek(f, 0, SEEK_SET);
            if (ret == 0) {
                buf = calloc(size + 1, 1);
                if (buf == NULL) {
                    DbgLvlOut(DbgFd, DbgLvlInfo + 3, "ldc: could not allocate %d byte for config buffer.\n", size);
                    ret = -1;
                } else {
                    n = fread(buf, 1, size, f);
                    if (n != size) {
                        DbgLvlOut(DbgFd, DbgLvlInfo + 3,
                                  "ldc: could not read dynamic configuration from %s, errno %d, ret %d\n", name,
                                  errno, n);
                        ret = -1;
                    } else {
                        ret = FlexGPS_SetConfigBuffer(buf, size);
                    }
                    if (ret != 0) {
                        if (buf != NULL)
                            free(buf);
                    }
                }
            }
        }
        if (f != NULL)
            fclose(f);
    }
    DbgLvlOut(DbgFd, DbgLvlInfo + 1, "ldc: completed dynamic configuration with status %d\n", ret);
    return ret;
}
