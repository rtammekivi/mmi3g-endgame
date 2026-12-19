/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN17WiperCapabilitiesC1Ev=0x0914b848 _ZN17WiperCapabilitiesD1Ev=0x0914b890 */
#include "CHBTrace.h"

extern const CHBTraceInfo traceWischen __asm__("d_09cfddbc");

int propInt(const void *element) __asm__("FUN_0809e6ec");

class WiperCapabilities {
public:
    WiperCapabilities();
    ~WiperCapabilities();

    int servicePosition;
    int winterPosition;
    int tearsWiping;
    int rearWiping;
    int rainSensor;
    int rainSensorConfig;
};

class CCarComfortModel {
public:
    char *wischen() __asm__("FUN_091f38ae");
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
    virtual void updateWiperCapabilities(const WiperCapabilities &caps);
    virtual void updateWiperServicePosition(int position);
};

class CCarComfortCDEFHandler {
public:
    void processStatusWischen(int error) __asm__("FUN_088516cc");

    char m_pad0[32];
    DSICarComfortListener *m_listener;
    char m_pad36[24];
    CCarComfortModel *m_model;
    char m_pad64[20];
    int m_wischenReceived;
};

void CCarComfortCDEFHandler::processStatusWischen(int error)
{
    CHBTrace trace(&traceWischen);
    if (error == 0) {
        m_wischenReceived = 1;
        if (m_listener != 0) {
            WiperCapabilities caps;
            caps.winterPosition = 0;
            caps.rainSensor = 0;
            caps.rainSensorConfig = 0;
            caps.rearWiping = 0;
            caps.servicePosition = 2;
            caps.tearsWiping = 0;
            m_listener->updateWiperCapabilities(caps);
            int position = propInt(m_model->wischen() + 0x1a8);
            m_listener->updateWiperServicePosition(position);
        }
    }
}
