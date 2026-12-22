/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11SMediaEntryC1Ev=0x0918c44c _ZN11SMediaEntryD1Ev=0x0918c478 _ZN9SLastModeD1Ev=0x0877fa98 */
#include "CHBTrace.h"
#include "CPMMEPlayerPresCtrlParts.h"

extern "C" int TraceEvent(int code, ...) __asm__("FUN_0804b9c4");

extern const CHBTraceInfo traceSetActiveMedia __asm__("d_09cf85e8");
extern const char sEnabled[] __asm__("s_095ec638");
extern const char sNotEnabled[] __asm__("s_095ee460");
extern const char sRequest[] __asm__("s_095ee468");
extern const char sTraceEvent[] __asm__("s_095ee4bc");
extern const char sMediumUnknown[] __asm__("s_095ee4d4");

enum { MODEL_VALID = 2 };
enum { STATE_CHANGING = 2 };
enum { CONTROLLER_DVD = 1, CONTROLLER_IPOD, CONTROLLER_CDC };
enum { DEVICE_CDC = 2, DEVICE_CDC_DVD };
enum { SLOT_DVD = 1, SLOT_IPOD = 2 };
enum { MEDIA_READY = 1, MEDIA_NONE = 4 };

static inline void onMediumUnknown(const SMediaEntry &) {}

void CPMMEPlayerPresCtrl::requestSetActiveMedia(const unsigned long long &deviceID, const unsigned &mediaID)
{
    CHBTrace trace(&traceSetActiveMedia);
    trace.info(sRequest, deviceID, mediaID, m_autoPlay ? sEnabled : sNotEnabled);
    TraceEvent(0x30000020, 0x1f5, sTraceEvent);
    savePauseState();
    if (m_mediaModel->mediaState() == MODEL_VALID) {
        const CMediaEntryList &media = m_mediaModel->media();
        for (int i = 0; i < media.size(); i++) {
            if (media[i].deviceID == deviceID) {
                m_deviceKind = media[i].m_36[0];
                break;
            }
        }
    }
    m_seeking = 0;
    updatePlaybackState(STATE_CHANGING);
    notify(0xc0000009);
    notify(0xc0000010);
    notify(0xc0000011);
    notify(0xc0000012);
    notify(0xc0000005);
    notify(0xc000000b);
    notify(0xc0000013);
    notify(0xc000000c);
    notify(0xc0000014);
    notify(0xc000000e);
    notify(0xc0000016);
    notify(0xc0000017);
    notify(0xc0000006);
    notify(0xc0000002);
    notify(0xc0000001);
    m_isMediaSet = 1;
    notify(0x80000000);
    m_lastModes.dump();
    SMediaEntry medium;
    medium.deviceID = deviceID;
    medium.mediaID = mediaID;
    if (mediaID == 0) {
        if (deviceID != 0) {
            medium.controller = MEDIA_READY;
            medium.slotType = SLOT_IPOD;
        } else {
            medium.controller = MEDIA_NONE;
        }
    } else {
        medium = findMedium(mediaID);
        if (medium.slotType == 0) {
            trace.error(sMediumUnknown, mediaID, deviceID);
            onMediumUnknown(medium);
            return;
        }
    }
    int controller;
    switch (medium.slotType) {
    case SLOT_DVD:
        controller = CONTROLLER_DVD;
        break;
    case SLOT_IPOD:
        controller = CONTROLLER_IPOD;
        break;
    default:
        controller = 0;
        break;
    }
    if (medium.type == DEVICE_CDC || medium.type == DEVICE_CDC_DVD)
        controller = CONTROLLER_CDC;
    m_hasLastMode = 0;
    SLastMode lastMode = m_lastModes.getLastMode(deviceID, mediaID, medium.name, 0);
    if (lastMode.fileName.length() != 0)
        m_hasLastMode = 1;
    else
        m_mediaModel->setActiveMedia(deviceID, 1, mediaID, 0, 0);
    if (controller != m_controller) {
        active().setActive(0);
        m_controller = controller;
    }
    active().setActive(1);
    active().requestEnableContentFilter(m_contentFilter);
    active().requestSetBrowseMode(m_browseMode);
    active().requestSetLanguage(int(m_language));
    active().requestSetActiveMedia(medium, lastMode, isStandby(m_standbyState) ^ 1);
}
