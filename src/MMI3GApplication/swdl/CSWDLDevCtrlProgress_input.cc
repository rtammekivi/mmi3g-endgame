/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN15CSwdlMessageKeyC1Eiii=0x086b3764 _ZN15CSwdlMessageKeyD1Ev=0x086b37a8 _ZN22CSwdlFlashNotificationC1Ei=0x0864c374 _ZN22CSwdlFlashNotificationD1Ev=0x0864c33c */
#include "CHBTrace.h"
#include "CASWDownloadCtrlDataContainer.h"
#include "CSWDLDevCtrlProgress.h"

extern const CHBTraceInfo tiProgress __asm__("d_09ce3150");
extern const char noText[] __asm__("d_095a7ef0");

extern const char sCSWDLDevCtrlProgressCpp[] __asm__("s_095a7dd0");
extern const char sUsingDinitToHandleFileCopyProblems[] __asm__("s_095a81d0");
extern const char sRemoveFormmattedTxtToHandleFileCopyProblems[] __asm__("s_095a8200");

int isRemovableMedium(unsigned char medium) __asm__("FUN_0863b904");

void CSWDLDevCtrlProgress::onUserInput(const int &request, const CHBString &text, const int &answer)
{
    CHBTrace trace(&tiProgress);
    int message = 0;
    CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
    int task = container->tasks()->invalidTask();
    if (request == 1) {
        int state = 0;
        if (answer == 2) {
            clearFlashTimers();
            message = 23;
            state = 5;
        } else if (answer == 1) {
            message = 12;
            state = 6;
            task = taskOfDevice(text);
            stopFlashTimer(text);
        } else {
            hbAssert(783, sCSWDLDevCtrlProgressCpp);
        }
        if (CASWDownloadCtrlDataContainer::instance()->metaInfo()->isStarted()) {
            if (!state)
                hbAssert(790, sCSWDLDevCtrlProgressCpp);
            CSwdlFlashMessage *event = createFlashMessage(CSwdlFlashNotification(state));
            event->m_event.m_text = text;
            event->send();
            return;
        }
    } else if (request == 2) {
        if (answer == 2) {
            clearFlashTimers();
            message = 23;
        } else if (answer == 3) {
            message = 19;
            task = taskOfModule(text);
        } else if ((answer == 4 || answer == 1) != 0) {
            message = 20;
            task = taskOfModule(text);
            stopFlashTimer(text);
        } else {
            hbAssert(820, sCSWDLDevCtrlProgressCpp);
        }
        CASWDLDownloadQueue *queue = container->downloadQueue();
        CHBString target(queue->targetName(taskOfModule(text)).string());
        m_reconnecting.removeValue(target);
    } else if (request == 3) {
        int state = 0;
        int isRetry = 0;
        if (answer == 2) {
            clearFlashTimers();
            message = 23;
            state = 5;
            isRetry = 1;
        } else if (answer == 3) {
            state = 7;
            message = 21;
            task = taskOfDevice(text);
        } else if ((answer == 4 || answer == 1) != 0) {
            state = 6;
            message = 22;
            task = taskOfDevice(text);
            stopFlashTimer(text);
            isRetry = 1;
        } else {
            hbAssert(858, sCSWDLDevCtrlProgressCpp);
        }
        m_requestedDevices.removeValue(text);
        int index = m_buttonDevices.indexOf(text);
        if (index != -1) {
            if (m_buttons.count() != m_buttonDevices.count())
                hbAssert(867, sCSWDLDevCtrlProgressCpp);
            if (m_media.count() != m_buttons.count())
                hbAssert(868, sCSWDLDevCtrlProgressCpp);
            if (m_buttonTexts.count() != m_buttons.count())
                hbAssert(869, sCSWDLDevCtrlProgressCpp);
            if (m_onSdCard.count() != m_buttons.count())
                hbAssert(870, sCSWDLDevCtrlProgressCpp);
            if (isRetry && isRemovableMedium(m_buttons.at(index))) {
                if (m_media[index]) {
                    trace.warning(sUsingDinitToHandleFileCopyProblems, button(index),
                                  m_buttonTexts[index].c_str());
                    formatDisk(m_buttonTexts[index]);
                } else if (m_onSdCard[index]) {
                    trace.warning(sRemoveFormmattedTxtToHandleFileCopyProblems, button(index),
                                  m_buttonTexts[index].c_str());
                }
            }
            m_buttons.remove(index, index);
            m_media.remove(index, index);
            m_onSdCard.remove(index, index);
            m_buttonDevices.remove(index, index);
            m_buttonTexts.remove(index, index);
            if (!state)
                hbAssert(898, sCSWDLDevCtrlProgressCpp);
            CSwdlFlashMessage *event = createFlashMessage(CSwdlFlashNotification(state));
            event->m_event.m_text = text;
            event->send();
            return;
        }
    } else if (request == 4) {
        if (answer == 2) {
            clearFlashTimers();
            message = 23;
        } else if (answer == 3) {
            message = 17;
            task = taskOfDevice(text);
            continueFlashing();
        } else if ((answer == 4 || answer == 1) != 0) {
            message = 12;
            task = taskOfDevice(text);
            stopFlashTimer(text);
        } else {
            hbAssert(929, sCSWDLDevCtrlProgressCpp);
        }
        m_258.removeValue(text);
    } else if (request == 5) {
        if (missingDevices().count() > 0) {
            if (answer == 2) {
                clearFlashTimers();
                container->variant()->reportProgress(37, 65535, noText, 0);
            } else if (answer == 3) {
                continueFlashing();
                m_reconnectTimer.start(5000, 1);
                container->tasks()->resume();
            } else if (answer == 5) {
                stopFlashTimer(text);
                container->variant()->reportProgress(36, 65535, noText, 0);
            } else {
                hbAssert(961, sCSWDLDevCtrlProgressCpp);
            }
            return;
        }
        if (answer == 2) {
            clearFlashTimers();
            message = 23;
        } else if (answer == 3) {
            message = 14;
            continueFlashing();
        } else if (answer == 5) {
            message = 37;
            stopFlashTimer(text);
        } else {
            hbAssert(988, sCSWDLDevCtrlProgressCpp);
        }
    } else if (request == 6) {
        if (answer == 6)
            message = 23;
        else
            hbAssert(1000, sCSWDLDevCtrlProgressCpp);
    } else if (request == 7) {
        if (answer == 2) {
            clearFlashTimers();
            message = 41;
        } else if (answer == 3) {
            message = 36;
        }
    } else if (request == 9) {
        message = 40;
    } else if (request == 10) {
        message = answer == 3 ? 38 : 39;
    } else if (request == 11) {
        hbAssert(1029, sCSWDLDevCtrlProgressCpp);
    } else {
        hbAssert(1033, sCSWDLDevCtrlProgressCpp);
        return;
    }
    CSwdlEventMessage *event = createEventMessage(CSwdlMessageKey(message, 0, 0));
    event->m_key.m_value = task;
    event->send();
}
