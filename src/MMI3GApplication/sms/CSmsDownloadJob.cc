/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN7CIdListC1Ev=0x08099b5c _ZN12CStorageListC1Ev=0x084a2b38 _ZN17CSmsSubmitMessageC1Ev=0x08f78a10 _ZN17CSmsSubmitMessageD1Ev=0x08f78a5c _ZN7CSmsPduC1ERK17CSmsSubmitMessage=0x08f77a7c _ZN7CSmsPduD1Ev=0x08f77b60 _ZTV15CSmsDownloadJob=0x096ef808 _ZN7CSmsJobC2EiiiiP18CSmsDeviceListener=0x0896e960 _ZN15CSmsDownloadJobC1EiP18CSmsDeviceListener=0x0896de40 _ZN17CSmsStorageBufferC1Ev=0x08962e24 _ZN12CDeviceIndexC1Ev=0x084a2d7c _ZN11CSmsAddressC1Ev=0x08f7cf3c _ZN11CSmsAddressD1Ev=0x08f7cf68 */
#include "CSmsJob.h"

extern const CHBTraceInfo traceDownloadJob __asm__("d_09d05c04");
extern const CHBTraceInfo traceResponse __asm__("d_09d05bf8");
extern const CHBTraceInfo traceFinish __asm__("d_09d05bc8");
extern const char sIncomingSmsDuringDownloadCheckDownloadsMsgs[] __asm__("s_096ef844");
extern const char sStorageIndex[] __asm__("s_096ef878");
extern const char sIncomingMsgHasBeenDownloadedRemoveFrom[] __asm__("s_096ef890");
extern const char sReceivedMessages[] __asm__("s_096ef8c8");
extern const char sText[] __asm__("s_096ef8e0");
extern const char sPdu[] __asm__("s_096ef920");
extern const char sOaDa[] __asm__("s_096ef928");
extern const char sGetText[] __asm__("s_096ef934");
extern const char sText2[] __asm__("s_096ef940");
extern const char sDcs[] __asm__("s_096ef948");

CSmsDownloadJob::CSmsDownloadJob(int request, CSmsDeviceListener *listener)
    : CSmsJob(request, SMS_JOB_DOWNLOAD, 1, 1, listener)
{
    CHBTrace trace(&traceDownloadJob);
}

void CSmsDownloadJob::response(const CSmsJobResult &result)
{
    CHBTrace trace(&traceResponse);
    switch (result.kind()) {
    case 1:
        storagesReceived(result);
        break;
    case 2:
        propertiesReceived(result);
        break;
    case 3:
        messageReceived(result);
        break;
    default:
        CSmsJob::response(result);
        break;
    }
}

void CSmsDownloadJob::finish()
{
    CHBTrace trace(&traceFinish);
    CSmsSubmitMessage submit;
    CSmsPdu pdu(submit);
    CSmsAddress originator;
    CSmsAddress destination;
    CHBString text;
    int i;
    for (i = 0; i < m_buffer.count(); ++i) {
        CSmsDeviceObjects &storage = m_buffer[i];
        storage.m_storage = m_storages[i];
    }
    CSmsJobQueue *queue = CSmsJobQueue::instance();
    if (queue) {
        const CSmsJobList &jobs = queue->jobs();
        for (i = 0; i < jobs.count(); ++i) {
            if (jobs[i]->type() == SMS_JOB_INCOMING) {
                const CSmsIncomingJob *incoming = static_cast<const CSmsIncomingJob *>(jobs[i]);
                trace.info(sIncomingSmsDuringDownloadCheckDownloadsMsgs);
                trace.info(sStorageIndex, incoming->storage(), incoming->index());
                int found = 0;
                for (int j = 0; !found && j < m_buffer.count(); ++j) {
                    CSmsDeviceObjects &storage = m_buffer[j];
                    for (int k = 0; !found && incoming->storage() == storage.m_storage
                                    && k < storage.m_objects.count(); ++k) {
                        if (storage.m_objects[k].m_index == incoming->index()) {
                            trace.info(sIncomingMsgHasBeenDownloadedRemoveFrom);
                            storage.m_objects.remove(k, k);
                            storage.m_used = storage.m_objects.count();
                            found = 1;
                        }
                    }
                }
            }
        }
    }
    if (trace.isEnabled(64))
        trace.debug(sReceivedMessages, m_buffer[0].m_objects.count());
    for (i = 0; i < m_buffer[0].m_objects.count(); ++i) {
        CSmsDataCoding coding;
        trace.info(sText);
        if (trace.isEnabled(64))
            trace.debug(sPdu, m_buffer[0].m_objects[i].m_number.c_str());
        const CSmsObject &object = m_buffer[0].m_objects[i];
        const CHBString &number = m_buffer[0].m_objects[i].m_number;
        pdu.decode(object.m_status, number);
        pdu.originator(originator);
        pdu.destination(destination);
        pdu.dataCoding(coding);
        if (trace.isEnabled(64))
            trace.debug(sOaDa, originator.text().c_str(), destination.text().c_str());
        if (trace.isEnabled(64))
            trace.debug(sGetText, pdu.text(text));
        if (trace.isEnabled(64))
            trace.debug(sText2, text.c_str());
        trace.info(sDcs, coding.m_value);
        trace.info(sText);
    }
    m_listener->deviceDownloadFinished(m_request, m_buffer, m_valid);
}
