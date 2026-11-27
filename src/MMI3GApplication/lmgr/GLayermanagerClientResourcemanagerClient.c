/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop */
#include "GLayermanagerClient.h"

typedef unsigned long long uint64_t;

#define EOK 0
#define EINTR 4
#define ENOSYS 89
#define ETIMEDOUT 260
#define O_RDWR 2
#define O_REALIDS 0x2000
#define CLOCK_MONOTONIC 2
#define _NTO_TIMEOUT_SEND 0x10
#define _NTO_TIMEOUT_REPLY 0x40

int open(const char *path, int oflag, ...) __asm__("FUN_0804cc5c");
int close(int fd) __asm__("FUN_0804d12c");
int devctl(int fd, int dcmd, void *data, unsigned nbytes, int *info) __asm__("FUN_0804acdc");
int ClockTime(int id, const uint64_t *new_time, uint64_t *old) __asm__("FUN_0804aa74");
int TimerTimeout(int id, int flags, const void *notify, const uint64_t *ntime, uint64_t *otime)
    __asm__("FUN_0804d0bc");
int *__get_errno_ptr(void) __asm__("FUN_0804acc0") __attribute__((const));
#define errno (*__get_errno_ptr())

extern const char timeoutLastData[] __asm__("d_09548762");
extern const char timeoutData[] __asm__("s_09548750");
#define TIMEOUT_LAST (*(const uint64_t *)(timeoutLastData + 2))
#define TIMEOUT (*(const uint64_t *)(timeoutData + 28))

int openCtrl(const char *deviceName)
{
    int fileDescriptor = -1;

    if (deviceName != NULL)
    {
        int errCode = EOK;
        do
        {
            fileDescriptor = open(deviceName, O_RDWR | O_REALIDS);
            errCode = (fileDescriptor < 0) ? errno : EOK;
        } while (errCode == EINTR);
    }

    return fileDescriptor;
}

int closeCtrl(int fileDescriptor)
{
    int errCode = EOK;

    do
    {
        errCode = (close(fileDescriptor) < 0) ? errno : EOK;
    } while (errCode == EINTR);

    if (errCode == ENOSYS)
    {
        errCode = EOK;
    }

    if (errCode != EOK)
    {
        return FALSE;
    }

    return TRUE;
}

int sendReceiveCtrl(int fileDescriptor, int dcmd, void *devData, unsigned int nBytes)
{
    int errCode = EOK;
    uint64_t startTime, currentTime, timeout;

    ClockTime(CLOCK_MONOTONIC, NULL, &startTime);
    currentTime = startTime;

    do
    {
        if ((currentTime - startTime) <= TIMEOUT_LAST)
        {
            timeout = TIMEOUT - (currentTime - startTime);
            if (TimerTimeout(CLOCK_MONOTONIC, _NTO_TIMEOUT_SEND | _NTO_TIMEOUT_REPLY, NULL, &timeout, NULL) >= 0)
            {
                errCode = devctl(fileDescriptor, dcmd, devData, nBytes, NULL);
            }
        }
        else
        {
            errCode = ETIMEDOUT;
        }
        ClockTime(CLOCK_MONOTONIC, NULL, &currentTime);
    } while (errCode == EINTR);

    return (errCode == EOK);
}
