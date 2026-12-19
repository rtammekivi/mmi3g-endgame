/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN19RDKCurrentPressuresC1Ev=0x0914b300 _ZN19RDKCurrentPressuresD1Ev=0x0914b348 */
#include "CHBTrace.h"

extern const CHBTraceInfo traceRDKIstDruck __asm__("d_09cfdde0");

int propByte(const void *element) __asm__("FUN_0809d03c");

class RDKCurrentPressures {
public:
    RDKCurrentPressures();
    ~RDKCurrentPressures();

    int frontLeftTire;
    int frontRightTire;
    int rearLeftTire;
    int rearRightTire;
    int spareWheel;
    int pressureUnit;
};

class CCarComfortModel {
public:
    char *rdkIstDruck() __asm__("FUN_091f37aa");
};

class DSICarComfortListener {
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
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void updateRDKCurrentPressures(const RDKCurrentPressures &pressures);
};

class CCarComfortCDEFHandler {
public:
    void processStatusRDKIstDruck(int error) __asm__("FUN_088511c4");

    char m_pad0[32];
    DSICarComfortListener *m_listener;
    char m_pad36[24];
    CCarComfortModel *m_model;
    char m_pad64[8];
    int m_rdkIstDruckReceived;
    char m_pad76[56];
    int m_pressureUnit;
    int m_pressureUnitValid;
};

void CCarComfortCDEFHandler::processStatusRDKIstDruck(int error)
{
    CHBTrace trace(&traceRDKIstDruck);
    if (error == 0) {
        m_rdkIstDruckReceived = 1;
        if (m_pressureUnitValid == 0)
            m_pressureUnit = 0;
        if (m_listener != 0) {
            RDKCurrentPressures pressures;
            if (m_pressureUnit == 1) {
                pressures.pressureUnit = m_pressureUnit;
                pressures.frontLeftTire = (int)((unsigned char)propByte(m_model->rdkIstDruck() + 0x1a8) * 14.504);
                pressures.frontRightTire = (int)((unsigned char)propByte(m_model->rdkIstDruck() + 0x1c0) * 14.504);
                pressures.rearLeftTire = (int)((unsigned char)propByte(m_model->rdkIstDruck() + 0x1d8) * 14.504);
                pressures.rearRightTire = (int)((unsigned char)propByte(m_model->rdkIstDruck() + 0x1f0) * 14.504);
                pressures.spareWheel = (int)((unsigned char)propByte(m_model->rdkIstDruck() + 0x208) * 14.504);
                m_listener->updateRDKCurrentPressures(pressures);
            } else if (m_pressureUnit == 0) {
                pressures.pressureUnit = m_pressureUnit;
                pressures.frontLeftTire = (unsigned char)propByte(m_model->rdkIstDruck() + 0x1a8);
                pressures.frontRightTire = (unsigned char)propByte(m_model->rdkIstDruck() + 0x1c0);
                pressures.rearLeftTire = (unsigned char)propByte(m_model->rdkIstDruck() + 0x1d8);
                pressures.rearRightTire = (unsigned char)propByte(m_model->rdkIstDruck() + 0x1f0);
                pressures.spareWheel = (unsigned char)propByte(m_model->rdkIstDruck() + 0x208);
                m_listener->updateRDKCurrentPressures(pressures);
            }
        }
    }
}
