/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN10SeatMemoryC1Ev=0x0914b0f0 _ZN10SeatMemoryD1Ev=0x0914b144 */
#include "CHBTrace.h"

extern const CHBTraceInfo traceFunkSchluesselMemory __asm__("d_09cfdd8c");

int propInt(const void *element) __asm__("FUN_0809e6ec");
int propByte(const void *element) __asm__("FUN_0809d03c");
int propArrayInt(const void *element, int index) __asm__("FUN_08c58078");

class SeatMemory {
public:
    SeatMemory();
    ~SeatMemory();

    int front[4];
    int rear[4];
};

class CCarComfortModel {
public:
    char *funkSchluesselMemory() __asm__("FUN_091f39da");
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
    virtual void updateSeatMemoryRadioKeyMode(const int &mode);
    virtual void updateSeatMemoryRadioKeyPos(const int &pos);
    virtual void updateSeatMemoryRadioKeyAutomatic(int automatic);
    virtual void updateSeatMemoryFPIAutomatic(int automatic);
    virtual void updateSeatMemory(const SeatMemory &memory);
};

class CCarComfortCDEFHandler {
public:
    void processStatusFunkSchluesselMemory(int error) __asm__("FUN_08851dc8");

    char m_pad0[32];
    DSICarComfortListener *m_listener;
    char m_pad36[24];
    CCarComfortModel *m_model;
    char m_pad64[36];
    int m_funkSchluesselMemoryReceived;
};

void CCarComfortCDEFHandler::processStatusFunkSchluesselMemory(int error)
{
    CHBTrace trace(&traceFunkSchluesselMemory);
    if (error == 0) {
        m_funkSchluesselMemoryReceived = 1;
        if (m_listener != 0) {
            char *rec = m_model->funkSchluesselMemory();
            SeatMemory memory;
            memory.front[0] = propArrayInt(rec + 0x200, 0);
            memory.front[1] = propArrayInt(rec + 0x200, 1);
            memory.front[2] = propArrayInt(rec + 0x200, 2);
            memory.front[3] = propArrayInt(rec + 0x200, 3);
            memory.rear[0] = propArrayInt(rec + 0x224, 0);
            memory.rear[1] = propArrayInt(rec + 0x224, 1);
            memory.rear[2] = propArrayInt(rec + 0x224, 2);
            memory.rear[3] = propArrayInt(rec + 0x224, 3);
            m_listener->updateSeatMemory(memory);
            int mode = propByte(rec + 0x1a8);
            m_listener->updateSeatMemoryRadioKeyMode(mode);
            int pos = propByte(rec + 0x1c0);
            m_listener->updateSeatMemoryRadioKeyPos(pos);
            int automatic = propInt(rec + 0x1d8);
            m_listener->updateSeatMemoryRadioKeyAutomatic(automatic);
            int fpiAutomatic = propInt(rec + 0x1ec);
            m_listener->updateSeatMemoryFPIAutomatic(fpiAutomatic);
        }
    }
}
