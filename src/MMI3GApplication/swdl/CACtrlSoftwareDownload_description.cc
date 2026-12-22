/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStreamC1Eii=0x086e4058 _ZN11CSwdlStreamD1Ev=0x086e40b8 _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1ERKS_=0x08609b84 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CACtrlSoftwareDownload.h"
#include "CASWDLSummaryContainer.h"

extern const CHBTraceInfo traceSetInfo __asm__("d_09ce37ec");
extern const CHBTraceInfo traceDescriptionSet __asm__("d_09ce399c");
extern const CHBTraceInfo traceDescriptionGet __asm__("d_09ce39a8");
extern const CHBTraceInfo traceBlockFinished __asm__("d_09ce396c");
extern const char sProcessDeviceDescriptionSetWrongParameters[] __asm__("s_095b5cf8");
extern const char sPrefix[] __asm__("s_095b3c34");
extern const char sProcessDeviceDescriptionSetStoreValuesForDevice[] __asm__("s_095b5d2c");
extern const char sDeviceIsIgnoredAndMayNotRegister[] __asm__("s_095b5d6c");
extern const char sDeviceDescriptionSetFailed[] __asm__("s_095b5da0");
extern const char sEmpty[] __asm__("s_095b3bfc");
extern const char sNotCurrentDevice[] __asm__("s_095b4fb4");
extern const char sNotInWaitDownloadingMode[] __asm__("s_095b4fd0");
extern const char sDeviceNotFoundInDeviceTable[] __asm__("s_095b4ffc");
extern const char sAssemblingDeviceInfoStream[] __asm__("s_095b5028");
extern const char sSWInfoSize[] __asm__("s_095b5050");
extern const char sBootloaderRELEASEVERSIONFAKED[] __asm__("s_095b5068");
extern const char sBootloaderRELEASEVERSION[] __asm__("s_095b5098");
extern const char sBootloaderCURRENTVERSION0[] __asm__("s_095b50c0");
extern const char sApplicationRELEASEVERSION[] __asm__("s_095b50e8");
extern const char sApplicationCURRENTVERSION0[] __asm__("s_095b5110");
extern const char sLengthOfSWInfoStream[] __asm__("s_095b5138");
extern const char sSWInfo[] __asm__("s_095b515c");
extern const char sText[] __asm__("s_095b5170");
extern const char sText2[] __asm__("s_095b5174");
extern const char sSendingOutDeviceDescriptionToDevice[] __asm__("s_095b5178");

void CACtrlSoftwareDownload::processDeviceDescriptionSet(const CSwdlString &name, int hwInstance, int busId, int language,
                                                         int blockSize, int moduleCount, const CSwdlCodeVector &data,
                                                         unsigned id)
{
    CHBTrace trace(&traceDescriptionSet);
    if (!isDescriptionValid(data, moduleCount)) {
        trace.info(sProcessDeviceDescriptionSetWrongParameters, sPrefix);
        m_stub->setDownloadControlError(id, 32, 21);
        return;
    }
    trace.info(sProcessDeviceDescriptionSetStoreValuesForDevice, sPrefix, id);
    if (m_container->isSkipped(name, hwInstance)) {
        trace.info(sDeviceIsIgnoredAndMayNotRegister, sPrefix, name.c_str(), hwInstance);
        m_stub->setDownloadControlError(id, 32, 101);
        return;
    }
    if (!setDeviceInfo(id, name, hwInstance, busId, language, blockSize, moduleCount, data)) {
        trace.info(sDeviceDescriptionSetFailed, sPrefix);
        m_stub->setDownloadControlError(id, 32, 1);
        return;
    }
    if (!m_container->downloadState().isStarted() && !m_container->downloadState().isCancelled() &&
        !m_container->downloadState().isFinished())
        m_container->summary()->updateSummary(m_container, m_container->deviceTable(), CSwdlString(name), 0);
    if (m_states.state() == 7) {
        if (name.compare(m_startedName, 1) == 0 && hwInstance == (int)m_startedInstance) {
            CSwdlStartApplicationRequest *request = m_applications.current();
            if (request)
                request->m_isPending = 0;
            if (!m_isStartupPending || m_applications.hasPending())
                processWaitForEachDeviceAfterStartAppTimeout();
        } else if (m_isStartupPending && m_applications.areAllStarted()) {
            processWaitForEachDeviceAfterStartAppTimeout();
        }
    }
    CSwdlDevice *device = m_container->deviceTable().findByBusId(id, CSwdlString(sEmpty));
    if (!m_container->isMonitorDisabled() && device) {
        if (m_container->updateDevice(2, device))
            m_monitor.update(device, 1);
        else
            m_monitor.remove(device);
    }
    if (m_states.stateOf(id) == 2 || m_states.stateOf(id) == 3 || m_states.stateOf(id) == 5 || m_states.stateOf(id) == 8 ||
        m_states.stateOf(id) == 10 || m_states.stateOf(id) == 6)
        m_container->setPhase(id, 0);
}

static inline int isNeither(int state, int a, int b)
{
    return state != a && state != b;
}

void CACtrlSoftwareDownload::processDeviceDescriptionGet(const CSwdlString &name, unsigned id)
{
    CHBTrace trace(&traceDescriptionGet);
    if (!currentDevices()->isKeepAliveRunning(id)) {
        trace.info(sNotCurrentDevice, sPrefix);
        m_stub->setDownloadControlError(id, 32, 3);
        return;
    }
    int state = m_states.stateOf(id);
    if (isNeither(state, 5, 9) && state != 3) {
        trace.info(sNotInWaitDownloadingMode, sPrefix, state);
        m_stub->setDownloadControlError(id, 32, 1);
        return;
    }
    setDescription(id, m_container->deviceTable().findByBusId(id, name));
    CSwdlDevice *device = currentDescription(id);
    if (!device) {
        trace.info(sDeviceNotFoundInDeviceTable, sPrefix, id);
        m_stub->setDownloadControlError(id, 32, 2);
        return;
    }
    trace.info(sAssemblingDeviceInfoStream, sPrefix);
    CSwdlStream stream(0, device->m_codes.count());
    trace.info(sSWInfoSize, sPrefix, device->m_codes.count());
    stream.startWriting();
    for (int i = 0; i < device->m_type; i++) {
        CSwdlModule &module = device->m_modules[i];
        stream.write(module.name());
        stream.write(module.hardware());
        if (module.m_isBootloaderCurrent == 0) {
            if (isFakeBoloVersion(*device, i & 255) && device->m_bc == 0) {
                trace.info(sBootloaderRELEASEVERSIONFAKED, sPrefix, module.m_targetBootloader + 1);
                stream.write(module.m_targetBootloader + 1);
            } else {
                trace.info(sBootloaderRELEASEVERSION, sPrefix, module.m_targetBootloader);
                stream.write(module.m_targetBootloader);
            }
        } else {
            trace.info(sBootloaderCURRENTVERSION0, sPrefix);
            stream.write(0u);
        }
        if (module.m_isApplicationCurrent == 0) {
            trace.info(sApplicationRELEASEVERSION, sPrefix, module.m_targetApplication);
            stream.write(module.m_targetApplication);
        } else {
            trace.info(sApplicationCURRENTVERSION0, sPrefix);
            stream.write(0u);
        }
    }
    trace.info(sLengthOfSWInfoStream, sPrefix, stream.size());
    stream.rewind();
    trace.info(sSWInfo, sPrefix);
    for (int i = 0; i < stream.size(); i++) {
        unsigned char value = 0;
        if (stream.read(value))
            trace.info(sText, value);
    }
    trace.info(sText2);
    trace.info(sSendingOutDeviceDescriptionToDevice, sPrefix, id);
    m_stub->setDeviceDescription(stream, id);
    m_stub->sendDeviceDescription(id);
}

