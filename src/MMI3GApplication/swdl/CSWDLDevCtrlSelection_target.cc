/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN15CSwdlStringListC1Ev=0x080642b0 _ZN15CSwdlStringListD1Ev=0x0804d4b0 _ZN12CSwdlIntListD1Ev=0x0804d504 _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1ERK9CHBString=0x08609b1c _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN12CSwdlIntListC1ERKS_=0x080bbb08 */
#include "CHBTrace.h"
#include "CASWDownloadCtrlDataContainerClient.h"
#include "CSWDLDevCtrlSelection.h"
#include "CSwdlFile.h"

extern const CHBTraceInfo tiSelection __asm__("d_09ce3138");

extern const char sSDCARDLEFT[] __asm__("s_095a5a58");
extern const char sSDCARDRIGHT[] __asm__("s_095a5a68");
extern const char sDISCINSERTED[] __asm__("s_095a5a78");
extern const char sText0[] __asm__("s_095a5a54");
extern const char sTestMediaDetectorIsActiveRebootIsInProgressS[] __asm__("s_095a5dec");
extern const char sTestMediaDetectorIsActiveItWillBeStoppedSWDL[] __asm__("s_095a5e44");
extern const char sSWDLAutoRunIsActiveRemoveSWDLAutoRunMediumAn[] __asm__("s_095a5e98");
extern const char sErrormemorySendUnknownStatus[] __asm__("s_095a6080");

extern int isMediaDetectorTest __asm__("d_09a38444");
extern int isAutoRunActive __asm__("d_09a38458");

void CSWDLDevCtrlSelection::requestSetFinalizeTarget(const int &target)
{
    CSPHSwdlSelectionStub::requestSetFinalizeTarget(target);
    CHBString source;
    if (target == 4) {
        source = sSDCARDLEFT;
    } else if (target == 5) {
        source = sSDCARDRIGHT;
    } else if (target == 2) {
        source = sDISCINSERTED;
    } else {
        CSPHSwdlSelectionStub::responseSetFinalizeTarget(3, 0, 0, 0);
        return;
    }
    CHBString path = m_reader.targetPath(target, source);
    if (path.isEmpty()) {
        CSPHSwdlSelectionStub::responseSetFinalizeTarget(4, 0, 0, 0);
        return;
    }
    CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
    container->setUpdatePath(CSwdlString(path));
    container->setUpdateMedium(target);
    unsigned long long needed = 0;
    unsigned long long available = 0;
    unsigned long long size = 0;
    if (container->sourcePath().compare(container->updatePath(), 1)) {
        if (!container->metaInfo()->checkFreeSpace(path, needed, available, size)) {
            container->setUpdatePath(sText0);
            container->setUpdateMedium(0);
            CSPHSwdlSelectionStub::responseSetFinalizeTarget(2, available, needed, size);
            return;
        }
    }
    CSPHSwdlSelectionStub::responseSetFinalizeTarget(1, available, needed, size);
}

void CSWDLDevCtrlSelection::requestSetMedium(const CSwdlString &medium)
{
    CHBTrace trace(&tiSelection);
    CSPHSwdlSelectionStub::requestSetMedium(medium);
    CSPHSwdlSelectionStub::acceptStartDownload();
    CSPSwdlConfigClient::requestConfiguration();
    if (isMediaDetectorTest) {
        int isRebooting;
        if (m_mediaDetector) {
            m_mediaDetector->stop();
            isRebooting = m_mediaDetector->isRebootNecessary();
        } else {
            isRebooting = m_reader.isRebootNecessary();
        }
        CHBString text;
        if (isRebooting)
            text = sTestMediaDetectorIsActiveRebootIsInProgressS;
        else
            text = sTestMediaDetectorIsActiveItWillBeStoppedSWDL;
        trace.error(text.c_str());
        CSwdlStringList files;
        CSPHSwdlSelectionStub::reportMedium(2, text, files);
        if (m_mediaDetector) {
            delete m_mediaDetector;
            m_mediaDetector = 0;
        }
        return;
    }
    if (isAutoRunActive) {
        CHBString text(sSWDLAutoRunIsActiveRemoveSWDLAutoRunMediumAn);
        trace.error(text.c_str());
        CSwdlStringList files;
        CSPHSwdlSelectionStub::reportMedium(2, text, files);
        return;
    }
    m_760 = 0;
    m_reader.start(medium, 0);
    m_reader.parse();
    m_reader.close();
    m_624 = 1;
    m_75c = 0;
    CASWDownloadCtrlDataContainer::instance()->ignoreLameClients();
}

void CSWDLDevCtrlSelection::onErrorMemory(const CSwdlIntList &errors, const int &status)
{
    CHBTrace trace(&tiSelection);
    switch (status) {
    case 1:
    case 2:
        break;
    case 3:
        for (int i = 0; i < errors.count(); i++) {
            switch ((unsigned)errors[i]) {
            case 76:
                CSPSwdlConfigClient::requestConfiguration();
                break;
            case 4:
                CASWDownloadCtrlDataContainer::instance()->onErrorMemory(errors, status);
                break;
            case 234 ... 246:
                if (!m_consistencyTimer.isRunning())
                    m_consistencyTimer.start(10000, 1);
                break;
            }
        }
        break;
    default:
        trace.info(sErrormemorySendUnknownStatus, status);
    }
}
