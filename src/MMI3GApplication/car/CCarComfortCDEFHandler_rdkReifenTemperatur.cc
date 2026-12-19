/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN22RDKCurrentTemperaturesC1Ev=0x0914b448 _ZN22RDKCurrentTemperaturesD1Ev=0x0914b490 */
#include "CHBTrace.h"

extern const CHBTraceInfo traceRDKReifenTemperatur __asm__("d_09cfddc8");
extern const char s_0966c3ec[];

int propByte(const void *element) __asm__("FUN_0809d03c");

class RDKCurrentTemperatures {
public:
    RDKCurrentTemperatures();
    ~RDKCurrentTemperatures();

    int frontLeftTire;
    int frontRightTire;
    int rearLeftTire;
    int rearRightTire;
    int spareWheel;
    int tempUnit;
};

class CCarComfortModel {
public:
    char *rdkReifenTemperatur() __asm__("FUN_091f37d2");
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
    virtual void v19();
    virtual void v20();
    virtual void updateRDKCurrentTemperatures(const RDKCurrentTemperatures &temperatures);
};

class CCarComfortCDEFHandler {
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
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual int toFahrenheit(unsigned char celsius);

    void processStatusRDKReifenTemperatur(int error) __asm__("FUN_08851514");

    char m_pad4[28];
    DSICarComfortListener *m_listener;
    char m_pad36[24];
    CCarComfortModel *m_model;
    char m_pad64[16];
    int m_rdkReifenTemperaturReceived;
    char m_pad84[40];
    int m_tempUnit;
    int m_tempUnitValid;
};

void CCarComfortCDEFHandler::processStatusRDKReifenTemperatur(int error)
{
    CHBTrace trace(&traceRDKReifenTemperatur);
    if (error == 0) {
        m_rdkReifenTemperaturReceived = 1;
        if (m_tempUnitValid == 0)
            m_tempUnit = 0;
        if (m_listener != 0) {
            RDKCurrentTemperatures temperatures;
            if (m_tempUnit == 1) {
                temperatures.tempUnit = m_tempUnit;
                int fl = propByte(m_model->rdkReifenTemperatur() + 0x1a8);
                temperatures.frontLeftTire = toFahrenheit(fl);
                int fr = propByte(m_model->rdkReifenTemperatur() + 0x1c0);
                temperatures.frontRightTire = toFahrenheit(fr);
                int rl = propByte(m_model->rdkReifenTemperatur() + 0x1d8);
                temperatures.rearLeftTire = toFahrenheit(rl);
                int rr = propByte(m_model->rdkReifenTemperatur() + 0x1f0);
                temperatures.rearRightTire = toFahrenheit(rr);
                int spare = propByte(m_model->rdkReifenTemperatur() + 0x208);
                temperatures.spareWheel = toFahrenheit(spare);
            } else {
                temperatures.tempUnit = 0;
                temperatures.frontLeftTire = (unsigned char)propByte(m_model->rdkReifenTemperatur() + 0x1a8) - 60;
                temperatures.frontRightTire = (unsigned char)propByte(m_model->rdkReifenTemperatur() + 0x1c0) - 60;
                temperatures.rearLeftTire = (unsigned char)propByte(m_model->rdkReifenTemperatur() + 0x1d8) - 60;
                temperatures.rearRightTire = (unsigned char)propByte(m_model->rdkReifenTemperatur() + 0x1f0) - 60;
                temperatures.spareWheel = (unsigned char)propByte(m_model->rdkReifenTemperatur() + 0x208) - 60;
            }
            trace.info(s_0966c3ec, temperatures.tempUnit, temperatures.frontLeftTire, temperatures.frontRightTire,
                       temperatures.rearLeftTire, temperatures.rearRightTire, temperatures.spareWheel);
            m_listener->updateRDKCurrentTemperatures(temperatures);
        }
    }
}
