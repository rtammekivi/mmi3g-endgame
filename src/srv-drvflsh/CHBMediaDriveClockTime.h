#ifndef CHBMEDIADRIVECLOCKTIME_H
#define CHBMEDIADRIVECLOCKTIME_H

class CHBMediaDriveClockTime
{
public:
    enum EXClockIDs {
        eClockRealtime = 0,
        eClockSoftTime = 1,
        eClockMonotonic = 2
    };

    CHBMediaDriveClockTime(EXClockIDs clockId);
    virtual ~CHBMediaDriveClockTime();

    int getTime(unsigned int *timeMs) const;
    unsigned int stopTimeMeasure();

protected:
    EXClockIDs mClockId;
    unsigned int mStartTime;
};

#endif
