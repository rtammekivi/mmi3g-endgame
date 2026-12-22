/* cflags: -gcc=3.4 -fno-cse-skip-blocks -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN19CSwdlDeviceNameListD1Ev=0x08626fa0 _ZN15CSwdlMessageKeyC1Eiii=0x086b3764 _ZN15CSwdlMessageKeyD1Ev=0x086b37a8 */
#include "CHBTrace.h"
#include "CSWDLDevCtrl.h"

extern const CHBTraceInfo tiDownloadEvent __asm__("d_09ce336c");

extern const char sSlash[] __asm__("s_095a8e78");
extern const char sText121[] __asm__("s_095a9e54");
extern const char sParsedMetainfoPhaseBolomode[] __asm__("s_095a9e5c");
extern const char sChangedPhase[] __asm__("s_095a9e84");
extern const char sBootloaderIsNotRunningInPhase3[] __asm__("s_095a9e98");
extern const char sCRCMustNotChange[] __asm__("s_095a9ec0");
extern const char sErrorCRCMustNotChangeSWDLWillStop[] __asm__("s_095a9ed8");

struct CSwdlMessageKey {
    CSwdlMessageKey(int id, int, int);
    ~CSwdlMessageKey();

    int m_0[11];
};

struct CSwdlEventMessage {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void send();

    int m_4[8];
    int m_value;
};

CSwdlEventMessage *createEventMessage(const CSwdlMessageKey &key) __asm__("FUN_08614a1c");
const CSwdlStringList &deviceList(const CSwdlIntList &devices) __asm__("FUN_08624368");

void CSWDLDevCtrl::onDownloadEvent(const CSwdlVersionEvent &event)
{
    CHBTrace trace(&tiDownloadEvent);
    const CSwdlDownloadState &state = event.m_event;
    if (state.state() == 1)
        m_stub.setVersionState(1);
    else if (state.state() == 43)
        m_stub.setDevicesWaitingForDownload(deviceList(dataContainer->waitingDevices()));
    else if (state.state() == 44)
        m_stub.setDevicesInvalidModule(deviceList(dataContainer->invalidDevices()));
    if (!m_importedFile)
        return;
    if (state.state() == 3) {
        downloadFinished();
    } else if (state.state() == 5 || state.state() == 6) {
        CHBString text;
        CASWDLDownloadQueue *queue = dataContainer->downloadQueue();
        if (queue->count() == 0)
            return;
        int file = queue->current(0);
        int error = 0;
        switch (queue->state(file)) {
        case 17:
            error = 0;
            break;
        case 18:
            error = 1;
            break;
        case 19:
            error = 2;
            break;
        case 20:
            error = 3;
            break;
        case 16:
            error = 255;
            break;
        }
        if (queue->state(file) != 16) {
            text = queue->deviceName(0).c_str();
            CSwdlString module = queue->moduleName(file);
            if (!module.isEmpty())
                text.append((CSwdlString(sSlash) + module + CSwdlString(sSlash) + queue->fileName(file)).c_str());
        }
        CHBString device;
        if (queue->deviceInstance(0))
            device.format(sText121, queue->deviceName(0).c_str(), queue->deviceInstance(0));
        else
            device = queue->deviceName(0).c_str();
        responseUpdateDlError(device, queue->progress(file), error, text, 0);
    } else if (state.state() == 33) {
        m_624 = dataContainer->downloadQueue()->remainingTime(state.value());
        m_timer4bc.start(1000, m_624);
    } else if (state.state() == 34) {
        m_timer4bc.stop();
    } else if (state.state() == 2) {
        retryReadMetaInfo(true);
    } else if (state.state() == 1) {
        m_retries = 0;
        if (trace.isEnabled(64))
            trace.debug(sParsedMetainfoPhaseBolomode, m_phase, dataContainer->isBoloModeActive());
        unsigned char &current = m_phase;
        if (current == 2) {
            int phase = determinePhase();
            current = phase;
            dataContainer->setPhase(phase);
            trace.info(sChangedPhase, current);
        }
        if (current == 3 && !dataContainer->isBoloModeActive()) {
            trace.error(sBootloaderIsNotRunningInPhase3);
            m_eraseResult = 1;
            m_eraseTimer.start(10000, 1);
        }
        if (m_phase > 1 && !isChecksumValid()) {
            trace.error(sCRCMustNotChange);
            reportError(sErrorCRCMustNotChangeSWDLWillStop);
            return;
        }
        if (m_phase == 1) {
            if (m_useServer) {
                readReleases();
            } else {
                dataContainer->selectRelease(1);
                setReleaseSelected(1);
                setDeviceNames(dataContainer->deviceTable()->deviceNames());
            }
        } else if (m_phase > 1) {
            selectConfiguredFiles();
            if (m_phase == 4) {
                CASWDLDeviceTable *table = dataContainer->deviceTable();
                CASWDLDirectory *directory = dataContainer->directory();
                directory->setLines(m_lines);
                for (short i = 0; i < table->count(); i++)
                    directory->prepareDevice(dataContainer, table, table->at(i).name(), 0);
            }
            resumeDownload();
        }
    } else if (state.state() == 4) {
        CSwdlEventMessage *message = createEventMessage(CSwdlMessageKey(22, 0, 0));
        message->m_value = state.value();
        message->send();
    }
}
