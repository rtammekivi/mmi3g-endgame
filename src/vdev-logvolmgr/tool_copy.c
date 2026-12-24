#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include "lvm.h"
#include "lvm_util.h"
#include "tool.h"

int tool_copy_file_silent(const char *from, const char *to, int f2, int f3, int f4)
{
    if (lvm_has_parent_ref(from) || lvm_has_parent_ref(to))
        return -10;
    return tool_do_qkcp(from, to, f2, f3, f4);
}

int tool_copy_file(const char *from, const char *to, int f2, int f3, int f4)
{
    if (lvm_has_parent_ref(from) || lvm_has_parent_ref(to))
        return -10;
    return tool_do_qkcp(from, to, f2, f3, f4);
}

int tool_forced_delete_directory(const char *path)
{
    char cmd[0x100];
    int len;
    int ret = -1;

    memset(cmd, 0, 0xff);
    LVM_TRACE(LVM_LOG_ERROR, 193, "Deleting %s\n", path);
    len = snprintf(cmd, 0xfe, "rm -rf %s", path);
    LVM_TRACE(LVM_LOG_ERROR, 197, "Executing [%s]\n", cmd);
    if (len == strlen(cmd)) {
        system(cmd);
        ret = 0;
    } else {
        LVM_TRACE(LVM_LOG_ERROR, 206, "Overflow in system call string\n");
    }
    if (ret == 0)
        return ret;
    LVM_TRACE(LVM_LOG_ERROR, 211, "failed, errno = %d, errstr = %s\n", errno, strerror(errno));
    return -1;
}
