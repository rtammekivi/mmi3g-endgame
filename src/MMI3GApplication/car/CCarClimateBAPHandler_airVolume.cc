/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN10SAirVolumeC1Ev=0x091444fc _ZN10SAirVolumeD1Ev=0x09144532 */
#include "CHBTrace.h"

extern const CHBTraceInfo traceAirVolumeLeft __asm__("d_09cfdb68");
extern const char msgAirVolumeLeft[] __asm__("s_09669ae8");
extern const CHBTraceInfo traceAirVolumeRight __asm__("d_09cfdb5c");
extern const char msgAirVolumeRight[] __asm__("s_09669aa8");

int propByte(const void *element) __asm__("FUN_0809d03c");

struct SAirVolume {
    SAirVolume();
    ~SAirVolume();
    int volume;
    int regulated;
    int mode;
};

class DSICarClimateListener {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void updateAirVolumeLeft(const SAirVolume &volume);
    virtual void updateAirVolumeRight(const SAirVolume &volume);
};

class CCarClimateModel;

char *acMasterRecord(CCarClimateModel *model) __asm__("FUN_091e43b4");

class CCarClimateBAPHandler {
public:
    void processAirVolumeLeft() __asm__("FUN_0884b234");
    void processAirVolumeRight() __asm__("FUN_0884b16c");
    const char *onOffName(int value) __asm__("FUN_0884a200") __attribute__((const));

    char m_pad0[16];
    DSICarClimateListener *m_listener;
    CCarClimateModel *m_model;
};

void CCarClimateBAPHandler::processAirVolumeLeft()
{
    CHBTrace trace(&traceAirVolumeLeft);
    char *record = acMasterRecord(m_model);
    SAirVolume volume;
    volume.volume = (unsigned char)propByte(record + 0x490);
    volume.mode = (unsigned char)propByte(record + 0x4a8);
    volume.regulated = ((unsigned int)propByte(record + 0x508) >> 1) & 1;
    m_listener->updateAirVolumeLeft(volume);
    trace.info(msgAirVolumeLeft, volume.volume, volume.mode, onOffName(volume.regulated));
}

void CCarClimateBAPHandler::processAirVolumeRight()
{
    CHBTrace trace(&traceAirVolumeRight);
    char *record = acMasterRecord(m_model);
    SAirVolume volume;
    volume.volume = (unsigned char)propByte(record + 0x580);
    volume.mode = (unsigned char)propByte(record + 0x598);
    volume.regulated = ((unsigned int)propByte(record + 0x5f8) >> 1) & 1;
    m_listener->updateAirVolumeRight(volume);
    trace.info(msgAirVolumeRight, volume.volume, volume.mode, onOffName(volume.regulated));
}
