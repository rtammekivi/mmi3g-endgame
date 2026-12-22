/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN12CSmsValidityC1Eh=0x08f775a0 _ZN12CSmsValidityD1Ev=0x08f775c8 _ZN17CSmsSubmitMessageC1Ev=0x08f78a10 _ZN17CSmsSubmitMessageD1Ev=0x08f78a5c _ZN13CSmsFolderMapC1Ei=0x08962f24 _ZN13CSmsFolderMapD1Ev=0x08834018 _ZN13CSmsEntryListC1Ei=0x08962eb4 _ZN13CSmsEntryListD1Ev=0x08962e38 */
#include "CSmsPresentationController.h"

extern const CHBTraceInfo traceSetCenterNumber __asm__("d_09d05698");
extern const CHBTraceInfo traceSetValidity __asm__("d_09d0568c");
extern const CHBTraceInfo traceSetStatusReport __asm__("d_09d05680");
extern const CHBTraceInfo traceSetStoreOnSend __asm__("d_09d05674");
extern const CHBTraceInfo traceCenterNumberChanged __asm__("d_09d05650");
extern const CHBTraceInfo traceCenterNumberSet __asm__("d_09d05644");
extern const CHBTraceInfo traceDeviceReady __asm__("d_09d0571c");
extern const CHBTraceInfo traceUpdateLists __asm__("d_09d056d4");
extern const CHBTraceInfo traceRequestShutdown __asm__("d_09d0562c");
extern const CHBTraceInfo traceNameOf __asm__("d_09d05638");
extern const char sSetNewCenterNumber[] __asm__("s_096ec31c");
extern const char sNewServiceCenterNumber[] __asm__("s_096ec338");
extern const char sSetScaFinishedResult[] __asm__("s_096ec358");
extern const char sMIndSMIndTrigger[] __asm__("s_096ec374");
extern const char sUpdateIndicationFlag[] __asm__("s_096ec390");
extern const char sCSmsPresentationControllerRequestShutdownOngoing[] __asm__("s_096ec544");
extern const char sCSmsPresentationControllerRequestShutdownComplete[] __asm__("s_096ec57c");
extern const char sText[] __asm__("s_096ec5b4");

void CSmsPresentationController::setCenterNumber(const CHBString &number)
{
    CHBTrace trace(&traceSetCenterNumber);
    if (trace.isEnabled(64))
        trace.debug(sSetNewCenterNumber, number.c_str());
    int request = CSmsStub::newRequest();
    m_device->setCenterNumber(request, number);
}

void CSmsPresentationController::setValidity(const unsigned char &validity)
{
    CHBTrace trace(&traceSetValidity);
    if (sendSettings().m_validity != validity) {
        sendSettings().m_validity = validity;
        m_submit.setValidity(CSmsValidity(validity));
        notify(SMS_NOTIFY_SEND_SETTINGS);
    }
    responseSetValidity(0);
}

void CSmsPresentationController::setStatusReport(const int &requested)
{
    CHBTrace trace(&traceSetStatusReport);
    if (sendSettings().m_statusReport != requested) {
        sendSettings().m_statusReport = requested;
        m_submit.setStatusReport(requested == 1);
        notify(SMS_NOTIFY_SEND_SETTINGS);
    }
    responseSetStatusReport(0);
}

void CSmsPresentationController::setStoreOnSend(const int &store)
{
    CHBTrace trace(&traceSetStoreOnSend);
    if (sendSettings().m_storeOnSend != store) {
        sendSettings().m_storeOnSend = store;
        notify(SMS_NOTIFY_SEND_SETTINGS);
    }
    responseSetStoreOnSend(0);
}

void CSmsPresentationController::centerNumberChanged(const CHBString &number)
{
    CHBTrace trace(&traceCenterNumberChanged);
    if (centerNumber() != number) {
        if (trace.isEnabled(64))
            trace.debug(sNewServiceCenterNumber, number.c_str());
        centerNumber() = number;
        notify(SMS_NOTIFY_CENTER_NUMBER);
    }
}

void CSmsPresentationController::centerNumberSet(int request, int valid)
{
    CHBTrace trace(&traceCenterNumberSet);
    trace.info(sSetScaFinishedResult, valid);
    CSmsStub::resumeRequest(request);
    if (valid)
        responseSetCenterNumber(0);
    else
        responseSetCenterNumber(1);
}

void CSmsPresentationController::deviceReady(int device)
{
    CHBTrace trace(&traceDeviceReady);
    m_fsm.deviceReady(device);
}

void CSmsPresentationController::selected(int error)
{
    if (error)
        responseSelect(1);
    else
        responseSelect(0);
}

void CSmsPresentationController::updateLists()
{
    CHBTrace trace(&traceUpdateLists);
    updateFolders(m_folders);
    trace.info(sMIndSMIndTrigger, m_indication, updateIndication(), m_trigger);
    if (m_indication != updateIndication() || (m_indication == 1 && m_trigger != 0)) {
        trace.info(sUpdateIndicationFlag, m_indication);
        updateIndication() = m_indication;
        m_trigger = 0;
        notify(SMS_NOTIFY_UPDATE_INDICATION);
    }
    updateEntries(m_entries);
}

void CSmsPresentationController::requestShutdown()
{
    CHBTrace trace(&traceRequestShutdown);
    m_shutdown = 1;
    if (m_fsm.active() != 0) {
        trace.error(sCSmsPresentationControllerRequestShutdownOngoing);
        responseShutdown(1);
    } else {
        trace.error(sCSmsPresentationControllerRequestShutdownComplete);
        responseShutdown(3);
        shutdownComplete(0);
    }
}

void CSmsPresentationController::clear()
{
    CSmsEntryList entries(0);
    CSmsFolderMap folders(0);
    CSmsSubmitMessage submit;
    submit.setValidity(CSmsValidity(sendSettings().m_validity));
    submit.setStatusReport(sendSettings().m_statusReport == 1);
    m_submit = submit;
    m_trigger = 0;
    m_indication = 0;
    updateEntries(entries);
    updateFolders(folders);
    updateMode(0);
    updateCenterNumber(sText);
    updateCount(0);
    responseSelect(0);
    updateBusy(0);
}

CHBString CSmsPresentationController::nameOf(int storage, int index)
{
    CHBTrace trace(&traceNameOf);
    CHBString name;
    const CSmsEntryList &entries = m_entries;
    int found = 0;
    int i = 0;
    do {
        if (entries[i].m_storage == storage && entries[i].m_index == index) {
            name = entries[i].m_name;
            found = 1;
        }
        ++i;
    } while (!found && i < entries.count());
    return name;
}

void CSmsPresentationController::notifyEntryChanged(int change, int device, const CSmsObject &object)
{
    int storage;
    int status;
    switch (device) {
    case 0:
        storage = 1;
        break;
    case 1:
        storage = 0;
        break;
    default:
        storage = 4;
        break;
    }
    switch (object.m_status) {
    case 1:
        status = 2;
        break;
    case 3:
        status = 3;
        break;
    case 0:
        status = 1;
        break;
    case 2:
        status = 4;
        break;
    default:
        status = 0;
        break;
    }
    entryChanged(change, storage, object.m_index, status, object.m_number,
                              nameOf(storage, object.m_index));
}
