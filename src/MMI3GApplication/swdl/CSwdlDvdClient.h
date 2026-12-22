#ifndef CSWDLDVDCLIENT_H
#define CSWDLDVDCLIENT_H

#pragma interface

#include "CSWFile.h"
#include "CSwdlJob.h"

class CSwdlDvdJob : public CSwdlJob {
public:
    CSwdlDvdJob(CSwdlJobData *data);
    virtual ~CSwdlDvdJob();

private:
    int m_28[74];
};

class CSwdlDvdClient : public CASWDLClient, public CSwdlJobFinishedClient, public CSwdlJobProgressClient {
public:
    CSwdlDvdClient();
    virtual ~CSwdlDvdClient();
    virtual void requestDownload() __asm__("FUN_086b0870");
    virtual void onStartApplication() __asm__("FUN_086b0aa4");
    virtual void onSystemFileOpened(unsigned char handle, int size) __asm__("FUN_086afd60");
    virtual void onBlockExReceived(const void *data, int size, int position) __asm__("FUN_086afe20");
    virtual void onFileClosed() __asm__("FUN_086b0840");
    virtual void onJobFinished(const CSwdlJobEvent *event) __asm__("FUN_086b070c");
    virtual void onJobProgress(const CSwdlProgressEvent *event) __asm__("FUN_086aff20");
    void setVersion(unsigned swVersion, unsigned hwIndex) __asm__("FUN_086b0a74");

private:
    CSWString directory() __asm__("FUN_086afd1c");
    static CSWString binaryPath() __asm__("FUN_086afdf8");
    bool binaryExists() __asm__("FUN_086aff38");
    void startJob(CSwdlDvdJob *job) __asm__("FUN_086b0424");
    void triggerUpdate() __asm__("FUN_086b04c8");
    void updateModuleInfo() __asm__("FUN_086b0984");

    int m_step;
    CSWFileWriter m_writer;
    CSwdlDvdJob *m_job;
    CSwdlJobData *m_jobData;
    CSWThreadId m_thread;
    unsigned m_swVersion;
    unsigned m_hwIndex;
};

#endif
