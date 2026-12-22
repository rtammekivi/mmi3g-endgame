/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN11CStringListD1Ev=0x0804d4b0 _ZN9CSmsEntryC1Ev=0x0907b0cc _ZN9CSmsEntryD1Ev=0x08961efc _ZN11CSmsMessageC1Ev=0x091a5d98 _ZN11CSmsMessageD1Ev=0x091a5e60 _ZN16CSmsStatusReportC1Ev=0x091a5f1c _ZN16CSmsStatusReportD1Ev=0x091a5fbc _ZN13CSmsTimeStampC1Ev=0x08f7774c _ZN13CSmsTimeStampC1ERKS_=0x08961e70 _ZN13CSmsTimeStampD1Ev=0x08f77780 _ZN7CSmsPduC1ERK17CSmsSubmitMessage=0x08f77a7c _ZN7CSmsPduD1Ev=0x08f77b60 _ZN11CStringListC1Ei=0x0806c468 memcpy=0x08049910 */
#include "CSmsPresentationController.h"

extern const CHBTraceInfo traceSetRead __asm__("d_09d05788");
extern const CHBTraceInfo traceReadPdu __asm__("d_09d05794");
extern const CHBTraceInfo traceReadStatusReport __asm__("d_09d0565c");
extern const CHBTraceInfo traceReadMessage __asm__("d_09d057a0");
extern const CHBTraceInfo traceRequestNames __asm__("d_09d056ec");
extern const char sSetStatusToReadStorageIndexObjID[] __asm__("s_096ec5b8");
extern const char sText[] __asm__("s_096ec5b4");
extern const char sRequestFor[] __asm__("s_096ec5ec");
extern const char sFoundPosition[] __asm__("s_096ec5fc");
extern const char sStatusOrgConverted[] __asm__("s_096ec618");
extern const char sNotAStatusReport[] __asm__("s_096ec634");
extern const char sRequestingNamesForNumbers[] __asm__("s_096ec648");

void CSmsPresentationController::setRead(const int &index)
{
    CHBTrace trace(&traceSetRead);
    int device = 0;
    int item = 0;
    int object = 0;
    bool found = false;
    while (!found && device < m_storages.count()) {
        while (!found && item < m_storages[device].m_objects.count()) {
            if (m_storages[device].m_objects[item].m_index == index) {
                found = true;
                object = m_storages[device].m_objects[item].m_objectId;
            } else {
                ++item;
            }
        }
        if (!found)
            ++device;
    }
    if (found) {
        const CSmsDeviceObjects &objects = m_storages[device];
        const CSmsObject &entry = m_storages[device].m_objects[item];
        int id = m_storages[device].m_objects[item].m_objectId;
        trace.info(sSetStatusToReadStorageIndexObjID, objects.m_storage, entry.m_index, id);
        int request = CSmsStub::newRequest();
        m_device->setRead(request, object);
    } else {
        responseSetRead(6);
    }
}

void CSmsPresentationController::readPdu(const int &index)
{
    CHBTrace trace(&traceReadPdu);
    CHBString data = sText;
    int error = 0;
    trace.info(sRequestFor, index);
    int device = 0;
    int item = 0;
    bool found = false;
    while (!found && device < m_storages.count()) {
        item = 0;
        while (!found && item < m_storages[device].m_objects.count()) {
            if (m_storages[device].m_objects[item].m_index == index)
                found = true;
            else
                ++item;
        }
        if (!found)
            ++device;
    }
    trace.info(sFoundPosition, found, device, item);
    if (found) {
        CSmsEntry entry;
        data = m_storages[device].m_objects[item].m_number;
    } else {
        error = 6;
    }
    responsePdu(error, data);
}

void CSmsPresentationController::readStatusReport(const int &index)
{
    CHBTrace trace(&traceReadStatusReport);
    CSmsStatusReport report;
    int error = 0;
    trace.info(sRequestFor, index);
    int device = 0;
    int item = 0;
    bool found = false;
    while (!found && device < m_storages.count()) {
        item = 0;
        while (!found && item < m_storages[device].m_objects.count()) {
            if (m_storages[device].m_objects[item].m_index == index)
                found = true;
            else
                ++item;
        }
        if (!found)
            ++device;
    }
    trace.info(sFoundPosition, found, device, item);
    if (found) {
        CSmsEntry entry;
        const CSmsObject &source = m_storages[device].m_objects[item];
        CSmsPdu pdu(m_submit);
        CHBString text;
        pdu.decode(source.m_status, source.m_number);
        entry = decode(source);
        if (entry.m_type == 5) {
            CSmsTimeStamp time;
            found = false;
            report.m_storage = entry.m_storage;
            report.m_number = entry.m_number;
            report.m_messageStatus = entry.m_status;
            int i = 0;
            const CSmsEntryList &entries = m_publishedEntries;
            while (!found && i < entries.count()) {
                if (entries[i].m_index == index) {
                    found = true;
                    report.m_name = entries[i].m_name;
                }
                ++i;
            }
            unsigned char status;
            pdu.status(status);
            switch (status) {
            case 0:
            case 1:
            case 2:
                report.m_status = 0;
                break;
            case 32:
            case 96:
                report.m_status = 1;
                break;
            case 33:
            case 97:
                report.m_status = 2;
                break;
            case 34:
            case 98:
                report.m_status = 3;
                break;
            case 35:
            case 66:
            case 99:
                report.m_status = 4;
                break;
            case 70:
                report.m_status = 5;
                break;
            case 67:
                report.m_status = 6;
                break;
            case 71:
            case 72:
            case 73:
                report.m_status = 7;
                break;
            default:
                report.m_status = 8;
                break;
            }
            pdu.dischargeTime(time);
            convertTime(time, report.m_dischargeTime);
            pdu.submitTime(time);
            convertTime(time, report.m_submitTime);
            trace.info(sStatusOrgConverted, status, report.m_status);
        } else {
            trace.info(sNotAStatusReport);
            error = 1;
        }
    } else {
        error = 6;
    }
    responseStatusReport(error, report);
}

void CSmsPresentationController::readMessage(const int &index)
{
    CHBTrace trace(&traceReadMessage);
    CSmsMessage message;
    int error = 0;
    trace.info(sRequestFor, index);
    int device = 0;
    int item = 0;
    bool found = false;
    while (!found && device < m_storages.count()) {
        item = 0;
        while (!found && item < m_storages[device].m_objects.count()) {
            if (m_storages[device].m_objects[item].m_index == index)
                found = true;
            else
                ++item;
        }
        if (!found)
            ++device;
    }
    trace.info(sFoundPosition, found, device, item);
    if (found) {
        CSmsEntry entry;
        const CSmsObject &source = m_storages[device].m_objects[item];
        CSmsPdu pdu(m_submit);
        CHBString text;
        pdu.decode(source.m_status, source.m_number);
        pdu.text(text);
        entry = decode(source);
        message.m_part = entry.m_part;
        message.m_partCount = entry.m_partCount;
        message.m_time = entry.m_time;
        message.m_storage = entry.m_storage;
        message.m_number = entry.m_number;
        message.m_reference = entry.m_reference;
        message.m_status = entry.m_status;
        message.m_type = entry.m_type;
        message.m_text = text;
    } else {
        error = 6;
    }
    responseReadMessage(error, message);
}

void CSmsPresentationController::requestNames()
{
    CHBTrace trace(&traceRequestNames);
    CStringList numbers(m_entries.count());
    for (int i = 0; i < m_entries.count(); ++i)
        numbers.append(m_entries[i].m_number);
    if (trace.isEnabled(64))
        trace.debug(sRequestingNamesForNumbers, numbers.count());
    m_names.resolve(numbers);
}
