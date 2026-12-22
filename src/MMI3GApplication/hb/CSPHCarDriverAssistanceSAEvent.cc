/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN30CSPHCarDriverAssistanceSAEventnwEj=0x0807e738 _ZN30CSPHCarDriverAssistanceSAEventC1Eisiiii=0x08700b78 */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");
int nextEventCounter() __asm__("FUN_08700ad0");

extern char saLock __asm__("d_09cf5e04");
extern const CHBTraceInfo eventTrace __asm__("d_09d7eae0");
extern const char sourceFile[] __asm__("s_0999d9c8");
extern const char aTTRLDWCAPABILITIESUpdate[] __asm__("s_0999eb50");
extern const char aTTRLDWWARNINGTIMEUpdate[] __asm__("s_0999eb90");
extern const char aTTRLDWSTEERINGWHEELVIBRATIONUpdate[] __asm__("s_0999ebd0");
extern const char aTTRLDWSYSTEMUpdate[] __asm__("s_0999ec1c");
extern const char aTTRSWACAPABILITIESUpdate[] __asm__("s_0999ec58");
extern const char aTTRSWASYSTEMUpdate[] __asm__("s_0999ec98");
extern const char aTTRSWAWARNINGTIMEUpdate[] __asm__("s_0999ecd4");
extern const char aTTRSWABRIGHTNESSUpdate[] __asm__("s_0999ed14");
extern const char aTTRSWAFREQUENCEUpdate[] __asm__("s_0999ed54");
extern const char aTTRACCCAPABILITIESUpdate[] __asm__("s_0999ed90");
extern const char aTTRACCGONGVOLUMEUpdate[] __asm__("s_0999edd0");
extern const char aTTRACCTIMEGAPUpdate[] __asm__("s_0999ee10");
extern const char aTTRACCDRIVINGPROGRAMUpdate[] __asm__("s_0999ee4c");
extern const char aTTRAWVCAPABILITIESUpdate[] __asm__("s_0999ee90");
extern const char aTTRAWVSYSTEMUpdate[] __asm__("s_0999eed0");
extern const char aTTRAWVWARNINGUpdate[] __asm__("s_0999ef0c");
extern const char aTTRHCASTEERINGWHEELVIBRATIONUpdate[] __asm__("s_0999ef48");
extern const char aTTRHCASTEERINGWHEELINTERVENTIONUpdate[] __asm__("s_0999ef94");
extern const char aTTRMKECAPABILITIESUpdate[] __asm__("s_0999efe4");
extern const char aTTRMKESYSTEMONOFFUpdate[] __asm__("s_0999f024");
extern const char unknownEvent[] __asm__("s_0999f064");

struct ATTRLDWCAPABILITIES {
    int m_0[6];
};

struct ATTRSWACAPABILITIES {
    int m_0[4];
};

struct ATTRACCCAPABILITIES {
    int m_0[4];
};

struct ATTRAWVCAPABILITIES {
    int m_0[2];
};

struct ATTRMKECAPABILITIES {
    int m_0[1];
};

struct CSPHCarDriverAssistanceSAEvent {
    CSPHCarDriverAssistanceSAEvent(int service, short id, int a, int b, int counter, int session);
    void *operator new(unsigned size) throw();
    virtual void destroyInPlace();
    virtual void destroy();
    void setType(int kind, short type)
    {
        m_kind = kind;
        m_type = type;
    }
    void put(const ATTRLDWCAPABILITIES &value) __asm__("FUN_090aafc8");
    void putInt32(int value) __asm__("FUN_08700a80");
    template <class T> void writeInt32(const T &value) { putInt32(value); }
    void put(const ATTRSWACAPABILITIES &value) __asm__("FUN_090aaf40");
    void put(const ATTRACCCAPABILITIES &value) __asm__("FUN_090ab070");
    void put(const ATTRAWVCAPABILITIES &value) __asm__("FUN_090ab0fc");
    void putBool(int value) __asm__("FUN_09052b14");
    template <class T> void writeBool(const T &value) { putBool(value); }
    void put(const ATTRMKECAPABILITIES &value) __asm__("FUN_090ab164");

    char m_4[28];
    int m_kind;
    short m_type;
    char m_38[42];
};

struct CSPHCarDriverAssistanceSAAttributes {
    char m_0[100];
    ATTRLDWCAPABILITIES m_aTTRLDWCAPABILITIES;
    int m_aTTRLDWWARNINGTIME;
    int m_aTTRLDWSTEERINGWHEELVIBRATION;
    int m_aTTRLDWSYSTEM;
    ATTRSWACAPABILITIES m_aTTRSWACAPABILITIES;
    int m_aTTRSWASYSTEM;
    int m_aTTRSWAWARNINGTIME;
    int m_aTTRSWABRIGHTNESS;
    int m_aTTRSWAFREQUENCE;
    ATTRACCCAPABILITIES m_aTTRACCCAPABILITIES;
    int m_aTTRACCGONGVOLUME;
    int m_aTTRACCTIMEGAP;
    int m_aTTRACCDRIVINGPROGRAM;
    ATTRAWVCAPABILITIES m_aTTRAWVCAPABILITIES;
    int m_aTTRAWVSYSTEM;
    int m_aTTRAWVWARNING;
    int m_aTTRHCASTEERINGWHEELVIBRATION;
    int m_aTTRHCASTEERINGWHEELINTERVENTION;
    ATTRMKECAPABILITIES m_aTTRMKECAPABILITIES;
    int m_aTTRMKESYSTEMONOFF;
    int m_aTTRACCGONGVOLUMEValid;
    int m_aTTRACCTIMEGAPValid;
    int m_aTTRACCDRIVINGPROGRAMValid;
    int m_aTTRLDWWARNINGTIMEValid;
    int m_aTTRSWABRIGHTNESSValid;
    int m_aTTRLDWSTEERINGWHEELVIBRATIONValid;
    int m_aTTRAWVSYSTEMValid;
    int m_aTTRAWVWARNINGValid;
    int m_aTTRSWACAPABILITIESValid;
    int m_aTTRLDWCAPABILITIESValid;
    int m_aTTRACCCAPABILITIESValid;
    int m_aTTRAWVCAPABILITIESValid;
    int m_aTTRSWAWARNINGTIMEValid;
    int m_aTTRSWASYSTEMValid;
    int m_aTTRSWAFREQUENCEValid;
    int m_aTTRLDWSYSTEMValid;
    int m_aTTRHCASTEERINGWHEELVIBRATIONValid;
    int m_aTTRHCASTEERINGWHEELINTERVENTIONValid;
    int m_aTTRMKECAPABILITIESValid;
    int m_aTTRMKESYSTEMONOFFValid;
};

class CSPHCarDriverAssistanceSA {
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
    void onEvent(unsigned id) __asm__("FUN_090ab9fc");

private:
    const CSPHCarDriverAssistanceSAAttributes *attributes() const { return m_attributes; }
    short id() __asm__("FUN_086fcf76");
    const char *name() __asm__("FUN_086fcfd8");
    int flag(int valid) __asm__("FUN_086fcffe");
    int send(CSPHCarDriverAssistanceSAEvent *event) __asm__("FUN_086fe934");

    char m_4[176];
    CSPHCarDriverAssistanceSAAttributes *m_attributes;
};

static inline CSPHCarDriverAssistanceSAEvent *createEvent(int session, const short &id, int counter)
{
    CSPHCarDriverAssistanceSAEvent *event = new CSPHCarDriverAssistanceSAEvent(53, id, 0, 0, counter, session);
    if (!event)
        hbAssertFailed(1227, sourceFile);
    return event;
}

void CSPHCarDriverAssistanceSA::onEvent(unsigned id)
{
    CHBTrace trace(&eventTrace);
    if (!m_attributes)
        hbAssertFailed(1218, sourceFile);
    CSPHCarDriverAssistanceSAEvent *event = createEvent(session(id), this->id(), nextEventCounter());
    if (id == 0xc0000009) {
        event->setType(2, 1);
        int valid = attributes()->m_aTTRLDWCAPABILITIESValid;
        event->put(attributes()->m_aTTRLDWCAPABILITIES);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aTTRLDWCAPABILITIESUpdate, name(), 1, flag(valid));
    } else if (id == 0xc0000003) {
        event->setType(2, 2);
        int valid = attributes()->m_aTTRLDWWARNINGTIMEValid;
        event->writeInt32(attributes()->m_aTTRLDWWARNINGTIME);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aTTRLDWWARNINGTIMEUpdate, name(), 2, flag(valid));
    } else if (id == 0xc0000005) {
        event->setType(2, 3);
        int valid = attributes()->m_aTTRLDWSTEERINGWHEELVIBRATIONValid;
        event->writeInt32(attributes()->m_aTTRLDWSTEERINGWHEELVIBRATION);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aTTRLDWSTEERINGWHEELVIBRATIONUpdate, name(), 3, flag(valid));
    } else if (id == 0xc000000f) {
        event->setType(2, 4);
        int valid = attributes()->m_aTTRLDWSYSTEMValid;
        event->writeInt32(attributes()->m_aTTRLDWSYSTEM);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aTTRLDWSYSTEMUpdate, name(), 4, flag(valid));
    } else if (id == 0xc0000008) {
        event->setType(2, 5);
        int valid = attributes()->m_aTTRSWACAPABILITIESValid;
        event->put(attributes()->m_aTTRSWACAPABILITIES);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aTTRSWACAPABILITIESUpdate, name(), 5, flag(valid));
    } else if (id == 0xc000000d) {
        event->setType(2, 6);
        int valid = attributes()->m_aTTRSWASYSTEMValid;
        event->writeInt32(attributes()->m_aTTRSWASYSTEM);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aTTRSWASYSTEMUpdate, name(), 6, flag(valid));
    } else if (id == 0xc000000c) {
        event->setType(2, 7);
        int valid = attributes()->m_aTTRSWAWARNINGTIMEValid;
        event->writeInt32(attributes()->m_aTTRSWAWARNINGTIME);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aTTRSWAWARNINGTIMEUpdate, name(), 7, flag(valid));
    } else if (id == 0xc0000004) {
        event->setType(2, 8);
        int valid = attributes()->m_aTTRSWABRIGHTNESSValid;
        event->writeInt32(attributes()->m_aTTRSWABRIGHTNESS);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aTTRSWABRIGHTNESSUpdate, name(), 8, flag(valid));
    } else if (id == 0xc000000e) {
        event->setType(2, 9);
        int valid = attributes()->m_aTTRSWAFREQUENCEValid;
        event->writeInt32(attributes()->m_aTTRSWAFREQUENCE);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aTTRSWAFREQUENCEUpdate, name(), 9, flag(valid));
    } else if (id == 0xc000000a) {
        event->setType(2, 10);
        int valid = attributes()->m_aTTRACCCAPABILITIESValid;
        event->put(attributes()->m_aTTRACCCAPABILITIES);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aTTRACCCAPABILITIESUpdate, name(), 10, flag(valid));
    } else if (id == 0xc0000000) {
        event->setType(2, 11);
        int valid = attributes()->m_aTTRACCGONGVOLUMEValid;
        event->writeInt32(attributes()->m_aTTRACCGONGVOLUME);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aTTRACCGONGVOLUMEUpdate, name(), 11, flag(valid));
    } else if (id == 0xc0000001) {
        event->setType(2, 12);
        int valid = attributes()->m_aTTRACCTIMEGAPValid;
        event->writeInt32(attributes()->m_aTTRACCTIMEGAP);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aTTRACCTIMEGAPUpdate, name(), 12, flag(valid));
    } else if (id == 0xc0000002) {
        event->setType(2, 13);
        int valid = attributes()->m_aTTRACCDRIVINGPROGRAMValid;
        event->writeInt32(attributes()->m_aTTRACCDRIVINGPROGRAM);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aTTRACCDRIVINGPROGRAMUpdate, name(), 13, flag(valid));
    } else if (id == 0xc000000b) {
        event->setType(2, 14);
        int valid = attributes()->m_aTTRAWVCAPABILITIESValid;
        event->put(attributes()->m_aTTRAWVCAPABILITIES);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aTTRAWVCAPABILITIESUpdate, name(), 14, flag(valid));
    } else if (id == 0xc0000006) {
        event->setType(2, 15);
        int valid = attributes()->m_aTTRAWVSYSTEMValid;
        event->writeInt32(attributes()->m_aTTRAWVSYSTEM);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aTTRAWVSYSTEMUpdate, name(), 15, flag(valid));
    } else if (id == 0xc0000007) {
        event->setType(2, 16);
        int valid = attributes()->m_aTTRAWVWARNINGValid;
        event->writeInt32(attributes()->m_aTTRAWVWARNING);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aTTRAWVWARNINGUpdate, name(), 16, flag(valid));
    } else if (id == 0xc0000010) {
        event->setType(2, 17);
        int valid = attributes()->m_aTTRHCASTEERINGWHEELVIBRATIONValid;
        event->writeBool(attributes()->m_aTTRHCASTEERINGWHEELVIBRATION);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aTTRHCASTEERINGWHEELVIBRATIONUpdate, name(), 17, flag(valid));
    } else if (id == 0xc0000011) {
        event->setType(2, 18);
        int valid = attributes()->m_aTTRHCASTEERINGWHEELINTERVENTIONValid;
        event->writeInt32(attributes()->m_aTTRHCASTEERINGWHEELINTERVENTION);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aTTRHCASTEERINGWHEELINTERVENTIONUpdate, name(), 18, flag(valid));
    } else if (id == 0xc0000012) {
        event->setType(2, 19);
        int valid = attributes()->m_aTTRMKECAPABILITIESValid;
        event->put(attributes()->m_aTTRMKECAPABILITIES);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aTTRMKECAPABILITIESUpdate, name(), 19, flag(valid));
    } else if (id == 0xc0000013) {
        event->setType(2, 20);
        int valid = attributes()->m_aTTRMKESYSTEMONOFFValid;
        event->writeBool(attributes()->m_aTTRMKESYSTEMONOFF);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aTTRMKESYSTEMONOFFUpdate, name(), 20, flag(valid));
    } else {
        trace.error(unknownEvent, name(), id);
        goto done;
    }
    if (!event)
        hbAssertFailed(1564, sourceFile);
    if (!send(event))
        hbAssertFailed(1566, sourceFile);
    return;
fail:
    if (lockStatus(&saLock) == -1)
        hbAssertFailed(1573, sourceFile);
done:
    if (event)
        event->destroy();
}
