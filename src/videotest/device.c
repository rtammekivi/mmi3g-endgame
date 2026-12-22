#include <devctl.h>
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <sys/neutrino.h>
#include <sys/states.h>
#include <time.h>
#include <unistd.h>

#include "videotest.h"

uint64_t getTimeout(int64_t milliseconds)
{
    uint64_t timeout = -1;

    if (milliseconds < 0)
        milliseconds = -1;
    if (milliseconds != -1) {
        ClockTime(CLOCK_MONOTONIC, NULL, &timeout);
        timeout += milliseconds * 1000000;
    }
    return timeout;
}

int openDevice(const char *name)
{
    int error;

    if (name == NULL)
        return 0;
    do {
        error = EOK;
        deviceFd = open(name, O_RDWR | O_CLOEXEC);
        if (deviceFd < 0)
            error = errno;
    } while (error == EINTR);
    if (error != EOK) {
        perror("open failed");
        return 0;
    }
    return 1;
}

int closeDevice(void)
{
    int error;

    do {
        error = EOK;
        if (close(deviceFd) < 0)
            error = errno;
    } while (error == EINTR);
    if (error == ENOSYS)
        error = EOK;
    if (error != EOK) {
        perror("close failed");
        return 0;
    }
    deviceFd = -1;
    return 1;
}

int devctlVideoCtrl(int command, void *data, int size)
{
    int ret = 0;
    uint64_t timeout = getTimeout(devctlTimeout);

    do {
        if (TimerTimeout(CLOCK_MONOTONIC, _NTO_TIMEOUT_SEND | _NTO_TIMEOUT_REPLY | TIMER_ABSTIME, NULL, &timeout,
                         NULL) >= 0)
            ret = devctl(deviceFd, command, data, size, NULL);
    } while (ret == EINTR);
    if (ret == ETIMEDOUT) {
        printf("devctl timeout");
        return 0;
    }
    if (ret != EOK) {
        perror("devctl failed");
        return 0;
    }
    return 1;
}
