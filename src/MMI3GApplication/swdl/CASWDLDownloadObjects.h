#ifndef CASWDLDOWNLOADOBJECTS_H
#define CASWDLDOWNLOADOBJECTS_H

#pragma interface

#include "CACtrlSoftwareDownload.h"

class CASWDLDownloadObjects;

class CASWDLDownloadTimers : public CSwdlDownloadTimers {
public:
    CASWDLDownloadTimers();

private:
    int m_4[92];
};

class CSwdlDsiStubBase {
public:
    virtual void slot0();

private:
    int m_4[3];
};

class CASWDLDownloadStub : public CSwdlDsiStubBase, public CSwdlDownloadStub {
public:
    CASWDLDownloadStub(CASWDLDownloadObjects *owner, int instance);

private:
    int m_14[24];
};

class CASWDLDownloadClient {
public:
    CASWDLDownloadClient(int instance, CSwdlDownloadStub *stub, IASWDLDownloadStatus *download);

private:
    int m_0[32];
};

class CASWDLProcessingListener {
public:
    CASWDLProcessingListener(IASWDLDownloadProcessing *download);

private:
    int m_0[6];
};

class CASWDLUnlockListener {
public:
    CASWDLUnlockListener(IASWDLDownloadUnlock *download);

private:
    int m_0[6];
};

class CASWDLDownloadObjects {
public:
    CASWDLDownloadObjects(CSwdlDownloadTimers *timers);
    virtual ~CASWDLDownloadObjects();

private:
    static signed char s_instances __asm__("d_09a38440");

    CACtrlSoftwareDownload *m_download;
    CASWDLDownloadStub *m_stub;
    CASWDLDownloadClient *m_client;
    CASWDLProcessingListener *m_processingListener;
    CASWDLUnlockListener *m_unlockListener;
    CSwdlDownloadTimers *m_timers;
};

#endif
