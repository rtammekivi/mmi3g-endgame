#include <stdio.h>
#include <string.h>
#include "CHBMediaDriveVerboseOutput.h"
#include "CHBMediaDriveSLogInfo.h"

extern char *__progname;

CHBMediaDriveVerboseOutput::CHBMediaDriveVerboseOutput()
    : mEnabled(0), mUseStdOut(1)
{
}

CHBMediaDriveVerboseOutput::~CHBMediaDriveVerboseOutput()
{
}

int CHBMediaDriveVerboseOutput::printFStdOut(const char *format, va_list args) const
{
    unsigned int time;
    if (mSystemTime.getTime(&time) == -1)
        time = 0;
    int ret = fprintf(stdout, "%s (at %dms):\n\t", __progname, time);
    if (ret > 0) {
        ret += vfprintf(stdout, format, args);
        ret += fprintf(stdout, "\n");
    }
    return ret;
}

int CHBMediaDriveVerboseOutput::printFSLog(const char *format, va_list args) const
{
    int ret = -1;
    unsigned int time;
    char *buffer = new char[255];
    if (buffer != 0) {
        if (mSystemTime.getTime(&time) == -1)
            time = 0;
        memset(buffer, 0, 255);
        vsnprintf(buffer, 254, format, args);
        const char *name = __progname;
        ret = CHBMediaDriveSLogInfo::printFWithoutPrefix(CHBMediaDriveSLogInfo::eInfo, "%010d: %s -> %s", time,
                                                         name, buffer);
        delete[] buffer;
    }
    return ret;
}

int CHBMediaDriveVerboseOutput::printF(const char *format, ...) const
{
    int ret;
    va_list args;
    va_start(args, format);
    if (mUseStdOut != 0)
        ret = printFStdOut(format, args);
    else
        ret = printFSLog(format, args);
    va_end(args);
    return ret;
}
