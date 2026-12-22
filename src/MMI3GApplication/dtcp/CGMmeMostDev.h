#ifndef CGMMEMOSTDEV_H
#define CGMMEMOSTDEV_H

#pragma interface

#include "CGDSPSinkDTCPExchange.h"

class CGMmeMostSyncConfig : public CMostSubSystemConfig {
public:
    CGMmeMostSyncConfig(const CSpeechSourceMap &resources, int id, const CGMmeMostDevConfig *config);
    ~CGMmeMostSyncConfig();
    virtual void c0();

private:
    const CGMmeMostDevConfig *m_config;
};

class CGMmeMostDev : public CHBObject, public CHBMOSTDeviceStub, public CSpeechSubSystem {
public:
    CGMmeMostDev(const CGMmeMostDevConfig *config);
    virtual ~CGMmeMostDev();
    virtual void onMessage(const CSpeechSyncEvent &event);
    void resumeDevice() __asm__("FUN_08fe602c");

private:
    const CGMmeMostDevConfig *m_config;
    CDTCPSourceFblock *m_fblock;
    CGDSPSinkDTCPExchange *m_exchange;
};

#endif
