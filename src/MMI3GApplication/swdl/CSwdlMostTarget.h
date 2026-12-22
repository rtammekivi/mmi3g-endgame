#ifndef CSWDLMOSTTARGET_H
#define CSWDLMOSTTARGET_H

#include "CSwdlTargetBases.h"
#include "CSwdlMostClients.h"

#pragma interface

class CSwdlMostTarget : public CSwdlTargetBase, public CSwdlMostControl, public CSwdlMostClient {
public:
    CSwdlMostTarget(const CHBString &name, int device);
    virtual ~CSwdlMostTarget();
    virtual void activate();

    void readVersions() __asm__("FUN_086d71a0");

    int m_job;
    CSwdlDeviceVersion m_version;
    int m_1dc;
    int m_1e0;
    int m_device;
    int m_1e8;
    int m_1ec;
    int m_1f0;
    int m_1f4;
    int m_1f8;
    int m_1fc;
    int m_200;
};

#endif
