#ifndef CGMASTERACTIONHANDLER_H
#define CGMASTERACTIONHANDLER_H

#pragma interface
#include "CHBTrace.h"
#include "CAMFMTunerFblock.h"
#include "CGAMFMTunerDevice.h"

struct SWavebandInfo {
    int m_startFrequency;
    int m_4;
    int m_available;
    int m_12;
};

class CGMasterStub {
public:
    virtual ~CGMasterStub();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void responseDeviceState(const int &state);

    char m_4[388];
    SWavebandInfo m_wavebands[5];
};

class CGMasterActionHandler {
public:
    virtual ~CGMasterActionHandler();
    virtual void start();
    virtual void reset() __asm__("FUN_0835edec");
    virtual void requestVersion();
    virtual void requestConfiguration();
    virtual void requestWavebands();
    virtual void startup(const int &restart);
    virtual void registerSources() __asm__("FUN_0835f40c");
    void setNotifications() __asm__("FUN_0835f654");
    void sendPresetFrequencies() __asm__("FUN_0835fb14");

private:
    CGAMFMTunerDevice *m_device;
    CGMasterStub *m_stub;
    CAMFMTunerFblock *m_fblock;
};

#endif
