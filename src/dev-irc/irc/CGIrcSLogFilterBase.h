#ifndef CGIRCSLOGFILTERBASE_H
#define CGIRCSLOGFILTERBASE_H

#pragma interface

#include "GIrcLogEntryFields.h"

class CGIrcSLogFilterBase {
public:
    CGIrcSLogFilterBase(int major, int minor, int minSeverity, int maxSeverity);
    virtual ~CGIrcSLogFilterBase();
    virtual int accepts(int major, int minor, int severity);
    virtual int handle(const int *event, int length) = 0;
    void readHeader(const int *event, CGIrcLogEntryHeader &header) __asm__("FUN_080619fc");

protected:
    int m_major;
    int m_minor;
    int m_minSeverity;
    int m_maxSeverity;
};

#endif
