#ifndef CSWDLGPSCLIENT_H
#define CSWDLGPSCLIENT_H

#pragma interface

#include "CSWFile.h"
#include "CSwdlJob.h"

class CSwdlGpsJob : public CSwdlJob {
public:
    CSwdlGpsJob(CSwdlJobData *data);
    virtual ~CSwdlGpsJob();

private:
    int m_28[49];
};

class CSwdlGpsClient : public CASWDLClient, public CSwdlJobFinishedClient, public CSwdlJobProgressClient {
public:
    CSwdlGpsClient(unsigned version);
    virtual ~CSwdlGpsClient();
    virtual void requestDownload() __asm__("FUN_086aaaa8");
    virtual void onStartApplication() __asm__("FUN_086aada8");
    virtual void onSystemFileOpened(unsigned char handle, int size) __asm__("FUN_086aa034");
    virtual void onBlockExReceived(const void *data, int size, int position) __asm__("FUN_086aa130");
    virtual void onFileClosed() __asm__("FUN_086aaa7c");
    virtual void onJobFinished(const CSwdlJobEvent *event) __asm__("FUN_086aa910");
    virtual void onJobProgress(const CSwdlProgressEvent *event) __asm__("FUN_086aa260");

private:
    CHBString binaryPath() __asm__("FUN_086a9ff0");
    void startJob() __asm__("FUN_086aa670");
    void triggerUpdate() __asm__("FUN_086aa700");
    void updateModuleInfo() __asm__("FUN_086aac78");

    int m_step;
    CSWFileWriter m_writer;
    int m_received;
    CSwdlGpsJob *m_job;
    CSwdlJobData *m_jobData;
    CSWThreadId m_thread;
    unsigned m_version;
    int m_jobPending;
    int m_reboot;
};

#endif
