#ifndef GIRCSLOGFILTERS_H
#define GIRCSLOGFILTERS_H

#pragma interface

#include "CGIrcSLogFilterBase.h"
#include "GIrcLogEntries.h"
#include "irc.h"

class CGIrcSLogWatchDogFilter : public CGIrcSLogFilterBase {
public:
    CGIrcSLogWatchDogFilter(CGIrcLogBase *log, int major, int minor, int minSeverity, int maxSeverity);
    virtual int handle(const int *event, int length);

private:
    CGIrcLog<E08046e1c> *m_log;
};

class CGIrcSLogExceptionFilter : public CGIrcSLogFilterBase {
public:
    CGIrcSLogExceptionFilter(CGIrcLogBase *log, int major, int minor, int minSeverity, int maxSeverity);
    virtual int handle(const int *event, int length);

private:
    CGIrcLog<E08046eb0> *m_log;
};

class CGIrcSLogGenericFilter : public CGIrcSLogFilterBase {
public:
    CGIrcSLogGenericFilter(CGIrcLogBase *log, int major, int minor, int minSeverity, int maxSeverity);
    virtual int handle(const int *event, int length);

private:
    CGIrcLog<E0804801c> *m_log;
};

CGIrcSLogFilterBase *ircFindSlogFilter(int major, int minor, int severity) __asm__("FUN_08046f50");
int ircSetupSlogFilters(CGIrcConfig *config) __asm__("FUN_0804723c");

#endif
