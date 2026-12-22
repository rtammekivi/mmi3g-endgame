#ifndef CGEXCLUSIVEACTIONHANDLER_H
#define CGEXCLUSIVEACTIONHANDLER_H

#pragma interface
#include "CHBTrace.h"
#include "CGAMFMTunerStub.h"

class CGExclusiveActionHandler {
public:
    virtual ~CGExclusiveActionHandler();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void startWavebandSwitch(const int &waveband, const STuneStation &station) __asm__("FUN_08361e40");
    virtual void finishWavebandSwitch(const int &restart) __asm__("FUN_08361fc0");
    virtual void tuneFM(const STuneStation &station);
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void startSeek(const int &mode) __asm__("FUN_083627c4");
    virtual void abortSeek() __asm__("FUN_08362990");
    virtual void vf3c();
    virtual void vf40();
    virtual void vf44();
    virtual void finishAutostore() __asm__("FUN_08362f90");
    virtual void vf48();
    virtual void vf4c();
    virtual void vf50();
    virtual void selectHDStation(const int &select, const SStationHD &station) __asm__("FUN_08362d78");
    void selectProgramTypes(const unsigned &mask) __asm__("FUN_083624b0");

private:
    int m_4;
    CGAMFMTunerDevice *m_device;
    CGAMFMTunerStub *m_stub;
    CAMFMTunerFblock *m_fblock;
    int m_seekFrequency;
    unsigned short m_seekPI;
    int m_sink;
    unsigned m_programTypes;
};

#endif
