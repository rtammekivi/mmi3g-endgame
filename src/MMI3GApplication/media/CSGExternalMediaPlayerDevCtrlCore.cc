/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV29CSGExternalMediaPlayerDevCtrl=0x0993fe6c _ZN9CHBObjectC2Ev=0x08075388 _ZN9CHBObjectD2Ev=0x080753b4 _ZN32CExternalMediaPlayerNotificationC2Ev=0x084496e4 _ZN32CExternalMediaPlayerNotificationD2Ev=0x08449710 _ZN14CDevctlHandlerC2Ev=0x08c75030 _ZN14CDevctlHandlerD2Ev=0x08c75048 _ZN26CExternalMediaPlayerResultC2Ev=0x08f94050 _ZN26CExternalMediaPlayerResultD2Ev=0x08f94068 _ZN29CExternalMediaPlayerEventListC1Ev=0x08073e7c _ZN29CExternalMediaPlayerEventListD1Ev=0x0804d504 _ZN29CSGExternalMediaPlayerDevCtrlD1Ev=0x08f90ac4 _ZN29CSGExternalMediaPlayerDevCtrlD0Ev=0x08f9099c _ZN29CSGExternalMediaPlayerDevCtrlD2Ev=0x08f90bbc _ZN29CSGExternalMediaPlayerDevCtrlC2EP33CExternalMediaPlayerConfiguration=0x08f90cb4 __movstrSI12_i4=0x0804d180 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CSGExternalMediaPlayerDevCtrl.h"
#include "CHBTrace.h"

int hbMemcmp(const void *a, const void *b, unsigned size) __asm__("FUN_0804b44c");
int replyDevctl(void *context, const CRequestId &id, int error) __asm__("FUN_08c7592c");

extern const CHBTraceInfo traceSelectedSlot __asm__("d_09d77558");
extern const char msgSelectedSlotSignal[] __asm__("s_09941930");
extern const char msgSelectedSlot[] __asm__("s_09941974");
extern const char msgUnblockSelectSlot[] __asm__("s_099419ac");
extern const char msgSelectSlotResult[] __asm__("s_099419d4");
extern const char msgNoSelectedSlotRequest[] __asm__("s_09941a30");

CSGExternalMediaPlayerDevCtrl::~CSGExternalMediaPlayerDevCtrl()
{
    if (!m_consumer)
        hbAssertFailed(163, externalMediaPlayerFile);
    else
        m_consumer->stopConsumer();
    delete m_worker;
    m_worker = 0;
    delete m_signal;
    m_signal = 0;
    delete m_consumer;
    m_consumer = 0;
    if (m_configuration)
        m_configuration->release();
    m_configuration = 0;
}

void CSGExternalMediaPlayerDevCtrl::release(void *, const CRequestId &id)
{
    if (!hbMemcmp(&id, &m_statusRequest, sizeof(id)))
        m_statusRequest = invalidRequest;
    else if (!hbMemcmp(&id, &m_playTimeRequest, sizeof(id)))
        m_playTimeRequest = invalidRequest;
    else if (!hbMemcmp(&id, &m_trackPositionRequest, sizeof(id)))
        m_trackPositionRequest = invalidRequest;
    else if (!hbMemcmp(&id, &m_timePositionRequest, sizeof(id)))
        m_timePositionRequest = invalidRequest;
    else if (!hbMemcmp(&id, &m_mediaTypeRequest, sizeof(id)))
        m_mediaTypeRequest = invalidRequest;
    else if (!hbMemcmp(&id, &m_selectedSlotRequest, sizeof(id)))
        m_selectedSlotRequest = invalidRequest;
    else if (!hbMemcmp(&id, &m_slotInfoRequest, sizeof(id)))
        m_slotInfoRequest = invalidRequest;
    else if (!hbMemcmp(&id, &m_notificationRequest, sizeof(id)))
        m_notificationRequest = invalidRequest;
    else if (!hbMemcmp(&id, &m_folderEntryRequest, sizeof(id)))
        m_folderEntryRequest = invalidRequest;
    else if (!hbMemcmp(&id, &m_folderEntryRequest, sizeof(id)))
        m_folderEntryRequest = invalidRequest;
    else if (!hbMemcmp(&id, &m_attributeRequest, sizeof(id)))
        m_attributeRequest = invalidRequest;
    else if (!hbMemcmp(&id, &m_randomModeRequest, sizeof(id)))
        m_randomModeRequest = invalidRequest;
    else if (!hbMemcmp(&id, &m_scanModeRequest, sizeof(id)))
        m_scanModeRequest = invalidRequest;
    else if (!hbMemcmp(&id, &m_repeatModeRequest, sizeof(id)))
        m_repeatModeRequest = invalidRequest;
    else if (!hbMemcmp(&id, &m_songRequest, sizeof(id)))
        m_songRequest = invalidRequest;
    else if (!hbMemcmp(&id, &m_albumRequest, sizeof(id)))
        m_albumRequest = invalidRequest;
    else if (!hbMemcmp(&id, &m_artistRequest, sizeof(id)))
        m_artistRequest = invalidRequest;
    else if (!hbMemcmp(&id, &m_genreRequest, sizeof(id)))
        m_genreRequest = invalidRequest;
    else if (!hbMemcmp(&id, &m_composerRequest, sizeof(id)))
        m_composerRequest = invalidRequest;
    else if (!hbMemcmp(&id, &m_publisherRequest, sizeof(id)))
        m_publisherRequest = invalidRequest;
    else if (!hbMemcmp(&id, &m_fileNameRequest, sizeof(id)))
        m_fileNameRequest = invalidRequest;
    else if (!hbMemcmp(&id, &m_commentRequest, sizeof(id)))
        m_commentRequest = invalidRequest;
    else if (!hbMemcmp(&id, &m_capabilitiesRequest, sizeof(id)))
        m_capabilitiesRequest = invalidRequest;
    else if (!hbMemcmp(&id, &m_pathRequest, sizeof(id)))
        m_pathRequest = invalidRequest;
}

void CSGExternalMediaPlayerDevCtrl::selectedSlotResult(const int *slot, int error)
{
    CHBTrace trace(&traceSelectedSlot);
    if (invalidRequest.m_id == m_selectedSlotRequest.m_id && invalidRequest.m_client == m_selectedSlotRequest.m_client && invalidRequest.m_id == m_selectSlotRequest.m_id && invalidRequest.m_client == m_selectSlotRequest.m_client) {
        if (!m_signal) {
            hbAssertFailed(658, externalMediaPlayerFile);
        } else {
            int event = 0x40040512;
            if (invalidRequest.m_id == m_notificationRequest.m_id && invalidRequest.m_client == m_notificationRequest.m_client) {
                enqueue(0x40040512);
            } else {
                if (m_signal->deliver(m_notificationRequest, &event, sizeof(event), error) < 0)
                    trace.error(msgSelectedSlotSignal);
                m_notificationRequest = invalidRequest;
            }
        }
    } else if (invalidRequest.m_id != m_selectedSlotRequest.m_id && invalidRequest.m_client != m_selectedSlotRequest.m_client) {
        if (!m_worker) {
            hbAssertFailed(682, externalMediaPlayerFile);
        } else {
            if (m_worker->deliver(m_selectedSlotRequest, slot, sizeof(*slot), error) < 0)
                trace.error(msgSelectedSlot);
            m_selectedSlotRequest = invalidRequest;
        }
    } else if (invalidRequest.m_id != m_selectSlotRequest.m_id && invalidRequest.m_client != m_selectSlotRequest.m_client) {
        if (!m_worker) {
            hbAssertFailed(699, externalMediaPlayerFile);
        } else {
            trace.info(msgUnblockSelectSlot);
            if (replyDevctl(m_worker, m_selectSlotRequest, error) < 0)
                trace.error(msgSelectSlotResult);
            m_selectSlotRequest = invalidRequest;
        }
    } else {
        trace.error(msgNoSelectedSlotRequest);
    }
}
