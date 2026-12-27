#ifndef SWDLRETRY_HPP
#define SWDLRETRY_HPP

#include <stdio.h>
#include <sys/stat.h>
#include <sys/types.h>

#include "framework/core/base/HBTypes.h"

Int32 retryOpen(char const* pPath, Int32 flags, mode_t mode);
Int32 retryClose(Int32 handle);
Int32 retrySeek(Int32 handle, off_t offset, Int32 origin);
Int32 retryTell(Int32 handle);
Int32 retryRead(Int32 handle, void* pBuffer, UInt32 size);
Int32 retryWrite(Int32 handle, void const* pBuffer, UInt32 size);
Int32 retryReadAll(Int32 handle, void* pBuffer, UInt32 size);
Int32 retryWriteAll(Int32 handle, void const* pBuffer, UInt32 size);
Int32 retryAccess(char const* pPath, Int32 mode, Int32 retry);
Int32 retryStat(char const* pPath, struct stat* pStatus);
Int32 retryChmod(char const* pPath, mode_t mode);
Int32 retryMakeDirectory(char const* pPath, mode_t mode);
FILE* retryOpenFile(char const* pPath, char const* pMode);
Int32 retryCloseFile(FILE* pFile);
Int32 retrySeekFile(FILE* pFile, Int32 offset, Int32 origin);
Int32 retryTellFile(FILE* pFile);
Int32 retryFlushFile(FILE* pFile);
UInt32 retryReadFile(void* pBuffer, UInt32 size, UInt32 count, FILE* pFile);
UInt32 retryWriteFile(void const* pBuffer, UInt32 size, UInt32 count, FILE* pFile);
Int32 retryRemove(char const* pPath);
Int32 retryRename(char const* pFrom, char const* pTo);
Int32 retryMount(char const* pSource, char const* pMountPoint, Int32 flags, char const* pType, void const* pData,
    Int32 dataSize);
Int32 runCommand(char const* pCommand);

#endif
