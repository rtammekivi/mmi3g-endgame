#ifndef CSWDLJOB_H
#define CSWDLJOB_H

#pragma interface

#include "CASWDLClient.h"
#include "CSWThreadId.h"

class CSwdlJob {
public:
    virtual ~CSwdlJob();
    virtual void execute();
    virtual int isThreaded();

    int m_4[5];
    int m_error;
};

class CSwdlJobEvent {
public:
    char m_0[20];
    CSwdlJob *m_job;
};

class CSwdlProgressEvent {
public:
    char m_0[20];
    signed char m_percent;
};

class CHBEventClient {
public:
    CHBEventClient();
    virtual ~CHBEventClient();

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSwdlJobFinishedClient : public CHBEventClient {
public:
    CSwdlJobFinishedClient();
    virtual ~CSwdlJobFinishedClient();
    virtual void onJobFinished(const CSwdlJobEvent *event) = 0;
    void registerJobFinished() __asm__("FUN_086a9fd4");
    void unregisterJobFinished() __asm__("FUN_086afd44");
};

class CSwdlJobProgressClient : public CHBEventClient {
public:
    CSwdlJobProgressClient();
    virtual ~CSwdlJobProgressClient();
    virtual void onJobProgress(const CSwdlProgressEvent *event) = 0;
};

void registerJobProgress(CSwdlJobProgressClient *client) __asm__("FUN_086aa018");
void unregisterJobProgress(CSwdlJobProgressClient *client) __asm__("FUN_086aa234");

class CSwdlJobData {
public:
    CSwdlJobData(const CHBString &directory, const CHBString &file, const CHBString &target, const CHBString &options,
                 int flags, const CHBString &name);
    virtual ~CSwdlJobData();

private:
    int m_4[11];
};

#endif
