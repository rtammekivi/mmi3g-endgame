/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceIstZuSollReifenDruck __asm__("d_09cfddf8");
extern const char s_0966c344[];
extern const char s_0966c384[];
extern const char s_0966c3b4[];

int propByte(const void *element) __asm__("FUN_0809d03c");

class CCarComfortModel {
public:
    char *istZuSollReifenDruck() __asm__("FUN_091f3782");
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
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void acknowledgeRDKEducateSensors();
    virtual void acknowledgeRDKSavePressures();
};

class CCarComfortCDEFHandler {
public:
    void processStatusIstZuSollReifenDruck(int error) __asm__("FUN_08850c40");

    char m_pad0[32];
    DSICarComfortListener *m_listener;
    char m_pad36[24];
    CCarComfortModel *m_model;
    int m_istZuSollReifenDruckReceived;
};

void CCarComfortCDEFHandler::processStatusIstZuSollReifenDruck(int error)
{
    CHBTrace trace(&traceIstZuSollReifenDruck);
    if (error == 0) {
        m_istZuSollReifenDruckReceived = 1;
        if (m_listener != 0) {
            switch (propByte(m_model->istZuSollReifenDruck() + 0x1a8)) {
            case 1:
                trace.info(s_0966c344);
                m_listener->acknowledgeRDKEducateSensors();
                break;
            case 2:
                trace.info(s_0966c384);
                m_listener->acknowledgeRDKSavePressures();
                break;
            case 0:
                trace.info(s_0966c3b4);
                m_listener->acknowledgeRDKSavePressures();
                break;
            }
        }
    }
}
