#ifndef CHBMEDIADRIVEVERBOSEOUTPUT_H
#define CHBMEDIADRIVEVERBOSEOUTPUT_H

#include <stdarg.h>
#include "CHBMediaDriveSystemTime.h"

class CHBMediaDriveVerboseOutput
{
public:
    static CHBMediaDriveVerboseOutput &getInstance()
    {
        static CHBMediaDriveVerboseOutput singleInstance;
        return singleInstance;
    }

    ~CHBMediaDriveVerboseOutput();

    int printF(const char *format, ...) const;
    int printFStdOut(const char *format, va_list args) const;
    int printFSLog(const char *format, va_list args) const;

    bool isEnabled() const { return mEnabled; }
    void setEnabled(bool enabled) { mEnabled = enabled; }
    void setUseSLog(bool useSLog) { mUseStdOut = !useSLog; }

private:
    CHBMediaDriveVerboseOutput();

    CHBMediaDriveSystemTime mSystemTime;
    int mEnabled;
    int mUseStdOut;
};

#endif
