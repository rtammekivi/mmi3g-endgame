#include <stdlib.h>
#include <unistd.h>
#include "lvm.h"
#include "md5.h"
#include "tool.h"

#define MD5_CHUNK 0x10000

int tool_calc_md5(int fd, off64_t offset, unsigned char *digest, off64_t size)
{
    md5_state_t ctx;
    int ret = 0;
    int count;
    unsigned char *buf = malloc(MD5_CHUNK);
    int left = size;

    md5_init(&ctx);
    if (buf != NULL) {
        if (lseek64(fd, offset, SEEK_SET) != -1) {
            count = -1;
            while (count != 0 && (left != 0 && ret == 0)) {
                count = tool_assisted_read(fd, min(left, MD5_CHUNK), buf);
                LVM_TRACE(LVM_LOG_ERROR, 60, "data read: %d\n", count);
                if (count > -1) {
                    left -= count;
                    md5_append(&ctx, buf, count);
                    if (left < 0)
                        left = 0;
                } else {
                    ret = -18;
                    LVM_TRACE(LVM_LOG_ERROR, 74, "Read error abort\n");
                }
            }
            if (left == 0)
                count = 0;
            if (count == 0 && ret == 0)
                md5_finish(&ctx, digest);
        } else {
            LVM_TRACE(LVM_LOG_ERROR, 92, "Seek error abort\n");
            ret = -18;
        }
        free(buf);
    }
    return ret;
}
