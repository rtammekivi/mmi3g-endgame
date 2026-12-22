/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16SRecorderMessageC1Ev=0x0918eec0 _ZN16SRecorderMessageD1Ev=0x0918ef10 _ZN19SRecorderVolumeInfoC1Ev=0x0918ef60 _ZN19SRecorderVolumeInfoD1Ev=0x0918efa0 */
#include "CHBTraceMacros.h"
#include "CPMMEMediaRecorderPresCtrl.h"

extern const CHBTraceInfo traceRequestSetEnable __asm__("d_09cf7ee8");
extern const char msgRequestSetEnable[] __asm__("s_095e8c10");
extern const char msgEnable[] __asm__("s_095e8c40");
extern const char msgDisable[] __asm__("s_095e8c58");

enum { STARTUP_TIMEOUT = 20000 };

static inline int isSet(const int &value)
{
    if (value)
        return 1;
    else
        return 0;
}

void CPMMEMediaRecorderPresCtrl::startListening()
{
    m_mediaStore->addListener(0x80000001, this);
    m_mediaStore->addListener(0xc0000001, this);
    m_mediaStore->addListener(0xc0000000, this);
    m_import->addListener(0x80000001, this);
    m_import->addListener(0x80000000, this);
    m_import->addListener(0xc0000000, this);
    m_import->addListener(0xc0000001, this);
    m_import->addListener(0xc0000004, this);
    m_import->addListener(0xc0000005, this);
    m_hdd->addListener(0x80000003, this);
    m_service->addListener(0x80000000, this);
    request(0x80000001, 1);
}

void CPMMEMediaRecorderPresCtrl::requestSetEnable(const int &enable)
{
    CHBTrace trace(&traceRequestSetEnable);
    trace.info(msgRequestSetEnable, isSet(enable));
    if (enable) {
        trace.info(msgEnable);
        startListening();
        m_startupTimer.start(STARTUP_TIMEOUT, 1);
        updateContentFilter(0);
        showProgress(0, 1);
        updateDeleteProgress(0);
        updateDeleteState(0);
        m_progress.state = IMPORT_STATE_NONE;
        m_progress.fileID = 0;
        updateProgress(m_progress);
        SRecorderMessage message;
        message.reason = 0;
        sendMessage(message);
        SRecorderVolumeInfo volume;
        volume.state = 0;
        updateVolume(volume);
    } else {
        trace.info(msgDisable);
        stopListening();
    }
    enabledChanged(enable);
}
