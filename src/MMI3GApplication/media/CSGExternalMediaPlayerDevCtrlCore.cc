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
int readDevctl(void *context, const CRequestId &id, void *data, int size) __asm__("FUN_08c75cc0");
extern const CHBTraceInfo traceDevctl __asm__("d_09d7748c");
extern const char msgDevctl[] __asm__("s_09940698");
extern const char msgUnblockPlay[] __asm__("s_099406f0");
extern const char msgUnblockPause[] __asm__("s_0994073c");
extern const char msgUnblockResume[] __asm__("s_09940788");
extern const char msgUnblockStop[] __asm__("s_099407d4");
extern const char msgUnblockNextTrack[] __asm__("s_09940820");
extern const char msgUnblockPrevTrack[] __asm__("s_09940870");
extern const char msgUnblockFastForward[] __asm__("s_099408c0");
extern const char msgUnblockFastRewind[] __asm__("s_0994090c");
extern const char msgReadTrackPosition[] __asm__("s_09940958");
extern const char msgUnblockSetTrackPosition[] __asm__("s_09940990");
extern const char msgReadTimePosition[] __asm__("s_099409e4");
extern const char msgUnblockSetTimePosition[] __asm__("s_09940a1c");
extern const char msgReadSlot[] __asm__("s_09940a70");
extern const char msgUnblockSelectSlotCall[] __asm__("s_09940aa0");
extern const char msgSelectSlotNotBlocking[] __asm__("s_09940af0");
extern const char msgReadSlotInfo[] __asm__("s_09940b48");
extern const char msgUnblockSlotInfo[] __asm__("s_09940b84");
extern const char msgDeliverQueued[] __asm__("s_09940bd4");
extern const char msgReadTagAndIndex[] __asm__("s_09940c00");
extern const char msgUnblockFolderEntry[] __asm__("s_09940c38");
extern const char msgUnblockPath[] __asm__("s_09940c8c");
extern const char msgUnblockAttribute[] __asm__("s_09940cd8");
extern const char msgReadRandomMode[] __asm__("s_09940d24");
extern const char msgUnblockSetRandomMode[] __asm__("s_09940d58");
extern const char msgReadScanMode[] __asm__("s_09940dac");
extern const char msgUnblockSetScanMode[] __asm__("s_09940de0");
extern const char msgReadRepeatMode[] __asm__("s_09940e30");
extern const char msgUnblockSetRepeatMode[] __asm__("s_09940e64");
extern const char msgReadEntry[] __asm__("s_09940eb8");
extern const char msgUnblockSong[] __asm__("s_09940ee8");
extern const char msgUnblockAlbum[] __asm__("s_09940f34");
extern const char msgUnblockArtist[] __asm__("s_09940f84");
extern const char msgUnblockGenre[] __asm__("s_09940fd4");
extern const char msgUnblockComposer[] __asm__("s_09941024");
extern const char msgUnblockPublisher[] __asm__("s_09941074");
extern const char msgUnblockComment[] __asm__("s_099410c8");
extern const char msgClientNotBlocked[] __asm__("s_09941118");
extern const char msgUnblockExit[] __asm__("s_09941168");
extern const char msgUnblockEject[] __asm__("s_099411b4");
extern const char msgUnblockLoad[] __asm__("s_09941200");
extern const char msgNotImplemented[] __asm__("s_0994124c");
extern const char msgUnblockCall[] __asm__("s_09941280");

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

void CSGExternalMediaPlayerDevCtrl::devctl(void *context, const CRequestId &id, const CDevctlCommand *command)
{
    CHBTrace trace(&traceDevctl);
    trace.info(msgDevctl, eventName(command->m_code), command->m_maxRead, command->m_maxWrite);
    switch (command->m_code) {
    case 0x500:
        if (m_consumer) {
            if (replyDevctl(context, id, m_consumer->play()) < 0)
                trace.error(msgUnblockPlay);
        }
        break;
    case 0x501:
        if (m_consumer) {
            if (replyDevctl(context, id, m_consumer->pause()) < 0)
                trace.error(msgUnblockPause);
        }
        break;
    case 0x502:
        if (m_consumer) {
            if (replyDevctl(context, id, m_consumer->resume()) < 0)
                trace.error(msgUnblockResume);
        }
        break;
    case 0x503:
        if (m_consumer) {
            if (replyDevctl(context, id, m_consumer->stop()) < 0)
                trace.error(msgUnblockStop);
        }
        break;
    case 0x504:
        if (m_consumer) {
            if (replyDevctl(context, id, m_consumer->nextTrack()) < 0)
                trace.error(msgUnblockNextTrack);
        }
        break;
    case 0x505:
        if (m_consumer) {
            if (replyDevctl(context, id, m_consumer->previousTrack()) < 0)
                trace.error(msgUnblockPrevTrack);
        }
        break;
    case 0x506:
        if (m_consumer) {
            if (replyDevctl(context, id, m_consumer->fastForward()) < 0)
                trace.error(msgUnblockFastForward);
        }
        break;
    case 0x507:
        if (m_consumer) {
            if (replyDevctl(context, id, m_consumer->fastRewind()) < 0)
                trace.error(msgUnblockFastRewind);
        }
        break;
    case 0x80080508:
        if (m_consumer) {
            CPlayPosition value;
            if (readDevctl(context, id, &value, sizeof(value)) <= 0) {
                trace.error(msgReadTrackPosition);
                if (replyDevctl(context, id, 70) < 0)
                    trace.error(msgUnblockSetTrackPosition);
            } else {
                if (replyDevctl(context, id, m_consumer->setTrackPosition(value)) < 0)
                    trace.error(msgUnblockSetTrackPosition);
            }
        }
        break;
    case 0x80080509:
        if (m_consumer) {
            CPlayPosition value;
            if (readDevctl(context, id, &value, sizeof(value)) <= 0) {
                trace.error(msgReadTimePosition);
                if (replyDevctl(context, id, 70) < 0)
                    trace.error(msgUnblockSetTimePosition);
            } else {
                if (replyDevctl(context, id, m_consumer->setTimePosition(value)) < 0)
                    trace.error(msgUnblockSetTimePosition);
            }
        }
        break;
    case 0x8004050a:
        if (m_consumer) {
            int slot;
            if (readDevctl(context, id, &slot, sizeof(slot)) <= 0) {
                trace.error(msgReadSlot);
                if (replyDevctl(context, id, 70) < 0)
                    trace.error(msgUnblockSelectSlotCall);
            } else if (invalidRequest.m_id == m_selectSlotRequest.m_id && invalidRequest.m_client == m_selectSlotRequest.m_client) {
                m_selectSlotRequest = id;
                int error = m_consumer->selectSlot(slot);
                if (error) {
                    if (replyDevctl(context, id, error) < 0)
                        trace.error(msgUnblockSelectSlotCall);
                    m_selectSlotRequest = invalidRequest;
                }
            } else {
                trace.error(msgSelectSlotNotBlocking);
                if (replyDevctl(context, id, m_consumer->selectSlot(slot)) < 0)
                    trace.error(msgUnblockSelectSlotCall);
            }
        }
        break;
    case 0x4084050d:
        m_statusRequest = id;
        if (m_consumer)
            m_consumer->requestStatus();
        break;
    case 0x4004050e:
        m_playTimeRequest = id;
        if (m_consumer)
            m_consumer->requestPlayTime();
        break;
    case 0x4008050f:
        m_trackPositionRequest = id;
        if (m_consumer)
            m_consumer->requestTrackPosition();
        break;
    case 0x40080510:
        m_timePositionRequest = id;
        if (m_consumer)
            m_consumer->requestTimePosition();
        break;
    case 0x40040511:
        m_mediaTypeRequest = id;
        if (m_consumer)
            m_consumer->requestMediaType();
        break;
    case 0x40040512:
        m_selectedSlotRequest = id;
        if (m_consumer)
            m_consumer->requestSelectedSlot();
        break;
    case 0xc2640513:
        m_slotInfoRequest = id;
        if (m_consumer) {
            CSlotInfo request;
            if (readDevctl(context, id, &request, sizeof(request)) <= 0) {
                trace.error(msgReadSlotInfo);
                if (replyDevctl(context, id, 70) < 0)
                    trace.error(msgUnblockSlotInfo);
            } else {
                m_consumer->requestSlotInfo(request);
            }
        }
        break;
    case 0x4004051e:
        m_notificationRequest = id;
        if (m_signal && m_queue.count()) {
            int event = m_queue[0];
            if (m_signal->deliver(m_notificationRequest, &event, sizeof(event), 0) < 0) {
                trace.error(msgDeliverQueued, event);
            } else {
                m_queue.remove(0, 0);
                dumpQueue();
            }
            m_notificationRequest = invalidRequest;
        }
        break;
    case 0xc2680514:
        if (m_consumer) {
            CEntryRequest request;
            m_folderEntryRequest = id;
            if (readDevctl(context, id, &request, sizeof(request)) <= 0) {
                trace.error(msgReadTagAndIndex);
                if (replyDevctl(context, id, 70) < 0)
                    trace.error(msgUnblockFolderEntry);
            } else {
                m_consumer->requestFolderEntry(request);
            }
        }
        break;
    case 0xc2680528:
        if (m_consumer) {
            CEntryRequest request;
            m_pathRequest = id;
            if (readDevctl(context, id, &request, sizeof(request)) <= 0) {
                trace.error(msgReadTagAndIndex);
                if (replyDevctl(context, id, 70) < 0)
                    trace.error(msgUnblockPath);
            } else {
                m_consumer->requestPath(request);
            }
        }
        break;
    case 0xc0080515:
        if (m_consumer) {
            CAttributeRequest request;
            m_attributeRequest = id;
            if (readDevctl(context, id, &request, sizeof(request)) <= 0) {
                trace.error(msgReadTagAndIndex);
                if (replyDevctl(context, id, 70) < 0)
                    trace.error(msgUnblockAttribute);
            } else {
                m_consumer->requestAttribute(request);
            }
        }
        break;
    case 0x4004051f:
        m_randomModeRequest = id;
        if (m_consumer)
            m_consumer->requestRandomMode();
        break;
    case 0x40040520:
        m_scanModeRequest = id;
        if (m_consumer)
            m_consumer->requestScanMode();
        break;
    case 0x40040521:
        m_repeatModeRequest = id;
        if (m_consumer)
            m_consumer->requestRepeatMode();
        break;
    case 0x80040522:
        if (m_consumer) {
            int value;
            if (readDevctl(context, id, &value, sizeof(value)) <= 0) {
                trace.error(msgReadRandomMode);
                if (replyDevctl(context, id, 70) < 0)
                    trace.error(msgUnblockSetRandomMode);
            } else {
                if (replyDevctl(context, id, m_consumer->setRandomMode(value)) < 0)
                    trace.error(msgUnblockSetRandomMode);
            }
        }
        break;
    case 0x80040523:
        if (m_consumer) {
            int value;
            if (readDevctl(context, id, &value, sizeof(value)) <= 0) {
                trace.error(msgReadScanMode);
                if (replyDevctl(context, id, 70) < 0)
                    trace.error(msgUnblockSetScanMode);
            } else {
                if (replyDevctl(context, id, m_consumer->setScanMode(value)) < 0)
                    trace.error(msgUnblockSetScanMode);
            }
        }
        break;
    case 0x80040524:
        if (m_consumer) {
            int value;
            if (readDevctl(context, id, &value, sizeof(value)) <= 0) {
                trace.error(msgReadRepeatMode);
                if (replyDevctl(context, id, 70) < 0)
                    trace.error(msgUnblockSetRepeatMode);
            } else {
                if (replyDevctl(context, id, m_consumer->setRepeatMode(value)) < 0)
                    trace.error(msgUnblockSetRepeatMode);
            }
        }
        break;
    case 0xc2680516:
        if (m_consumer) {
            CEntryRequest request;
            m_songRequest = id;
            if (readDevctl(context, id, &request, sizeof(request)) <= 0) {
                trace.error(msgReadEntry);
                if (replyDevctl(context, id, 70) < 0)
                    trace.error(msgUnblockSong);
            } else {
                m_consumer->requestSong(request);
            }
        }
        break;
    case 0xc2680517:
        if (m_consumer) {
            CEntryRequest request;
            m_albumRequest = id;
            if (readDevctl(context, id, &request, sizeof(request)) <= 0) {
                trace.error(msgReadEntry);
                if (replyDevctl(context, id, 70) < 0)
                    trace.error(msgUnblockAlbum);
            } else {
                m_consumer->requestAlbum(request);
            }
        }
        break;
    case 0xc2680518:
        if (m_consumer) {
            CEntryRequest request;
            m_artistRequest = id;
            if (readDevctl(context, id, &request, sizeof(request)) <= 0) {
                trace.error(msgReadEntry);
                if (replyDevctl(context, id, 70) < 0)
                    trace.error(msgUnblockArtist);
            } else {
                m_consumer->requestArtist(request);
            }
        }
        break;
    case 0xc2680519:
        if (m_consumer) {
            CEntryRequest request;
            m_genreRequest = id;
            if (readDevctl(context, id, &request, sizeof(request)) <= 0) {
                trace.error(msgReadEntry);
                if (replyDevctl(context, id, 70) < 0)
                    trace.error(msgUnblockGenre);
            } else {
                m_consumer->requestGenre(request);
            }
        }
        break;
    case 0xc268051a:
        if (m_consumer) {
            CEntryRequest request;
            m_composerRequest = id;
            if (readDevctl(context, id, &request, sizeof(request)) <= 0) {
                trace.error(msgReadEntry);
                if (replyDevctl(context, id, 70) < 0)
                    trace.error(msgUnblockComposer);
            } else {
                m_consumer->requestComposer(request);
            }
        }
        break;
    case 0xc038051b:
        if (m_consumer) {
            CPublisherRequest request;
            m_publisherRequest = id;
            if (readDevctl(context, id, &request, sizeof(request)) <= 0) {
                trace.error(msgReadEntry);
                if (replyDevctl(context, id, 70) < 0)
                    trace.error(msgUnblockPublisher);
            } else {
                m_consumer->requestPublisher(request);
            }
        }
        break;
    case 0xc268051c:
        if (m_consumer) {
            CEntryRequest request;
            m_fileNameRequest = id;
            if (readDevctl(context, id, &request, sizeof(request)) <= 0) {
                trace.error(msgReadEntry);
                if (replyDevctl(context, id, 70) < 0)
                    trace.error(msgUnblockPublisher);
            } else {
                m_consumer->requestFileName(request);
            }
        }
        break;
    case 0xc268051d:
        if (m_consumer) {
            CEntryRequest request;
            m_commentRequest = id;
            if (readDevctl(context, id, &request, sizeof(request)) <= 0) {
                trace.error(msgReadEntry);
                if (replyDevctl(context, id, 70) < 0)
                    trace.error(msgUnblockComment);
            } else {
                m_consumer->requestComment(request);
            }
        }
        break;
    case 0x5ff:
        if (!m_signal) {
            hbAssertFailed(2021, externalMediaPlayerFile);
        } else {
            int event = command->m_code;
            if (invalidRequest.m_id == m_notificationRequest.m_id && invalidRequest.m_client == m_notificationRequest.m_client) {
                trace.error(msgClientNotBlocked);
            } else {
                if (m_signal->deliver(m_notificationRequest, &event, sizeof(event), 0) < 0)
                    trace.error(msgUnblockExit);
                m_statusRequest = invalidRequest;
                m_playTimeRequest = invalidRequest;
                m_trackPositionRequest = invalidRequest;
                m_timePositionRequest = invalidRequest;
                m_mediaTypeRequest = invalidRequest;
                m_selectedSlotRequest = invalidRequest;
                m_slotInfoRequest = invalidRequest;
                m_notificationRequest = invalidRequest;
                m_folderEntryRequest = invalidRequest;
                m_folderEntryRequest = invalidRequest;
                m_attributeRequest = invalidRequest;
                m_randomModeRequest = invalidRequest;
                m_scanModeRequest = invalidRequest;
                m_repeatModeRequest = invalidRequest;
                m_songRequest = invalidRequest;
                m_albumRequest = invalidRequest;
                m_artistRequest = invalidRequest;
                m_genreRequest = invalidRequest;
                m_composerRequest = invalidRequest;
                m_publisherRequest = invalidRequest;
                m_fileNameRequest = invalidRequest;
                m_commentRequest = invalidRequest;
                m_capabilitiesRequest = invalidRequest;
            }
        }
        if (replyDevctl(context, id, 0) < 0)
            trace.error(msgUnblockExit);
        break;
    case 0x40040525:
        m_capabilitiesRequest = id;
        if (m_consumer)
            m_consumer->requestCapabilities();
        break;
    case 0x526:
        if (m_consumer) {
            if (replyDevctl(context, id, m_consumer->eject()) < 0)
                trace.error(msgUnblockEject);
        }
        break;
    case 0x527:
        if (m_consumer) {
            if (replyDevctl(context, id, m_consumer->load()) < 0)
                trace.error(msgUnblockLoad);
        }
        break;
    default:
        trace.warning(msgNotImplemented, command->m_code);
        if (replyDevctl(context, id, 89) < 0)
            trace.error(msgUnblockCall);
        break;
    }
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
