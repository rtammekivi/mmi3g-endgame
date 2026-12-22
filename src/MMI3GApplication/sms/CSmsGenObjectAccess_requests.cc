/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN11CStringListC1Ev=0x080642b0 _ZN11CStringListD1Ev=0x0804d4b0 _ZThn8_N19CSmsGenObjectAccess16operationAbortedEv=0x0896a8c4 _ZThn8_N19CSmsGenObjectAccess17processNextDeviceEv=0x0896abe0 _ZThn8_N19CSmsGenObjectAccess17processNextObjectEv=0x0896ac60 _ZThn8_N19CSmsGenObjectAccess12deleteObjectEv=0x0896ad48 _ZThn8_N19CSmsGenObjectAccess11storeDeviceERKi=0x0896adc0 _ZThn8_N19CSmsGenObjectAccess10readObjectEv=0x0896ae34 _ZThn8_N19CSmsGenObjectAccess12createObjectEv=0x0896aeac _ZThn8_N19CSmsGenObjectAccess13storeObjectIdERKi=0x0896af68 _ZThn8_N19CSmsGenObjectAccess17requestObjectTypeERK7CIdList=0x0896b28c _ZThn8_N19CSmsGenObjectAccess19requestComplexTypesEv=0x0896b6d4 _ZThn8_N19CSmsGenObjectAccess14requestObjectsEv=0x0896b764 _ZThn8_N19CSmsGenObjectAccess12modifyObjectEv=0x0896beb8 */
#include "CSmsGenObjectAccess.h"

extern const CHBTraceInfo traceCreateData __asm__("d_09d059d0");
extern const CHBTraceInfo traceModifyData __asm__("d_09d059c4");
extern const CHBTraceInfo traceOperationAborted __asm__("d_09d05928");
extern const CHBTraceInfo traceOperationFinished __asm__("d_09d0591c");
extern const CHBTraceInfo traceProcessNextDevice __asm__("d_09d059f4");
extern const CHBTraceInfo traceProcessNextObject __asm__("d_09d059e8");
extern const CHBTraceInfo traceDeleteObject __asm__("d_09d059ac");
extern const CHBTraceInfo traceStoreDevice __asm__("d_09d059a0");
extern const CHBTraceInfo traceReadObject __asm__("d_09d05988");
extern const CHBTraceInfo traceCreateObject __asm__("d_09d0597c");
extern const CHBTraceInfo traceStoreObjectId __asm__("d_09d05970");
extern const CHBTraceInfo traceRequestObjectType __asm__("d_09d05a3c");
extern const CHBTraceInfo traceRequestComplexTypes __asm__("d_09d05a6c");
extern const CHBTraceInfo traceRequestObjects __asm__("d_09d05a84");
extern const CHBTraceInfo traceRetrieveData __asm__("d_09d05a00");
extern const CHBTraceInfo traceModifyObject __asm__("d_09d05964");
extern const char sText[] __asm__("s_096ee2c4");
extern const char sRetrieveSMSDataIllegalFunctionCall[] __asm__("s_096ee2e4");
extern const char sResetToIdle[] __asm__("s_096ee30c");
extern const char sParameterDevIDIsNull[] __asm__("s_096ee324");
extern const char sText2[] __asm__("s_096ee31c");
extern const char sNot[] __asm__("s_096ee320");
extern const char sParameterMessageIsNull[] __asm__("s_096ee340");
extern const char sFsmState[] __asm__("s_096ee360");
extern const char sCurrentOperationAbortedGoingToIdle[] __asm__("s_096ee384");
extern const char sProcessingNxtDev[] __asm__("s_096ee47c");
extern const char sNoDeviceLeft[] __asm__("s_096ee490");
extern const char sProcessingNxtObj[] __asm__("s_096ee4a0");
extern const char sAllObjProcessed[] __asm__("s_096ee4b4");
extern const char sAccessToNonInitializedPtrMMessage[] __asm__("s_096ee4c8");
extern const char sAccessToNonInitializedPtrMDevID[] __asm__("s_096ee4f0");
extern const char sReadOutObjectTypeForId[] __asm__("s_096ee518");
extern const char sPidVectorShouldNotBeEmpty[] __asm__("s_096ee538");
extern const char sGetCpmlxFor[] __asm__("s_096ee664");
extern const char sRetrieveSmsForDevice[] __asm__("s_096ee71c");
extern const char sParameterStorageBufferIsNull[] __asm__("s_096ee738");
extern const char sMemberMStorageIsNull[] __asm__("s_096ee75c");
extern const char sFormat[] __asm__("s_096ee660");

int CSmsGenObjectAccess::createData(int *device, CSmsObject *message)
{
    CHBTrace trace(&traceCreateData);
    int valid = device != 0 && message != 0;
    if (valid) {
        m_device = device;
        m_message = message;
        m_fsm.requestCreate();
    } else {
        trace.error(sText);
        trace.error(sRetrieveSMSDataIllegalFunctionCall);
        trace.error(sResetToIdle);
        trace.error(sParameterDevIDIsNull, device == 0 ? sText2 : sNot);
        trace.error(sParameterMessageIsNull, message == 0 ? sText2 : sNot);
        trace.error(sFsmState, m_fsm.stateName());
        trace.error(sText);
        m_fsm.abort();
    }
    return valid;
}

int CSmsGenObjectAccess::modifyData(int *device, CSmsObject *message)
{
    CHBTrace trace(&traceModifyData);
    int valid = device != 0 && message != 0;
    if (valid) {
        m_device = device;
        m_message = message;
        m_fsm.requestModify();
    } else {
        trace.error(sText);
        trace.error(sRetrieveSMSDataIllegalFunctionCall);
        trace.error(sResetToIdle);
        trace.error(sParameterDevIDIsNull, device == 0 ? sText2 : sNot);
        trace.error(sParameterMessageIsNull, message == 0 ? sText2 : sNot);
        trace.error(sFsmState, m_fsm.stateName());
        trace.error(sText);
        m_fsm.abort();
    }
    return valid;
}

void CSmsGenObjectAccess::operationAborted()
{
    CHBTrace trace(&traceOperationAborted);
    trace.info(sCurrentOperationAbortedGoingToIdle);
    m_storage = 0;
    m_device = 0;
    m_message = 0;
}

void CSmsGenObjectAccess::operationFinished()
{
    CHBTrace trace(&traceOperationFinished);
    m_storage = 0;
    m_device = 0;
    m_message = 0;
}

void CSmsGenObjectAccess::processNextDevice()
{
    CHBTrace trace(&traceProcessNextDevice);
    if (m_devices.count() > 0) {
        trace.info(sProcessingNxtDev);
        m_fsm.next(4);
    } else {
        trace.info(sNoDeviceLeft);
        m_fsm.next(0);
    }
}

void CSmsGenObjectAccess::processNextObject()
{
    CHBTrace trace(&traceProcessNextObject);
    if (m_objects.count() > 0) {
        trace.info(sProcessingNxtObj);
        m_fsm.next(3);
    } else {
        trace.info(sAllObjProcessed);
        m_devices.removeLast();
        m_fsm.next(5);
    }
}

void CSmsGenObjectAccess::deleteObject()
{
    CHBTrace trace(&traceDeleteObject);
    if (m_message == 0) {
        trace.error(sAccessToNonInitializedPtrMMessage);
        m_fsm.next(2);
    } else {
        CSGObjectAccessDeviceClientBase::requestDelete(m_message->m_objectId);
    }
}

void CSmsGenObjectAccess::storeDevice(const int &device)
{
    CHBTrace trace(&traceStoreDevice);
    if (m_device == 0) {
        trace.error(sAccessToNonInitializedPtrMDevID);
        m_fsm.next(2);
    } else {
        *m_device = device;
    }
}

void CSmsGenObjectAccess::readObject()
{
    CHBTrace trace(&traceReadObject);
    if (m_message == 0) {
        trace.error(sAccessToNonInitializedPtrMMessage);
        m_fsm.next(2);
    } else {
        CSGObjectAccessDeviceClientBase::requestComplexTypes(m_message->m_objectId);
    }
}

void CSmsGenObjectAccess::createObject()
{
    CHBTrace trace(&traceCreateObject);
    if (m_device == 0) {
        trace.error(sAccessToNonInitializedPtrMDevID);
        m_fsm.next(2);
    } else {
        CSGObjectAccessDeviceClientBase::requestCreate(*m_device, m_fsm.objectType(), sText2, 0);
    }
}

void CSmsGenObjectAccess::storeObjectId(const int &object)
{
    CHBTrace trace(&traceStoreObjectId);
    if (m_message == 0) {
        trace.error(sAccessToNonInitializedPtrMMessage);
        m_fsm.next(2);
    } else {
        m_message->m_objectId = object;
    }
}

void CSmsGenObjectAccess::requestObjectType(const CIdList &types)
{
    CHBTrace trace(&traceRequestObjectType);
    m_devices = types;
    if (types.count() > 0) {
        if (trace.isEnabled(64))
            trace.debug(sReadOutObjectTypeForId, types.first());
        CSGObjectAccessDeviceClientBase::requestObjectType(types.first());
    } else {
        trace.error(sPidVectorShouldNotBeEmpty);
        m_fsm.next(2);
    }
}

void CSmsGenObjectAccess::requestComplexTypes()
{
    CHBTrace trace(&traceRequestComplexTypes);
    if (trace.isEnabled(64))
        trace.debug(sGetCpmlxFor, m_objects.last());
    CSGObjectAccessDeviceClientBase::requestComplexTypes(m_objects.last());
}

void CSmsGenObjectAccess::requestObjects()
{
    CHBTrace trace(&traceRequestObjects);
    CSGObjectAccessDeviceClientBase::requestObjects(m_devices.last(), m_fsm.objectType());
}

int CSmsGenObjectAccess::retrieveData(CSmsStorageBuffer *storage)
{
    CHBTrace trace(&traceRetrieveData);
    int valid = storage != 0 && m_storage == 0;
    if (valid) {
        m_devices.resize(0, 0);
        m_storage = storage;
        for (int i = 0; i < m_storage->count(); ++i) {
            trace.info(sRetrieveSmsForDevice, (*m_storage)[i].m_device);
            m_devices.append((*m_storage)[i].m_device);
        }
        m_fsm.requestRetrieve();
    } else {
        trace.error(sText);
        trace.error(sRetrieveSMSDataIllegalFunctionCall);
        trace.error(sResetToIdle);
        trace.error(sParameterStorageBufferIsNull, storage == 0 ? sText2 : sNot);
        trace.error(sMemberMStorageIsNull, m_storage == 0 ? sText2 : sNot);
        trace.error(sFsmState, m_fsm.stateName());
        trace.error(sText);
        m_fsm.abort();
    }
    return valid;
}

void CSmsGenObjectAccess::modifyObject()
{
    CHBTrace trace(&traceModifyObject);
    CStringList values;
    CHBString text;
    if (m_message == 0) {
        trace.error(sAccessToNonInitializedPtrMMessage);
        m_fsm.next(2);
    } else {
        text.format(sFormat, m_message->m_index);
        values.append(text);
        text = CHBString();
        text.format(sFormat, m_message->m_status);
        values.append(text);
        values.append(m_message->m_number);
        CSGObjectAccessDeviceClientBase::requestModify(m_message->m_objectId, m_fsm.complexType(), values);
    }
}
