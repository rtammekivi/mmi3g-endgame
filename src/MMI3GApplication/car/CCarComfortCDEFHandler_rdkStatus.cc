/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15RDKCapabilitiesC1Ev=0x0914b23c _ZN15RDKCapabilitiesD1Ev=0x0914b29c _ZN15RDKSensorStatusC1Ev=0x0914b4ec _ZN15RDKSensorStatusD1Ev=0x0914b52e _ZN13RDKTireStatusC1Ev=0x0914b580 _ZN13RDKTireStatusD1Ev=0x0914b5c2 */
#include "CHBTrace.h"

extern const CHBTraceInfo traceRDKStatus __asm__("d_09cfddec");
extern unsigned int rdkCoding __asm__("d_09a3bb0c");

int propInt(const void *element) __asm__("FUN_0809e6ec");
int propByte(const void *element) __asm__("FUN_0809d03c");

class RDKCapabilities {
public:
    RDKCapabilities();
    ~RDKCapabilities();

    int value[10];
};

class RDKSensorStatus {
public:
    RDKSensorStatus();
    ~RDKSensorStatus();

    int frontLeftSensor;
    int frontRightSensor;
    int rearLeftSensor;
    int rearRightSensor;
    int spareWheel;
};

class RDKTireStatus {
public:
    RDKTireStatus();
    ~RDKTireStatus();

    int frontLeftTire;
    int frontRightTire;
    int rearLeftTire;
    int rearRightTire;
    int spareWheel;
};

class CCarComfortModel {
public:
    char *rdkStatus() __asm__("FUN_091f3796");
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
    virtual void updateRDKCapabilities(const RDKCapabilities &caps);
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void updateRDKTireStatus(const RDKTireStatus &status);
    virtual void updateRDKSensorStatus(const RDKSensorStatus &status);
    virtual void updateRDKStatus(int status);
};

class CCarComfortCDEFHandler {
public:
    int tireStatus(unsigned int value) __asm__("FUN_08850f38");
    void processStatusRDKStatus(int error) __asm__("FUN_08850f6c");

    char m_pad0[32];
    DSICarComfortListener *m_listener;
    char m_pad36[24];
    CCarComfortModel *m_model;
    char m_pad64[4];
    int m_rdkStatusReceived;
};

int CCarComfortCDEFHandler::tireStatus(unsigned int value)
{
    switch (value) {
    case 0:
        return 1;
    case 1:
        return 4;
    case 2:
        return 5;
    case 3:
        return 0;
    }
    return 1;
}

void CCarComfortCDEFHandler::processStatusRDKStatus(int error)
{
    CHBTrace trace(&traceRDKStatus);
    if (error == 0) {
        m_rdkStatusReceived = 1;
        if (m_listener != 0) {
            RDKCapabilities caps;
            RDKSensorStatus sensors;
            RDKTireStatus tires;
            propInt(m_model->rdkStatus() + 0x234);
            caps.value[0] = 2;
            propInt(m_model->rdkStatus() + 0x270);
            caps.value[1] = 2;
            propInt(m_model->rdkStatus() + 0x25c);
            caps.value[2] = 2;
            propInt(m_model->rdkStatus() + 0x248);
            caps.value[3] = 2;
            propInt(m_model->rdkStatus() + 0x284);
            caps.value[4] = 2;
            caps.value[5] = 1;
            caps.value[6] = 1;
            caps.value[7] = 1;
            caps.value[8] = 1;
            if (rdkCoding & 2)
                caps.value[9] = 1;
            else
                caps.value[9] = 0;
            sensors.frontLeftSensor = propInt(m_model->rdkStatus() + 0x1d0);
            sensors.frontRightSensor = propInt(m_model->rdkStatus() + 0x1e4);
            sensors.rearLeftSensor = propInt(m_model->rdkStatus() + 0x1f8);
            sensors.rearRightSensor = propInt(m_model->rdkStatus() + 0x20c);
            sensors.spareWheel = propInt(m_model->rdkStatus() + 0x220);
            tires.frontLeftTire = tireStatus(propByte(m_model->rdkStatus() + 0x298));
            tires.frontRightTire = tireStatus(propByte(m_model->rdkStatus() + 0x2b0));
            tires.rearLeftTire = tireStatus(propByte(m_model->rdkStatus() + 0x2c8));
            tires.rearRightTire = tireStatus(propByte(m_model->rdkStatus() + 0x2e0));
            tires.spareWheel = tireStatus(propByte(m_model->rdkStatus() + 0x2f8));
            int status = propInt(m_model->rdkStatus() + 0x1a8);
            m_listener->updateRDKStatus(status);
            m_listener->updateRDKCapabilities(caps);
            m_listener->updateRDKTireStatus(tires);
            m_listener->updateRDKSensorStatus(sensors);
        }
    }
}
