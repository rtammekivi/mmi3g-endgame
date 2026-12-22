/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceDrivingState __asm__("d_09cff0a8");
extern const char sDrivingStateValid[] __asm__("s_0967c998");
extern const char sDrivingStateValues[] __asm__("s_0967c9c4");

char *drivingStateRecord(int model) __asm__("FUN_091f7a4e");
int propByte(const void *element) __asm__("FUN_0809d03c");
int propWord(const void *element) __asm__("FUN_0809d2a8");

class CCarServiceDrivingListener {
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
    virtual void updateDirection(int reverse);
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void updateTvThreshold(int exceeded);
    virtual void updateCarThreshold(int exceeded);
};

struct SCarServiceModels {
    char m_pad0[20];
    int m_model;
    char m_pad24[12];
    int m_drivingStateReceived;
};

class CCarServicePresCtrl {
public:
    void processStatusDrivingState(int error) __asm__("FUN_08872fd4");

    char m_pad0[20];
    CCarServiceDrivingListener m_listener;
    char m_pad24[0x1fc - 24];
    SCarServiceModels m_models;
};

static inline CCarServiceDrivingListener *listenerOf(CCarServicePresCtrl *owner)
{
    return &owner->m_listener;
}

void CCarServicePresCtrl::processStatusDrivingState(int error)
{
    CHBTrace trace(&traceDrivingState);
    if (error == 0) {
        trace.info(sDrivingStateValid);
        switch (propByte(drivingStateRecord(m_models.m_model) + 0x1d8)) {
        case 1:
            listenerOf(this)->updateDirection(0);
            break;
        case 2:
            listenerOf(this)->updateDirection(1);
            break;
        }
        if (trace.isEnabled(64)) {
            int velocity = (unsigned short)propWord(drivingStateRecord(m_models.m_model) + 0x1a8);
            int stopFlag = propByte(drivingStateRecord(m_models.m_model) + 0x1d8);
            int directionFlag = propByte(drivingStateRecord(m_models.m_model) + 0x1c0);
            int carThreshold = (unsigned char)propByte(drivingStateRecord(m_models.m_model) + 0x1f0);
            int tvThreshold = (unsigned char)propByte(drivingStateRecord(m_models.m_model) + 0x208);
            trace.debug(sDrivingStateValues, velocity, stopFlag, directionFlag, carThreshold, tvThreshold);
        }
        int tvExceeded = (unsigned char)propByte(drivingStateRecord(m_models.m_model) + 0x208) != 0;
        listenerOf(this)->updateTvThreshold(tvExceeded);
        int carExceeded = (unsigned char)propByte(drivingStateRecord(m_models.m_model) + 0x1f0) != 0;
        listenerOf(this)->updateCarThreshold(carExceeded);
        m_models.m_drivingStateReceived = 1;
    }
}
