/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN7CIdListC1Ev=0x08099b5c _ZN7CIdListD1Ev=0x080728e0 _ZN10CSmsObjectC1Ev=0x08962030 sscanf=0x0804b4d8 _ZN19CSmsGenObjectAccessC1Ev=0x0896b190 _ZTV19CSmsGenObjectAccess=0x096edf88 _ZN17CSmsStorageAccessC2Ev=0x0896ebc4 _ZN18CSmsGenOAIfActionsC2Ev=0x08973af8 _ZN31CSGObjectAccessDeviceClientBaseC2EPv=0x08fdb13c _ZN14CSmsGenOAIfFSMC1EP18CSmsGenOAIfActions=0x08973e24 _ZThn16_N19CSmsGenObjectAccess11responseGetERKiRK7CIdListRK11CRecordList=0x0896aab8 _ZThn16_N19CSmsGenObjectAccess14responseGetAllERKiRK7CIdListRK11CRecordList=0x0896ab4c _ZThn16_N19CSmsGenObjectAccess14responseModifyERKiS1_=0x0896b014 _ZThn16_N19CSmsGenObjectAccess14responseDeleteERKiS1_=0x0896b0a0 _ZThn16_N19CSmsGenObjectAccess20responseComplexTypesERKiRK7CIdListRK11CStringList=0x0896b34c _ZThn8_N19CSmsGenObjectAccess12storeMessageERKiRK7CIdListRK11CRecordList=0x0896b4d4 _ZThn16_N19CSmsGenObjectAccess18responseObjectTypeERKiRK9CHBString=0x0896b7d4 _ZThn16_N19CSmsGenObjectAccess15responseObjectsERKiRK7CIdList=0x0896b8f8 _ZThn16_N19CSmsGenObjectAccess19responseObjectTypesERKiRK7CIdList=0x0896b9e4 _ZThn8_N19CSmsGenObjectAccess11storeObjectERKiRK7CIdListRK11CRecordList=0x0896bc38 */
#include "CSmsGenObjectAccess.h"

extern const CHBTraceInfo traceCtor __asm__("d_09d05aa8");
extern void *sObjectAccessContext __asm__("d_09a50444");
extern const CHBTraceInfo traceResponseGet __asm__("d_09d05a0c");
extern const CHBTraceInfo traceResponseGetAll __asm__("d_09d05a60");
extern const CHBTraceInfo traceResponseModify __asm__("d_09d0594c");
extern const CHBTraceInfo traceResponseDelete __asm__("d_09d05940");
extern const CHBTraceInfo traceResponseComplexTypes __asm__("d_09d05a30");
extern const CHBTraceInfo traceStoreMessage __asm__("d_09d05994");
extern const CHBTraceInfo traceResponseObjectType __asm__("d_09d05a24");
extern const CHBTraceInfo traceResponseObjects __asm__("d_09d05a78");
extern const CHBTraceInfo traceResponseObjectTypes __asm__("d_09d05a18");
extern const CHBTraceInfo traceStoreObject __asm__("d_09d059b8");
extern const char sObjectGetRequestFailed[] __asm__("s_096ee438");
extern const char sObjectAccessRequestFailed[] __asm__("s_096ee458");
extern const char sTestingCmplxType[] __asm__("s_096ee558");
extern const char sSmsItem[] __asm__("s_096ee570");
extern const char sMatchingPidFound[] __asm__("s_096ee57c");
extern const char sNoComplexTypePidFoundAbort[] __asm__("s_096ee594");
extern const char sErrorExecutingCmplxTypeGetAll[] __asm__("s_096ee5b8");
extern const char sSmsObjectShouldHaveExactlyOneItem[] __asm__("s_096ee5e0");
extern const char sComplexTypeDoesNotMatch[] __asm__("s_096ee60c");
extern const char sAccessToNonInitializedPtrMMessage[] __asm__("s_096ee4c8");
extern const char sGotCmplxId[] __asm__("s_096ee628");
extern const char sNrElems[] __asm__("s_096ee638");
extern const char sIndex[] __asm__("s_096ee648");
extern const char sStatus[] __asm__("s_096ee654");
extern const char sFormat[] __asm__("s_096ee660");
extern const char sSms[] __asm__("s_096ee678");
extern const char sGotObjectTypeForIdMatch[] __asm__("s_096ee67c");
extern const char sErrorExecutingObjectTypeGet[] __asm__("s_096ee6a4");
extern const char sGotObjectID[] __asm__("s_096ee6c8");
extern const char sGotObjectTypeID[] __asm__("s_096ee6dc");
extern const char sErrorExecutingObjectTypeGetIDs[] __asm__("s_096ee6f4");
extern const char sAccessToNonInitializedPtrMStorage[] __asm__("s_096ee778");
extern const char sDataForDeviceWasNotRequested[] __asm__("s_096ee7a0");
extern "C" int sscanf(const char *text, const char *format, ...) __asm__("FUN_0804b4d8");

CSmsGenObjectAccess::CSmsGenObjectAccess()
    : CSGObjectAccessDeviceClientBase(sObjectAccessContext),
      m_fsm(this),
      m_storage(0),
      m_device(0),
      m_message(0)
{
    CHBTrace trace(&traceCtor);
    request(0xc0000000, true);
    m_fsm.init();
}

void CSmsGenObjectAccess::responseGet(const int &error, const CIdList &types, const CRecordList &records)
{
    CHBTrace trace(&traceResponseGet);
    int valid = 1;
    if (error != 0) {
        valid = 0;
        trace.error(sObjectGetRequestFailed, error);
    }
    if (valid)
        m_fsm.responseGet(types, records);
    else
        m_fsm.abort();
}

void CSmsGenObjectAccess::responseGetAll(const int &error, const CIdList &types, const CRecordList &records)
{
    CHBTrace trace(&traceResponseGetAll);
    int valid = 1;
    if (error != 0) {
        valid = 0;
        trace.error(sObjectAccessRequestFailed, error);
    }
    if (!valid)
        m_fsm.abort();
    else
        m_fsm.responseGetAll(error, types, records);
}

void CSmsGenObjectAccess::responseModify(const int &error, const int &object)
{
    CHBTrace trace(&traceResponseModify);
    int valid = 1;
    if (error != 0) {
        valid = 0;
        trace.error(sObjectAccessRequestFailed, error);
    }
    if (!valid)
        m_fsm.abort();
    else
        m_fsm.responseModify(object);
}

void CSmsGenObjectAccess::responseDelete(const int &error, const int &object)
{
    CHBTrace trace(&traceResponseDelete);
    int valid = 1;
    if (error != 0) {
        valid = 0;
        trace.error(sObjectAccessRequestFailed, error);
    }
    if (!valid)
        m_fsm.abort();
    else
        m_fsm.responseDelete(object);
}

void CSmsGenObjectAccess::responseComplexTypes(const int &error, const CIdList &types, const CStringList &names)
{
    CHBTrace trace(&traceResponseComplexTypes);
    if (error == 0) {
        int i = 0;
        int found = 0;
        for (; i < names.count(); ++i) {
            if (trace.isEnabled(64))
                trace.debug(sTestingCmplxType, names[i].c_str());
            found = names[i] == sSmsItem;
            if (found)
                break;
        }
        if (found) {
            trace.info(sMatchingPidFound, types[i]);
            m_fsm.setComplexType(types[i]);
            m_fsm.complexTypeFound();
        } else {
            trace.error(sNoComplexTypePidFoundAbort);
            m_fsm.abort();
        }
    } else {
        trace.error(sErrorExecutingCmplxTypeGetAll, error);
        m_fsm.abort();
    }
}

void CSmsGenObjectAccess::storeMessage(const int &error, const CIdList &types, const CRecordList &records)
{
    CHBTrace trace(&traceStoreMessage);
    int valid = 1;
    if (records.count() != 1) {
        trace.error(sSmsObjectShouldHaveExactlyOneItem);
        valid = 0;
    } else if (types[0] != m_fsm.complexType()) {
        trace.error(sComplexTypeDoesNotMatch);
        valid = 0;
    }
    if (m_message == 0) {
        trace.error(sAccessToNonInitializedPtrMMessage);
        valid = 0;
    }
    if (valid) {
        if (trace.isEnabled(64))
            trace.debug(sGotCmplxId, records[0][0].c_str());
        if (trace.isEnabled(64))
            trace.debug(sNrElems, records[0].count());
        if (trace.isEnabled(64))
            trace.debug(sIndex, records[0][2].c_str());
        if (trace.isEnabled(64))
            trace.debug(sStatus, records[0][3].c_str());
        CHBString text;
        text = records[0][2];
        sscanf(text.c_str(), sFormat, &m_message->m_index);
        text = records[0][3];
        sscanf(text.c_str(), sFormat, &m_message->m_status);
        const CHBString &number = records[0][4];
        m_message->m_number = number;
    } else {
        m_fsm.next(2);
    }
}

void CSmsGenObjectAccess::responseObjectType(const int &error, const CHBString &name)
{
    CHBTrace trace(&traceResponseObjectType);
    if (error == 0) {
        int match = name == sSms;
        if (trace.isEnabled(64))
            trace.debug(sGotObjectTypeForIdMatch, name.c_str(), m_devices.last(), match);
        if (match) {
            m_fsm.setObjectType(m_devices.last());
            m_fsm.objectTypeFound();
        } else {
            m_devices.removeLast();
            m_fsm.devicesPending(m_devices);
        }
    } else {
        trace.error(sErrorExecutingObjectTypeGet, error);
        m_fsm.abort();
    }
}

void CSmsGenObjectAccess::responseObjects(const int &error, const CIdList &objects)
{
    CHBTrace trace(&traceResponseObjects);
    int valid = 1;
    if (error != 0) {
        valid = 0;
        trace.error(sObjectAccessRequestFailed, error);
    }
    if (valid) {
        m_objects.resize(0, 0);
        for (int i = 0; i < objects.count(); ++i) {
            trace.info(sGotObjectID, objects[i]);
            m_objects.append((int)objects[i]);
        }
        m_fsm.objectsReceived();
    }
    if (!valid)
        m_fsm.abort();
}

void CSmsGenObjectAccess::responseObjectTypes(const int &error, const CIdList &types)
{
    CHBTrace trace(&traceResponseObjectTypes);
    if (error == 0) {
        for (int i = 0; i < types.count(); ++i)
            trace.info(sGotObjectTypeID, types[i]);
        CIdList pending;
        for (int i = 0; i < types.count(); ++i)
            pending.append((int)types[i]);
        m_fsm.objectTypesReceived(pending);
    } else {
        trace.error(sErrorExecutingObjectTypeGetIDs, error);
        m_fsm.abort();
    }
}

void CSmsGenObjectAccess::storeObject(const int &error, const CIdList &types, const CRecordList &records)
{
    CHBTrace trace(&traceStoreObject);
    int valid = 1;
    int i = 0;
    if (error != 0) {
        valid = 0;
        trace.error(sObjectAccessRequestFailed, error);
    }
    if (m_storage == 0) {
        valid = 0;
        trace.error(sAccessToNonInitializedPtrMStorage);
    }
    if (valid) {
        while (i < m_storage->count() && (*m_storage)[i].m_device != m_devices.last())
            ++i;
        if (i >= m_storage->count()) {
            valid = 0;
            trace.error(sDataForDeviceWasNotRequested, m_devices.last());
        }
    }
    if (valid) {
        if (records.count() != 1) {
            trace.error(sSmsObjectShouldHaveExactlyOneItem);
            valid = 0;
        } else if (types[0] != m_fsm.complexType()) {
            trace.error(sComplexTypeDoesNotMatch);
            valid = 0;
        }
    }
    if (valid) {
        if (trace.isEnabled(64))
            trace.debug(sGotCmplxId, records[0][0].c_str());
        if (trace.isEnabled(64))
            trace.debug(sNrElems, records[0].count());
        CSmsObject object;
        CHBString text;
        int status;
        text = records[0][2];
        sscanf(text.c_str(), sFormat, &object.m_index);
        text = records[0][3];
        sscanf(text.c_str(), sFormat, &status);
        object.m_status = status;
        const CHBString &number = records[0][4];
        object.m_number = number;
        object.m_objectId = m_objects.last();
        m_objects.removeLast();
        CSmsStorageBuffer *&storage = m_storage;
        (*storage)[i].m_objects.append(object);
    } else {
        m_fsm.next(2);
    }
}
