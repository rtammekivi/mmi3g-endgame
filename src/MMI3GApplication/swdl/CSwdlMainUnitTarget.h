#ifndef CSWDLMAINUNITTARGET_H
#define CSWDLMAINUNITTARGET_H

#include "CSwdlTargetBases.h"
#include "CSPSwdlDevCtrlClientJob.h"

#pragma interface

class CSwdlUpdateListener {
public:
    virtual void updated();
    int m_4[2];
};

class CSwdlUpdateStatus {
public:
    CSwdlUpdateStatus();
    ~CSwdlUpdateStatus();
    int m_0[12];
};

class CSwdlImageList {
public:
    CSwdlImageList();
    ~CSwdlImageList();
    int m_0[4];
};

class CSwdlMainUnitTarget : public CSwdlTargetBase, public CSPSwdlDevCtrlClientJob, public CSwdlUpdateListener {
public:
    CSwdlMainUnitTarget(const CHBString &name, const CHBString &client);
    virtual ~CSwdlMainUnitTarget();
    int readVersions(int force) __asm__("FUN_086d43e4");

    CSwdlUpdateStatus m_status;
    CSwdlWorker *m_worker;
    CHBString m_name;
    CSwdlImageList m_images;
};

#endif
