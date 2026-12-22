/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN15CSwdlStringListC1Ev=0x080642b0 _ZN15CSwdlStringListD1Ev=0x0804d4b0 _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN11CSwdlStringC1Ev=0x08609ac0 _Znwj=0x0807e738 _ZN15CSwdlMessageKeyC1Eiii=0x086b3764 _ZN15CSwdlMessageKeyD1Ev=0x086b37a8 _ZN16CSwdlModuleStateC1Ev=0x0907b3f8 _ZN20CSwdlModuleStateListC1Ev=0x0861cb5c _ZN20CSwdlModuleStateListD1Ev=0x0861d890 _ZN21CSwdlDownloadProgressC1Ev=0x0861ca34 _ZN15CSwdlFlashStateC1Ev=0x0861ca58 _ZN10CSwdlTimerC1EP18CSwdlTimerListenerRK9CHBString=0x086ed008 _ZN22CSwdlFlashNotificationC1Ei=0x0864c374 _ZN22CSwdlFlashNotificationD1Ev=0x0864c33c _ZN20CSWDLDevCtrlProgress14onVersionEventERK17CSwdlVersionEvent=0x08620bfc _ZThn296_N20CSWDLDevCtrlProgress14onVersionEventERK17CSwdlVersionEvent=0x08620bec */
#include "CHBTrace.h"
#include "CASWDownloadCtrlDataContainerClient.h"
#include "CSWDLDevCtrlProgress.h"

extern const CHBTraceInfo tiProgress __asm__("d_09ce3150");
extern const CHBTraceInfo tiProgressHint __asm__("d_09ce31a4");
extern const char noText[] __asm__("d_095a7ef0");

extern const char sCSWDLDevCtrlProgressCpp[] __asm__("s_095a7dd0");
extern const char sUsingDinitToHandleFileCopyProblems[] __asm__("s_095a81d0");
extern const char sRemoveFormmattedTxtToHandleFileCopyProblems[] __asm__("s_095a8200");
extern const char sFLASHTIMEOUTSTOPFor0xUpdatePos[] __asm__("s_095a823c");
extern const char sColon[] __asm__("s_095a7df0");
extern const char sUnhandledHint[] __asm__("s_095a8270");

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

void *operator new(unsigned size) throw();

void CSWDLDevCtrlProgress::onVersionEvent(const CSwdlVersionEvent &event)
{
    CHBTrace trace(&tiProgressHint);
    CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
    int hint = event.m_event.state();
    int file = event.m_event.value();
    CASWDLDownloadQueue *queue = container->downloadQueue();
    if (hint == 5 || hint == 6) {
        updateConnectionInfo();
        if (m_updateTarget.isEmpty()) {
            CSwdlModuleStateList states;
            for (int i = 0; i < queue->count(); i++) {
                int current = queue->current(i);
                CSwdlModuleState state;
                state.m_device = queue->targetName(current).c_str();
                if (errorOfFile(current) == 22) {
                    CHBString name = timerName(current);
                    int index = m_timeouts.indexOf(name);
                    if (index == -1)
                        hbAssert(245, sCSWDLDevCtrlProgressCpp);
                    state.m_state = m_timeouts.at(index) % 100;
                } else {
                    state.m_state = queue->progress(current);
                }
                states.append(state);
            }
            if ((m_moduleStates == states) != 1) {
                m_moduleStates = states;
                setModuleStates(m_moduleStates);
            }
        } else {
            for (int i = 0; i < queue->count(); i++) {
                int current = queue->current(i);
                if (m_updateTarget.begin() == m_updateTarget.find(queue->targetName(current).string())) {
                    CSwdlDownloadProgress progress;
                    queue->position(current, progress.m_device, progress.m_module);
                    progress.m_remaining = queue->deviceProgress(current);
                    progress.m_name = m_updateTarget;
                    if (progress != m_progress) {
                        m_progress = progress;
                        setProgress(progress.m_device, progress.m_module, progress.m_remaining, progress.m_name);
                    }
                    CSwdlString text;
                    if (queue->state(current) == 16)
                        queue->errorText(current, text);
                    CSwdlFlashState state;
                    state.m_state = errorOfFile(current);
                    if (state.m_state == 22) {
                        CHBString name = timerName(current);
                        int index = m_timeouts.indexOf(name);
                        if (index == -1)
                            hbAssert(302, sCSWDLDevCtrlProgressCpp);
                        state.m_module = m_timeouts.at(index) % 100;
                    } else {
                        state.m_module = queue->progress(current);
                    }
                    state.m_text = text.c_str();
                    if (state != m_flashState) {
                        m_flashState = state;
                        setFlashState(state.m_state, state.m_module, state.m_text);
                    }
                    break;
                }
            }
        }
    } else if (event.m_event.state() == 33) {
        int address = event.m_event.value();
        CHBString name = timerName(address);
        CSWDLDevCtrlProgress *self = this;
        CSwdlTimerListener *listener = self;
        CSwdlTimer *timer = new CSwdlTimer(listener, name);
        if (!timer)
            hbAssert(337, sCSWDLDevCtrlProgressCpp);
        m_flashTimers.insert(name, timer);
        int time = container->downloadQueue()->remainingTime(address);
        m_timeouts.insert(name, 0);
        timer->start(1000, time);
    } else if (event.m_event.state() == 34) {
        int address = event.m_event.value();
        CHBString name = timerName(address);
        int index = m_flashTimers.indexOf(name);
        int update = 0;
        if (index != -1) {
            CSwdlTimer *timer = m_flashTimers.at(index);
            if (!timer)
                hbAssert(355, sCSWDLDevCtrlProgressCpp);
            timer->stop();
            delete timer;
            m_flashTimers.remove(index, index);
            update = m_updateTarget.isEmpty()
                || m_updateTarget.begin() == m_updateTarget.find(queue->targetName(address).string());
            if (update)
                container->variant()->reportProgress(5, address, noText, 0);
        }
        if (trace.isEnabled(64))
            trace.debug(sFLASHTIMEOUTSTOPFor0xUpdatePos, address, name.c_str(), update, index);
    } else if (hint == 4) {
        CSwdlString name = queue->displayName(file);
        requestUserInput(3, name.string(), 0, container->defaultButton(), 0, noText);
        m_requestedDevices.append(name.string());
    } else if (hint == 9) {
        requestUserInput(5, noText, 0, 0, 0, container->missingMedium().string());
    } else if (hint == 13) {
        CSwdlString name = queue->displayName(file);
        requestUserInput(4, name.string(), 15, 0, 0, noText);
        m_258.append(name.string());
    } else if (hint == 14) {
        CHBString target(queue->targetName(file).string());
        if (m_reconnecting.indexOf(target) == -1)
            m_reconnecting.append(target);
        requestUserInput(2, target, 5, buttonOfError(container->downloadQueue()->errorOfTarget(file)),
                         container->downloadQueue()->retryCount(file),
                         container->downloadQueue()->retryText(file).c_str());
    } else if (hint == 24) {
        requestUserInput(6, noText, 30, 0, 0, noText);
    } else if (hint == 16) {
        requestUserInput(8, noText, 40, 0, 0, container->errorMessage().c_str());
    } else if (hint == 10) {
        setError(5, noText);
    } else if (hint == 12) {
        CSwdlString name = queue->displayName(file);
        setError(4, name.string());
        m_258.removeValue(name.string());
    } else if (hint == 27) {
        CHBString target(queue->targetName(file).string());
        if (m_reconnecting.indexOf(target) != -1) {
            setError(2, target);
            m_reconnecting.removeValue(target);
        }
    } else if (hint == 45) {
        CSwdlStringList devices;
        for (int i = 0; i < queue->count(); i++) {
            CSwdlString name;
            name.append(queue->deviceName(i)).append(sColon).append(queue->deviceInstance(i));
            devices.append(name.string());
        }
        setCurrentDevices(devices);
    } else if (hint == 46) {
        CSwdlString name = queue->displayName(file);
        setError(3, name.string());
        m_requestedDevices.removeValue(name.string());
    } else if (hint == 47) {
    } else if ((hint == 1 || hint == 2 || hint == 3 || hint == 15) != 0) {
    } else if ((hint == 25 || hint == 32) != 0) {
    } else if ((hint == 28 || hint == 23) != 0) {
    } else {
        trace.warning(sUnhandledHint, hint);
    }
}
