#include <time.h>
#include "CHBMediaDriveClockTime.h"

CHBMediaDriveClockTime::CHBMediaDriveClockTime(EXClockIDs clockId)
    : mClockId(clockId), mStartTime(0)
{
}

CHBMediaDriveClockTime::~CHBMediaDriveClockTime()
{
}

int CHBMediaDriveClockTime::getTime(unsigned int *timeMs) const
{
    int ret = -1;
    if (timeMs != 0) {
        struct timespec ts;
        *timeMs = 0;
        ret = clock_gettime(mClockId, &ts);
        if (ret == 0)
            *timeMs = ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
    }
    return ret;
}

unsigned int CHBMediaDriveClockTime::stopTimeMeasure()
{
    unsigned int diff = 0;
    unsigned int now = 0;
    if (mStartTime != 0) {
        if (getTime(&now) != -1)
            diff = now - mStartTime;
    }
    mStartTime = 0;
    return diff;
}
