/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceStandheizung __asm__("d_09cfdbb0");
extern const char sStandheizungNoError[] __asm__("s_09669e0c");
extern const char sStandheizungHeater[] __asm__("s_09669e44");
extern const char sStandheizungVentilation[] __asm__("s_09669e70");
extern const char sStandheizungOperationTime[] __asm__("s_09669e9c");
extern const char sStandheizungError[] __asm__("s_09669ebc");

int propByte(const void *element) __asm__("FUN_0809d03c");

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
    virtual void updateAuxHeater(int on);
    virtual void updateAuxVentilation(int on);
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void updateAuxOperationTime(unsigned char minutes);

    char m_pad4[0x198 - 4];
    int m_auxOperationTime;
};

class CCarClimateModel;

char *auxHeaterRecord(CCarClimateModel *model) __asm__("FUN_091e43da");

class CCarClimateBAPHandler {
public:
    void processStatusStandheizung(int pos, int error) __asm__("FUN_0884c4e8");
    void processAuxCapabilities() __asm__("FUN_0884c34c");
    void processStatusAuxTimer(int pos) __asm__("FUN_0884b3bc");

    char m_pad0[16];
    DSICarClimateListener *m_listener;
    CCarClimateModel *m_model;
    char m_pad24[8];
    int m_auxReceived;
};

static inline const void *element(char *record, int index)
{
    return record + 0x1a8 + index * 24;
}

static inline int isRecordPos(int pos, int wanted)
{
    return pos == -1 || pos == wanted;
}

static inline int isTimerPos(int pos)
{
    return (pos >= 8 && pos <= 26) || pos == -1;
}

void CCarClimateBAPHandler::processStatusStandheizung(int pos, int error)
{
    CHBTrace trace(&traceStandheizung);
    if (error == 0) {
        trace.info(sStandheizungNoError, pos);
        m_auxReceived = 1;
        if (m_listener) {
            if (isRecordPos(pos, 1) || pos == 0)
                processAuxCapabilities();
            while (false) { }
            if (isRecordPos(pos, 2)) {
                int heater = propByte(auxHeaterRecord(m_model) + 0x208) & 1;
                m_listener->updateAuxHeater(heater);
                trace.info(sStandheizungHeater, (unsigned char)propByte(element(auxHeaterRecord(m_model), 4)));
            }
            while (false) { }
            if (isRecordPos(pos, 5)) {
                int ventilation = propByte(auxHeaterRecord(m_model) + 0x250) & 1;
                m_listener->updateAuxVentilation(ventilation);
                trace.info(sStandheizungVentilation);
            }
            while (false) { }
            if (isRecordPos(pos, 3)) {
                unsigned char minutes = propByte(auxHeaterRecord(m_model) + 0x220);
                m_listener->updateAuxOperationTime(minutes);
                trace.info(sStandheizungOperationTime, m_listener->m_auxOperationTime);
            }
            if (isTimerPos(pos))
                processStatusAuxTimer(pos);
        }
    } else {
        trace.warning(sStandheizungError, pos);
    }
}
