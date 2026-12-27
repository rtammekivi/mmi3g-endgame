#include <errno.h>
#include <stdio.h>
#include <sys/mount.h>
#include <sys/stat.h>
#include <unistd.h>

#include "framework/core/trace/CHBTraceScope.hpp"
#include "swdl/SwdlRetry.hpp"

extern CHBTraceScopeDef gRetryTraceScopeDef;

void sleepMs(UInt32 ms);

static inline bool isInterrupted(Int32 error)
{
    return error == EINTR || error == EAGAIN;
}

#define RETRY(type, call, condition, name)                                            \
    CHBTraceScope scope(gRetryTraceScopeDef);                                         \
    Int32 count = 0;                                                                  \
    Int32 error = 0;                                                                  \
    type result;                                                                      \
    do                                                                                \
    {                                                                                 \
        if (count > 0 && count % 10 == 0)                                             \
        {                                                                             \
            sleepMs(100);                                                             \
        }                                                                             \
        if (count > 0 && count % 10 == 0)                                             \
        {                                                                             \
            scope.sendFormattedMessage("retry %d for %s (%d)", count, name, error);   \
            printf("retry %d for %s (%d)\n", count, name, error);                     \
            errno = error;                                                            \
        }                                                                             \
        ++count;                                                                      \
        errno = 0;                                                                    \
        result = call;                                                                \
        error = errno;                                                                \
    } while (condition && isInterrupted(error) && count < 100);                       \
    if (count > 1 && count < 100)                                                     \
    {                                                                                 \
        scope.sendFormattedMessage("Handled EINTR or EAGAIN or ... %d", count);       \
    }                                                                                 \
    if (count > 99)                                                                   \
    {                                                                                 \
        scope.sendFormattedError("Gave up handling EINTR or EAGAIN or ... %d", count); \
    }                                                                                 \
    errno = error;                                                                    \
    return result

FILE* retryOpenFile(char const* pPath, char const* pMode)
{
    RETRY(FILE*, fopen(pPath, pMode), result == 0, "fopen");
}

Int32 retryCloseFile(FILE* pFile)
{
    RETRY(Int32, fclose(pFile), result == -1, "fclose");
}

Int32 retrySeekFile(FILE* pFile, Int32 offset, Int32 origin)
{
    RETRY(Int32, fseek(pFile, offset, origin), result != 0, "fseek");
}

Int32 retryTellFile(FILE* pFile)
{
    RETRY(Int32, ftell(pFile), result == -1, "ftell");
}

Int32 retryFlushFile(FILE* pFile)
{
    RETRY(Int32, fflush(pFile), result == -1, "fflush");
}

Int32 retryClose(Int32 handle)
{
    RETRY(Int32, close(handle), result == -1, "close");
}

Int32 retryMount(char const* pSource, char const* pMountPoint, Int32 flags, char const* pType, void const* pData,
    Int32 dataSize)
{
    RETRY(Int32, mount(pSource, pMountPoint, flags, pType, pData, dataSize), result == -1, "mount");
}

Int32 retryMakeDirectory(char const* pPath, mode_t mode)
{
    RETRY(Int32, mkdir(pPath, mode), result == -1, "mkdir");
}

Int32 retryChmod(char const* pPath, mode_t mode)
{
    RETRY(Int32, chmod(pPath, mode), result == -1, "chmod");
}

Int32 retryStat(char const* pPath, struct stat* pStatus)
{
    RETRY(Int32, stat(pPath, pStatus), result == -1, "stat");
}

Int32 retryTell(Int32 handle)
{
    RETRY(Int32, tell(handle), result == -1, "tell");
}

Int32 retryRemove(char const* pPath)
{
    RETRY(Int32, remove(pPath), result != 0, "remove");
}

Int32 retryRename(char const* pFrom, char const* pTo)
{
    RETRY(Int32, rename(pFrom, pTo), result != 0, "rename");
}
