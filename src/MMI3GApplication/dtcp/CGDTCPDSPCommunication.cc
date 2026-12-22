/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN13CHBByteBufferC1Ev=0x0807dd08 _ZN13CHBByteBufferC1ERKS_=0x0807d454 _ZN13CHBByteBufferD1Ev=0x0807d524 */
#include "CHBString.h"
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const CHBTraceInfo traceDSPComm __asm__("d_09cdc2cc");
extern const char fileDSPComm[] __asm__("s_0951aa94");
extern const char msgSetState[] __asm__("s_0951aadc");
extern const char msgInfoSeed[] __asm__("s_0951ab30");
extern const char msgInfoSeedSize[] __asm__("s_0951ab6c");
extern const char msgInfoSRMList[] __asm__("s_0951abdc");
extern const char msgInfoSRMListSize[] __asm__("s_0951ac1c");
extern const char msgDataChangeInfo[] __asm__("s_0951ad54");
extern const char msgDataChangeInfoEmpty[] __asm__("s_0951ad9c");
extern const char msgGetDTCPParams[] __asm__("s_0951add8");
extern const char msgSetupParamsChanged[] __asm__("s_0951ae00");
extern const char msgProcEmptyGenData[] __asm__("s_0951ae40");

class CHBByteBuffer {
public:
    CHBByteBuffer();
    CHBByteBuffer(const CHBByteBuffer &b);
    ~CHBByteBuffer();
    CHBString &toString(CHBString &s) const __asm__("FUN_0807d6fc");
    int size() const { return m_size; }

private:
    int m_0[4];
    int m_size;
    int m_20;
};

class CDTCPPersistentData {
public:
    char m_0[24];
    CHBByteBuffer m_certificates;
    CHBByteBuffer m_seed;
    CHBByteBuffer m_srmList;
    void storeSeed(const CHBByteBuffer &b) __asm__("FUN_08441c50");
    void storeSRMList(const CHBByteBuffer &b) __asm__("FUN_08441bbc");
    void storeCertificates(const CHBByteBuffer &b) __asm__("FUN_08441ce4");
};

class CDTCPPersistence {
public:
    CDTCPPersistentData &data() __asm__("FUN_08440878");

private:
    char m_0[200];
};

class CDTCPParamsClient {
public:
    int getDataChangeInfo() __asm__("FUN_084409b4");
    void getDTCPParams() __asm__("FUN_08440980");

private:
    char m_0[28];
};

#pragma interface

class CDTCPStateListener {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void setState(const int &state);
    void notifyState(const int &state) { setState(state); }

private:
    char m_4[116];
};

class CGDTCPDSPCommunication {
public:
    void setState() __asm__("FUN_08440d00");
    void infoSeed(const CHBByteBuffer &seed) __asm__("FUN_08440dec");
    void infoSRMList(const CHBByteBuffer &list) __asm__("FUN_08440f24");
    void transferCertificatesAndKeys(CHBByteBuffer b) __asm__("FUN_084410cc");
    void transferSRMList(CHBByteBuffer b) __asm__("FUN_08441180");
    void transferSeed(CHBByteBuffer b) __asm__("FUN_0844122c");
    void transferPersistentData() __asm__("FUN_084412d4");
    void responseGetDataChangeInfo(int changed) __asm__("FUN_084413a4");
    void responseGetDTCPParams(const CHBByteBuffer &seed, const CHBByteBuffer &srmList, const CHBByteBuffer &certificates)
        __asm__("FUN_0844147c");
    int isPersistentDataValid() __asm__("FUN_084415a0");
    void onSetupParamsChanged() __asm__("FUN_08441648");
    void procEmptyGenData() __asm__("FUN_084416ec");
    void clearPersistentData() __asm__("FUN_08441780");

private:
    char m_0[32];
    CDTCPParamsClient m_params;
    CDTCPStateListener m_stateListener;
    CDTCPPersistence m_persistence;
    char m_1[40];
    int m_engKeys;
    int m_424;
    int m_428;
    int m_432;
    int m_persistency;
    int m_requestState;
};

void CGDTCPDSPCommunication::setState()
{
    CHBTrace trace(&traceDSPComm);
    trace.info(msgSetState, m_engKeys);
    if (m_424 && m_428 && m_432) {
        if (m_engKeys)
            m_stateListener.notifyState(1);
        else
            m_stateListener.notifyState(2);
    }
}

void CGDTCPDSPCommunication::infoSeed(const CHBByteBuffer &seed)
{
    CHBTrace trace(&traceDSPComm);
    trace.info(msgInfoSeed);
    if (seed.size() == 20) {
        m_persistence.data().storeSeed(CHBByteBuffer(seed));
    } else if (trace.isEnabled(8)) {
        CHBString s;
        seed.toString(s);
        trace.warning(msgInfoSeedSize, seed.size(), s.c_str());
    }
}

void CGDTCPDSPCommunication::infoSRMList(const CHBByteBuffer &list)
{
    CHBTrace trace(&traceDSPComm);
    trace.info(msgInfoSRMList);
    if (list.size() == 1024) {
        m_persistence.data().storeSRMList(CHBByteBuffer(list));
    } else if (trace.isEnabled(8)) {
        CHBString s;
        list.toString(s);
        trace.warning(msgInfoSRMListSize, list.size(), s.c_str());
    }
}

void CGDTCPDSPCommunication::transferPersistentData()
{
    CHBByteBuffer seed(m_persistence.data().m_seed);
    CHBByteBuffer srmList(m_persistence.data().m_srmList);
    CHBByteBuffer certificates(m_persistence.data().m_certificates);
    transferSeed(seed);
    transferSRMList(srmList);
    transferCertificatesAndKeys(certificates);
}

void CGDTCPDSPCommunication::responseGetDataChangeInfo(int changed)
{
    CHBTrace trace(&traceDSPComm);
    trace.info(msgDataChangeInfo, changed, m_persistency);
    if (m_requestState)
        hbAssertFailed(73, fileDSPComm);
    if (changed) {
        m_requestState = 1;
        m_params.getDataChangeInfo();
    } else {
        m_requestState = 2;
        if (m_persistency == 1) {
            transferPersistentData();
        } else if (m_persistency == 2) {
            trace.info(msgDataChangeInfoEmpty);
            m_params.getDataChangeInfo();
        }
    }
    if (!m_requestState)
        hbAssertFailed(102, fileDSPComm);
}

void CGDTCPDSPCommunication::responseGetDTCPParams(const CHBByteBuffer &seed, const CHBByteBuffer &srmList,
                                                   const CHBByteBuffer &certificates)
{
    CHBTrace trace(&traceDSPComm);
    trace.info(msgGetDTCPParams);
    m_persistence.data().storeSeed(CHBByteBuffer(seed));
    m_persistence.data().storeSRMList(CHBByteBuffer(srmList));
    m_persistence.data().storeCertificates(CHBByteBuffer(certificates));
    transferSeed(seed);
    transferSRMList(srmList);
    transferCertificatesAndKeys(certificates);
    m_params.getDTCPParams();
}

int CGDTCPDSPCommunication::isPersistentDataValid()
{
    int valid = 0;
    CHBByteBuffer seed(m_persistence.data().m_seed);
    CHBByteBuffer srmList(m_persistence.data().m_srmList);
    CHBByteBuffer certificates(m_persistence.data().m_certificates);
    if (seed.size() == 20 && srmList.size() == 1024 && certificates.size() == 148)
        valid = 1;
    return valid;
}

void CGDTCPDSPCommunication::onSetupParamsChanged()
{
    CHBTrace trace(&traceDSPComm);
    trace.warning(msgSetupParamsChanged);
    if (m_requestState == 2 && m_persistency == 0) {
        if (isPersistentDataValid())
            transferPersistentData();
        else
            m_params.getDataChangeInfo();
    }
    if (isPersistentDataValid())
        m_persistency = 1;
    else
        m_persistency = 2;
}

void CGDTCPDSPCommunication::procEmptyGenData()
{
    CHBTrace trace(&traceDSPComm);
    trace.warning(msgProcEmptyGenData);
    if (m_requestState == 2 && m_persistency == 0)
        m_params.getDataChangeInfo();
    m_persistency = 2;
}

void CGDTCPDSPCommunication::clearPersistentData()
{
    CHBByteBuffer seed;
    CHBByteBuffer srmList;
    CHBByteBuffer certificates;
    m_persistence.data().storeSeed(CHBByteBuffer(seed));
    m_persistence.data().storeSRMList(CHBByteBuffer(srmList));
    m_persistence.data().storeCertificates(CHBByteBuffer(certificates));
}
