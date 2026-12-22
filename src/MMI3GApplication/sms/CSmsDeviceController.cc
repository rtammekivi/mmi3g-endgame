/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _Znaj=0x0807e760 _ZdaPv=0x0807e79c __movstrSI12_i4=0x0804d180 _ZN15CEncodedPduListC1Ev=0x08967d3c _ZN15CEncodedPduListD1Ev=0x08967d52 _ZN21CSubmitMessageEncoderC1ERK17CSmsSubmitMessage=0x08967b5c _ZN16CDeviceSmsClientC1EP20CSmsDeviceControllerPKc=0x0896fb60 _ZN19CSmsGenObjectAccessC1Ev=0x0896b190 _ZN16CSmsJobSchedulerC1EP20CSmsDeviceController=0x089701cc _ZN16CSmsJobSchedulerD1Ev=0x089677a4 _ZN12CSmsPcGenFSMC1EP16CSmsJobScheduler=0x089767cc _ZN12CSmsPcGenFSMD1Ev=0x08976750 _ZTV20CSmsDeviceController=0x096ed44c _ZN20CSmsDeviceControllerC1EP18CSmsDeviceListenerR11CStringListP19CSmsGenObjectAccess=0x089681d0 _ZN20CSmsDeviceControllerD1Ev=0x089677c4 _ZN20CSmsDeviceControllerD0Ev=0x08967878 _ZN11CSmsSendJobC1EiP18CSmsDeviceListenerRK10CSmsObjectRKii=0x0896d784 _ZN16CSmsBatchSendJobC1EiP18CSmsDeviceListenerRK11CSmsJobList=0x0896c874 _ZN11CSmsJobListC1Ev=0x08967e40 _ZN11CSmsJobListD1Ev=0x08967e58 _ZN14CSmsObjectListC1Ev=0x08962d18 _ZN14CSmsObjectListD1Ev=0x08962d38 _ZN11CSmsAddressC1ERK9CHBString=0x08f7d1cc _ZN17CSmsSubmitMessageD2Ev=0x08f78a5c _ZN17CSmsSubmitMessageC1ERKS_=0x08967b5c _ZN10CSubmitPduC1ERK17CSmsSubmitMessage=0x08f77a7c _ZN10CSubmitPduD1Ev=0x08f77b60 _ZN7CIdListC1Ev=0x08099b5c _ZN7CIdListD1Ev=0x080728e0 _ZN10CSmsObjectC1Ev=0x08962030 _ZN12CStorageListC1Ev=0x084a2b38 _ZN12CStorageListD1Ev=0x084a2bac _ZN17CSmsSubmitMessageD1Ev=0x08f78a5c _ZN11CSmsAddressD1Ev=0x08f7cf68 */
#include "CSmsDeviceController.h"

extern const CHBTraceInfo traceDeviceController __asm__("d_09d0586c");
extern const CHBTraceInfo traceAddJob __asm__("d_09d0580c");
extern const CHBTraceInfo traceStoreText __asm__("d_09d0583c");
extern const CHBTraceInfo traceSendPdu __asm__("d_09d05824");
extern const CHBTraceInfo traceSendText __asm__("d_09d05830");
extern const CHBTraceInfo traceSendPdus __asm__("d_09d05824");
extern const CHBTraceInfo traceSetController __asm__("d_09d05c64");
extern const char sNoRoleListAvailable[] __asm__("s_096ed590");
extern const char sAddJobWithoutTrigger[] __asm__("s_096ed4a4");
extern const char sAddJobWithTrigger[] __asm__("s_096ed4bc");
extern const char sWriteTextSMNumberTextStorage[] __asm__("s_096ed4d4");
extern const char sSendTextSMNumberTextStorage[] __asm__("s_096ed5a8");
extern const char sRefernceUInt8UInt16Random[] __asm__("s_096ed5d4");
extern const char sSendConcatCon8RefIndex[] __asm__("s_096ed5fc");
extern const char sSendConcatCon16RefIndex[] __asm__("s_096ed620");
extern const char sSendTextSm[] __asm__("s_096ed648");
extern const char sTryingToSetSmsControllerTwiceIgnore[] __asm__("s_096efd64");
extern const char sTryingToSetZeroReferenceForSmsController[] __asm__("s_096efd90");

extern "C" long clock(void) __asm__("FUN_0804cccc");
extern "C" void srand(unsigned seed) __asm__("FUN_0804b8e4");
extern "C" int rand(void) __asm__("FUN_0804ae9c");

CSmsDeviceController::CSmsDeviceController(CSmsDeviceListener *listener, CStringList &roles,
                                           CSmsGenObjectAccess *access)
    : m_clients(0), m_defaultClient(0), m_clientCount(0), m_access(access), m_ownsAccess(0), m_scheduler(this), m_fsm(&m_scheduler), m_listener(listener), m_device(0)
{
    CHBTrace trace(&traceDeviceController);
    if (roles.count() > 0) {
        m_clientCount = roles.count();
        m_clients = new CDeviceSmsClient *[roles.count()];
        for (int i = 0; i < roles.count(); ++i)
            m_clients[i] = new CDeviceSmsClient(this, roles[i].c_str());
    } else {
        trace.error(sNoRoleListAvailable);
    }
    if (!m_access) {
        m_access = new CSmsGenObjectAccess;
        m_ownsAccess = 1;
    }
    m_access->setController(this);
    m_fsm.reset();
    m_objects.resize(0, 0);
    m_storages.resize(0, 0);
}

CSmsDeviceController::~CSmsDeviceController()
{
    if (m_clients) {
        for (unsigned i = 0; i < m_clientCount; ++i) {
            m_defaultClient = 0;
            delete m_clients[i];
        }
        delete[] m_clients;
        m_clients = 0;
    }
    if (m_ownsAccess)
        ::operator delete(m_access);
}

void CSmsDeviceController::addJob(CSmsJob *job)
{
    CHBTrace trace(&traceAddJob);
    if (device()) {
        trace.info(sAddJobWithoutTrigger);
        m_scheduler.addJob(job);
    } else {
        trace.info(sAddJobWithTrigger);
        m_fsm.addJob(job);
    }
}

int CSmsDeviceController::storeText(int request, const CHBString &number, const CHBString &text, int storage)
{
    CHBTrace trace(&traceStoreText);
    CSmsSubmitMessage message(m_listener->submitMessage());
    CSubmitPdu pdu(message);
    CSmsObject object;
    if (trace.isEnabled(64))
        trace.debug(sWriteTextSMNumberTextStorage, number.c_str(), text.c_str(), storage);
    int valid = pdu.setDestination(CSmsAddress(number)) == 0;
    if (valid)
        valid = pdu.setText(text) == 0;
    if (valid)
        valid = pdu.encode(object.m_number) == 0;
    if (valid) {
        object.m_status = 2;
        object.m_index = 0;
        object.m_objectId = 0;
        storePdu(request, object, storage);
    }
    return valid;
}

CEncodedPdu *CEncodedPduList::removeFirst()
{
    CEncodedPdu *first = 0;
    if (m_count > 0) {
        first = m_first;
        m_first = first->next();
        if (m_first == 0)
            m_last = 0;
        --m_count;
        first->setNext(0);
    }
    return first;
}

void CSmsDeviceController::sendPdu(int request, const CSmsObject &object, int store, int mode)
{
    CHBTrace trace(&traceSendPdu);
    CSmsDeviceListener *target = listener();
    CSmsJob *job = new CSmsSendJob(request, target, object, mode, store);
    addJob(job);
}

int CSmsDeviceController::sendText(int request, const CHBString &number, const CHBString &text, int store, int mode)
{
    CHBTrace trace(&traceSendText);
    int valid = 1;
    CSubmitMessageEncoder message(m_listener->submitMessage());
    CEncodedPduList pdus;
    CSmsObjectList objects;
    CSmsObject object;
    if (trace.isEnabled(64))
        trace.debug(sSendTextSMNumberTextStorage, number.c_str(), text.c_str(), mode);
    pdus = message.encode(text, CSmsAddress(number));
    srand(clock());
    unsigned short reference = rand();
    unsigned char shortReference = reference;
    while (valid && pdus.count() > 0) {
        CEncodedPdu *pdu = pdus.removeFirst();
        CSmsConcatHeader8 header;
        CSmsConcatHeader16 longHeader;
        if (trace.isEnabled(64))
            trace.debug(sRefernceUInt8UInt16Random, shortReference, reference, rand());
        if (pdu->concatHeader(header) == 0) {
            header.m_reference = shortReference;
            pdu->setConcatHeader(header);
            trace.info(sSendConcatCon8RefIndex, header.m_reference, header.m_part);
        } else if (pdu->longConcatHeader(longHeader) == 0) {
            longHeader.m_reference = reference;
            pdu->setLongConcatHeader(longHeader);
            trace.info(sSendConcatCon16RefIndex, longHeader.m_reference, longHeader.m_part);
        } else {
            trace.info(sSendTextSm);
        }
        valid = pdu->encode(object.m_number) == 0;
        if (valid) {
            object.m_status = 3;
            object.m_index = 0;
            object.m_objectId = 0;
            objects.append(object);
        }
        delete pdu;
    }
    if (valid)
        sendPdus(request, objects, store, mode);
    return valid;
}

void CSmsDeviceController::sendPdus(int request, const CSmsObjectList &objects, int store, int mode)
{
    CHBTrace trace(&traceSendPdus);
    CSmsJobList jobs;
    if (objects.count() > 1) {
        for (int i = 0; i < objects.count(); ++i) {
            CSmsDeviceListener *target = listener();
            const CSmsObject &object = objects.at(i);
            CSmsJob *job = new CSmsSendJob(request, target, object, mode, store);
            jobs.append(job);
        }
        CSmsDeviceListener *target = listener();
        CSmsJob *batch = new CSmsBatchSendJob(request, target, jobs);
        addJob(batch);
    } else {
        sendPdu(request, objects.first(), store, mode);
    }
}

void CSmsGenObjectAccess::setController(CSmsDeviceController *controller)
{
    CHBTrace trace(&traceSetController);
    if (m_controller) {
        trace.error(sTryingToSetSmsControllerTwiceIgnore);
    } else if (!controller) {
        trace.error(sTryingToSetZeroReferenceForSmsController);
    } else {
        m_controller = controller;
    }
}
