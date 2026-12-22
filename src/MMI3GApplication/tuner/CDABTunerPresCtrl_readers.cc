/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CDABEnsembleC1Ev=0x0907605c _ZN12CDABEnsembleD1Ev=0x088adbfc _ZN11CDABServiceC1Ev=0x09076a28 _ZN11CDABServiceD1Ev=0x088af6c4 _ZN13CDABComponentC1Ev=0x09076118 _ZN13CDABComponentD1Ev=0x088adbfc _ZN15CDABDataServiceC1Ev=0x090762d0 _ZN15CDABDataServiceD1Ev=0x088af8b8 _ZN9CHBStringD1Ev=0x08077774 _ZN8CDABListIcEC1Ev=0x0835cd10 _ZN8CDABListIcED1Ev=0x0835cd58 _ZN8CDABListIcE6resizeEiRKc=0x0837d72c _ZN8CDABListIcE6appendERKc=0x0832bf24 _ZN8CDABListIcEixEi=0x0835cd80 _ZN8CDABListI12CDABEnsembleE6appendERKS0_=0x088b4f90 _ZN8CDABListI12CDABEnsembleE5clearEv=0x088b4dec _ZN8CDABListI11CDABServiceE6appendERKS0_=0x088b5858 _ZN8CDABListI11CDABServiceE5clearEv=0x088b56b0 _ZN8CDABListI13CDABComponentE6appendERKS0_=0x088b62ac _ZN8CDABListI13CDABComponentE5clearEv=0x088b6104 _ZN8CDABListI15CDABDataServiceE6appendERKS0_=0x088b7550 _ZN8CDABListI15CDABDataServiceE5clearEv=0x088b73a8 _ZN8CDABListI12CDABEnsembleEixEi=0x088b2da4 _ZN8CDABListI11CDABServiceEixEi=0x088b274c */

#include "CDABTunerPresCtrl.h"

extern const CHBTraceInfo traceReadPTYCodes __asm__("d_09d00694");
extern const char msgPTYCode[] __asm__("s_096953c4");
extern const CHBTraceInfo traceReadEnsembles __asm__("d_09d00610");
extern const char msgEnsemblesStored[] __asm__("s_096953dc");
extern const CHBTraceInfo traceReadServices __asm__("d_09d00604");
extern const char msgServicesStored[] __asm__("s_09695514");
extern const CHBTraceInfo traceReadComponents __asm__("d_09d005f8");
extern const char msgComponentsStored[] __asm__("s_09695694");
extern const CHBTraceInfo traceReadDataServices __asm__("d_09d005ec");
extern const char msgDataServicesStored[] __asm__("s_096958c8");

extern const CHBString emptyString __asm__("d_09a6b4c0");

CDABList<char> &readProgramTypes(CDABList<char> &programTypes, CHBInputStream &stream) __asm__("FUN_084454b8");

void CDABTunerPresCtrl::readPTYCodes(const CHBByteStream &stream, CDABList<char> &programTypes)
{
    CHBTrace trace(&traceReadPTYCodes);
    const char *data = stream.data();
    programTypes.resize(0, 0);
    for (unsigned i = 0; i < stream.size(); i++)
        programTypes.append((char)data[i]);
    if (!programTypes.count())
        programTypes.append(0);
    for (int i = 0; i < programTypes.count(); i++) {
        if (trace.isEnabled(64))
            trace.debug(msgPTYCode, i, programTypes[i]);
    }
}

void CDABTunerPresCtrl::readEnsemblesFromStream(CHBByteStream &stream)
{
    CHBTrace trace(&traceReadEnsembles);
    if (stream.remaining() > 0) {
        CDABList<CDABEnsemble> &list = CSPHDABTunerStub::getEnsembleList();
        CDABEnsemble ensemble;
        unsigned short id;
        unsigned char ecc;
        unsigned short labelMask;
        CHBString label;
        unsigned char count;
        stream >> count;
        list.clear();
        trace.info(msgEnsemblesStored, count);
        for (unsigned char i = 0; i < count; i++) {
            stream >> id;
            stream >> ecc;
            stream >> labelMask;
            stream >> label;
            ensemble.set(id, ecc, labelMask, label);
            list.append(ensemble);
            printEnsemble(i, ensemble);
        }
        sortEnsembleList();
        m_listUpdateTimer.start(500, 1);
    }
}

void CDABTunerPresCtrl::readServicesFromStream(CHBByteStream &stream)
{
    CHBTrace trace(&traceReadServices);
    if (stream.remaining() > 0) {
        CDABList<CDABService> &list = CSPHDABTunerStub::getServiceList();
        CDABService service;
        unsigned short ensembleId;
        unsigned char ecc;
        unsigned short labelMask;
        CHBString label;
        CDABList<char> programTypes;
        unsigned char count;
        unsigned sid;
        stream >> count;
        list.clear();
        trace.info(msgServicesStored, count);
        for (unsigned char i = 0; i < count; i++) {
            stream >> ensembleId;
            stream >> ecc;
            stream >> sid;
            stream >> labelMask;
            stream >> label;
            readProgramTypes(programTypes, stream);
            service.set(ensembleId, ecc, sid, labelMask, label, programTypes);
            list.append(service);
            printService(i, service);
        }
        sortServiceList();
        m_listUpdateTimer.start(500, 1);
    }
}

void CDABTunerPresCtrl::readComponentsFromStream(CHBByteStream &stream)
{
    CHBTrace trace(&traceReadComponents);
    if (stream.remaining() > 0) {
        CDABList<CDABComponent> &list = CSPHDABTunerStub::getComponentList();
        CDABComponent component;
        unsigned short ensembleId;
        unsigned char ecc;
        unsigned short scidi;
        unsigned short labelMask;
        CHBString label;
        unsigned char secondary;
        unsigned char count;
        unsigned sid;
        stream >> count;
        list.clear();
        trace.info(msgComponentsStored, count);
        for (unsigned char i = 0; i < count; i++) {
            stream >> ensembleId;
            stream >> ecc;
            stream >> sid;
            stream >> scidi;
            stream >> labelMask;
            stream >> label;
            stream >> secondary;
            component.set(ensembleId, ecc, sid, scidi, labelMask, label, secondary != 0);
            list.append(component);
        }
        sortComponentList();
        m_listUpdateTimer.start(500, 1);
    }
}

void CDABTunerPresCtrl::readDataServicesFromStream(CHBByteStream &stream)
{
    CHBTrace trace(&traceReadDataServices);
    if (stream.remaining() > 0) {
        CDABList<CDABDataService> &list = CSPHDABTunerStub::getDataServiceList();
        CDABDataService service;
        unsigned short ensembleId;
        unsigned char ecc;
        unsigned short scidi;
        unsigned short labelMask;
        CHBString label;
        unsigned short componentLabelMask;
        CHBString componentLabel;
        unsigned char count;
        unsigned sid;
        int type;
        stream >> count;
        list.clear();
        trace.info(msgDataServicesStored, count);
        for (unsigned char i = 0; i < count; i++) {
            stream >> ensembleId;
            stream >> ecc;
            stream >> sid;
            stream >> scidi;
            stream >> type;
            stream >> labelMask;
            stream >> label;
            stream >> componentLabelMask;
            stream >> componentLabel;
            service.set(ensembleId, ecc, sid, scidi, type, labelMask, componentLabelMask, label, componentLabel, emptyString, 0);
            list.append(service);
            printDataService(i, service);
        }
        sortDataServiceList();
        CSPHDABTunerStub::notify(0xc0000007);
    }
}
