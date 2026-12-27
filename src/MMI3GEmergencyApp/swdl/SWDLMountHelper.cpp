#include <sys/mount.h>

#include "swdl/SWDLMountHelper.hpp"

Int32 getMountFlags(bool isReadOnly, bool isForced, bool isRemount, bool isUnmount)
{
    Int32 access = isReadOnly ? _MOUNT_READONLY : 0;
    Int32 flags = isForced ? access | _MOUNT_FORCE : access;
    return isRemount ? flags | _MOUNT_REMOUNT : isUnmount ? flags | _MOUNT_UNMOUNT : flags;
}
