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
    return tool_copy(from, to, f2, f3, f4);
}

int tool_copy_file(const char *from, const char *to, int f2, int f3, int f4)
{
    if (lvm_has_parent_ref(from) || lvm_has_parent_ref(to))
        return -10;
    return tool_copy(from, to, f2, f3, f4);
}
