#ifndef SWDLRETRY_HPP
#define SWDLRETRY_HPP

#include <sys/stat.h>
#include <sys/types.h>

#include "framework/core/base/HBTypes.h"

Int32 retryOpen(char const* pPath, Int32 flags, mode_t mode);
Int32 retryClose(Int32 handle);
Int32 retrySeek(Int32 handle, off_t offset, Int32 origin);
Int32 retryTell(Int32 handle);
Int32 retryRead(Int32 handle, void* pBuffer, UInt32 size);
Int32 retryWrite(Int32 handle, void const* pBuffer, UInt32 size);
Int32 retryAccess(char const* pPath, Int32 mode, Int32 retry);
Int32 retryChmod(char const* pPath, mode_t mode);
Int32 runCommand(char const* pCommand);

#endif
