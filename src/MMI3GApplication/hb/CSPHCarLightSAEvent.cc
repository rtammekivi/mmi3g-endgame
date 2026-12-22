/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN19CSPHCarLightSAEventnwEj=0x0807e738 _ZN19CSPHCarLightSAEventC1Eisiiii=0x08700b78 */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");
int nextEventCounter() __asm__("FUN_08700ad0");

extern char saLock __asm__("d_09cf5e04");
extern const CHBTraceInfo eventTrace __asm__("d_09d7ec20");
extern const char sourceFile[] __asm__("s_099a0f9c");
extern const char aTTRINTLIGHTCAPABILITIESUpdate[] __asm__("s_099a1ed4");
extern const char aTTRINTLIGHTACTIVEPROFILEUpdate[] __asm__("s_099a1f18");
extern const char aTTRINTLIGHTSTANDARDUpdate[] __asm__("s_099a1f60");
extern const char aTTRINTLIGHTHIGHWAYUpdate[] __asm__("s_099a1fa0");
extern const char aTTRINTLIGHTCITYUpdate[] __asm__("s_099a1fe0");
extern const char aTTRINTLIGHTCOCKPITUpdate[] __asm__("s_099a201c");
extern const char aTTRINTLIGHTFONDUpdate[] __asm__("s_099a205c");
extern const char aTTRINTLIGHTADDON1Update[] __asm__("s_099a2098");
extern const char aTTRINTLIGHTADDON2Update[] __asm__("s_099a20d8");
extern const char aTTREXTLIGHTCAPABILITIESUpdate[] __asm__("s_099a2118");
extern const char aTTREXTLIGHTCOMINGHOMEUpdate[] __asm__("s_099a215c");
extern const char aTTREXTLIGHTLEAVINGHOMEUpdate[] __asm__("s_099a21a0");
extern const char aTTREXTLIGHTSWITCHONSENSITIVITYUpdate[] __asm__("s_099a21e4");
extern const char aTTREXTLIGHTFULLBEAMUpdate[] __asm__("s_099a2234");
extern const char aTTREXTLIGHTDAYLIGHTUpdate[] __asm__("s_099a2278");
extern const char aTTREXTLIGHTTOURISTLIGHTUpdate[] __asm__("s_099a22b8");
extern const char unknownEvent[] __asm__("s_099a2300");

struct ATTRINTLIGHTCAPABILITIES {
    int m_0[8];
};

struct ATTREXTLIGHTCAPABILITIES {
    int m_0[6];
};

struct CSPHCarLightSAEvent {
    CSPHCarLightSAEvent(int service, short id, int a, int b, int counter, int session);
    void *operator new(unsigned size) throw();
    virtual void destroyInPlace();
    virtual void destroy();
    void setType(int kind, short type)
    {
        m_kind = kind;
        m_type = type;
    }
    void put(const ATTRINTLIGHTCAPABILITIES &value) __asm__("FUN_090b2610");
    void putInt32(int value) __asm__("FUN_08700a80");
    template <class T> void writeInt32(const T &value) { putInt32(value); }
    void put(const ATTREXTLIGHTCAPABILITIES &value) __asm__("FUN_090b2568");
    void putBool(int value) __asm__("FUN_09052b14");
    template <class T> void writeBool(const T &value) { putBool(value); }

    char m_4[28];
    int m_kind;
    short m_type;
    char m_38[42];
};

struct CSPHCarLightSAAttributes {
    char m_0[100];
    ATTRINTLIGHTCAPABILITIES m_aTTRINTLIGHTCAPABILITIES;
    int m_aTTRINTLIGHTACTIVEPROFILE;
    int m_aTTRINTLIGHTSTANDARD;
    int m_aTTRINTLIGHTHIGHWAY;
    int m_aTTRINTLIGHTCITY;
    int m_aTTRINTLIGHTCOCKPIT;
    int m_aTTRINTLIGHTFOND;
    int m_aTTRINTLIGHTADDON1;
    int m_aTTRINTLIGHTADDON2;
    ATTREXTLIGHTCAPABILITIES m_aTTREXTLIGHTCAPABILITIES;
    int m_aTTREXTLIGHTCOMINGHOME;
    int m_aTTREXTLIGHTLEAVINGHOME;
    int m_aTTREXTLIGHTSWITCHONSENSITIVITY;
    int m_aTTREXTLIGHTFULLBEAM;
    int m_aTTREXTLIGHTDAYLIGHT;
    int m_aTTREXTLIGHTTOURISTLIGHT;
    int m_aTTREXTLIGHTSWITCHONSENSITIVITYValid;
    int m_aTTREXTLIGHTLEAVINGHOMEValid;
    int m_aTTREXTLIGHTFULLBEAMValid;
    int m_aTTREXTLIGHTCOMINGHOMEValid;
    int m_aTTREXTLIGHTTOURISTLIGHTValid;
    int m_aTTRINTLIGHTHIGHWAYValid;
    int m_aTTRINTLIGHTCITYValid;
    int m_aTTRINTLIGHTCOCKPITValid;
    int m_aTTRINTLIGHTFONDValid;
    int m_aTTRINTLIGHTADDON1Valid;
    int m_aTTRINTLIGHTADDON2Valid;
    int m_aTTREXTLIGHTCAPABILITIESValid;
    int m_aTTREXTLIGHTDAYLIGHTValid;
    int m_aTTRINTLIGHTCAPABILITIESValid;
    int m_aTTRINTLIGHTSTANDARDValid;
    int m_aTTRINTLIGHTACTIVEPROFILEValid;
};

class CSPHCarLightSA {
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
    virtual int session(unsigned id);
    void onEvent(unsigned id) __asm__("FUN_090b2ebc");

private:
    const CSPHCarLightSAAttributes *attributes() const { return m_attributes; }
    short id() __asm__("FUN_086fcf76");
    const char *name() __asm__("FUN_086fcfd8");
    int flag(int valid) __asm__("FUN_086fcffe");
    int send(CSPHCarLightSAEvent *event) __asm__("FUN_086fe934");

    char m_4[176];
    CSPHCarLightSAAttributes *m_attributes;
};

static inline CSPHCarLightSAEvent *createEvent(int session, const short &id, int counter)
{
    CSPHCarLightSAEvent *event = new CSPHCarLightSAEvent(52, id, 0, 0, counter, session);
    if (!event)
        hbAssertFailed(1028, sourceFile);
    return event;
}

void CSPHCarLightSA::onEvent(unsigned id)
{
    CHBTrace trace(&eventTrace);
    if (!m_attributes)
        hbAssertFailed(1019, sourceFile);
    CSPHCarLightSAEvent *event = createEvent(session(id), this->id(), nextEventCounter());
    if (id == 0xc000000d) {
        event->setType(2, 1);
        int valid = attributes()->m_aTTRINTLIGHTCAPABILITIESValid;
        event->put(attributes()->m_aTTRINTLIGHTCAPABILITIES);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aTTRINTLIGHTCAPABILITIESUpdate, name(), 1, flag(valid));
    } else if (id == 0xc000000f) {
        event->setType(2, 2);
        int valid = attributes()->m_aTTRINTLIGHTACTIVEPROFILEValid;
        event->writeInt32(attributes()->m_aTTRINTLIGHTACTIVEPROFILE);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aTTRINTLIGHTACTIVEPROFILEUpdate, name(), 2, flag(valid));
    } else if (id == 0xc000000e) {
        event->setType(2, 3);
        int valid = attributes()->m_aTTRINTLIGHTSTANDARDValid;
        event->writeInt32(attributes()->m_aTTRINTLIGHTSTANDARD);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aTTRINTLIGHTSTANDARDUpdate, name(), 3, flag(valid));
    } else if (id == 0xc0000005) {
        event->setType(2, 4);
        int valid = attributes()->m_aTTRINTLIGHTHIGHWAYValid;
        event->writeInt32(attributes()->m_aTTRINTLIGHTHIGHWAY);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aTTRINTLIGHTHIGHWAYUpdate, name(), 4, flag(valid));
    } else if (id == 0xc0000006) {
        event->setType(2, 5);
        int valid = attributes()->m_aTTRINTLIGHTCITYValid;
        event->writeInt32(attributes()->m_aTTRINTLIGHTCITY);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aTTRINTLIGHTCITYUpdate, name(), 5, flag(valid));
    } else if (id == 0xc0000007) {
        event->setType(2, 6);
        int valid = attributes()->m_aTTRINTLIGHTCOCKPITValid;
        event->writeInt32(attributes()->m_aTTRINTLIGHTCOCKPIT);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aTTRINTLIGHTCOCKPITUpdate, name(), 6, flag(valid));
    } else if (id == 0xc0000008) {
        event->setType(2, 7);
        int valid = attributes()->m_aTTRINTLIGHTFONDValid;
        event->writeInt32(attributes()->m_aTTRINTLIGHTFOND);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aTTRINTLIGHTFONDUpdate, name(), 7, flag(valid));
    } else if (id == 0xc0000009) {
        event->setType(2, 8);
        int valid = attributes()->m_aTTRINTLIGHTADDON1Valid;
        event->writeInt32(attributes()->m_aTTRINTLIGHTADDON1);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aTTRINTLIGHTADDON1Update, name(), 8, flag(valid));
    } else if (id == 0xc000000a) {
        event->setType(2, 9);
        int valid = attributes()->m_aTTRINTLIGHTADDON2Valid;
        event->writeInt32(attributes()->m_aTTRINTLIGHTADDON2);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aTTRINTLIGHTADDON2Update, name(), 9, flag(valid));
    } else if (id == 0xc000000b) {
        event->setType(2, 10);
        int valid = attributes()->m_aTTREXTLIGHTCAPABILITIESValid;
        event->put(attributes()->m_aTTREXTLIGHTCAPABILITIES);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aTTREXTLIGHTCAPABILITIESUpdate, name(), 10, flag(valid));
    } else if (id == 0xc0000003) {
        event->setType(2, 11);
        int valid = attributes()->m_aTTREXTLIGHTCOMINGHOMEValid;
        event->writeInt32(attributes()->m_aTTREXTLIGHTCOMINGHOME);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aTTREXTLIGHTCOMINGHOMEUpdate, name(), 11, flag(valid));
    } else if (id == 0xc0000001) {
        event->setType(2, 12);
        int valid = attributes()->m_aTTREXTLIGHTLEAVINGHOMEValid;
        event->writeBool(attributes()->m_aTTREXTLIGHTLEAVINGHOME);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aTTREXTLIGHTLEAVINGHOMEUpdate, name(), 12, flag(valid));
    } else if (id == 0xc0000000) {
        event->setType(2, 13);
        int valid = attributes()->m_aTTREXTLIGHTSWITCHONSENSITIVITYValid;
        event->writeInt32(attributes()->m_aTTREXTLIGHTSWITCHONSENSITIVITY);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aTTREXTLIGHTSWITCHONSENSITIVITYUpdate, name(), 13, flag(valid));
    } else if (id == 0xc0000002) {
        event->setType(2, 14);
        int valid = attributes()->m_aTTREXTLIGHTFULLBEAMValid;
        event->writeBool(attributes()->m_aTTREXTLIGHTFULLBEAM);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aTTREXTLIGHTFULLBEAMUpdate, name(), 14, flag(valid));
    } else if (id == 0xc000000c) {
        event->setType(2, 15);
        int valid = attributes()->m_aTTREXTLIGHTDAYLIGHTValid;
        event->writeBool(attributes()->m_aTTREXTLIGHTDAYLIGHT);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aTTREXTLIGHTDAYLIGHTUpdate, name(), 15, flag(valid));
    } else if (id == 0xc0000004) {
        event->setType(2, 16);
        int valid = attributes()->m_aTTREXTLIGHTTOURISTLIGHTValid;
        event->writeBool(attributes()->m_aTTREXTLIGHTTOURISTLIGHT);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aTTREXTLIGHTTOURISTLIGHTUpdate, name(), 16, flag(valid));
    } else {
        trace.error(unknownEvent, name(), id);
        goto done;
    }
    if (!event)
        hbAssertFailed(1301, sourceFile);
    if (!send(event))
        hbAssertFailed(1303, sourceFile);
    return;
fail:
    if (lockStatus(&saLock) == -1)
        hbAssertFailed(1310, sourceFile);
done:
    if (event)
        event->destroy();
}
